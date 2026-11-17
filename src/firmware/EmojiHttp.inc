// A fixed-path asset install, authenticated and CRC-checked before activation.
static File emojiUploadFile;
static size_t emojiUploadBytes=0;
static uint32_t emojiUploadCrc=0xffffffffU;
static uint8_t emojiUploadHeader[EMOJI_HEADER_BYTES];
static bool emojiUploadActive=false;
static int emojiUploadCode=400;
static const char* emojiUploadMessage="No asset upload";
static const char* EMOJI_UPLOAD_PATH="/s3-lora/assets/emoji17.upload";
static void cancelEmojiUpload() {
  if(emojiUploadFile) emojiUploadFile.close();emojiUploadActive=false;
  SdLock lock(50);if(lock && sdStorage.available) sdCardFilesystem().remove(EMOJI_UPLOAD_PATH);
}
static void handleEmojiUpload() {
  if(!server.authenticate(webUiUser,webUiPass) || usingDefaultWebCredentials()) return;
  HTTPUpload& upload=server.upload();
  if(upload.status==UPLOAD_FILE_START) {
    cancelEmojiUpload();emojiUploadCode=400;emojiUploadMessage="Invalid emoji pack";
    emojiUploadBytes=0;emojiUploadCrc=0xffffffffU;memset(emojiUploadHeader,0,sizeof(emojiUploadHeader));
    if(!sdStorage.available || usbTileUploadActive() || usbSdExportActive() || gameUploadActive) {
      emojiUploadCode=409;emojiUploadMessage="SD unavailable or another transfer is active";return;
    }
    SdLock lock(100);if(!lock) {emojiUploadCode=409;emojiUploadMessage="SD busy";return;}
    sdCardFilesystem().mkdir("/s3-lora");sdCardFilesystem().mkdir("/s3-lora/assets");
    emojiUploadFile=sdCardFilesystem().open(EMOJI_UPLOAD_PATH,FILE_WRITE);
    emojiUploadActive=bool(emojiUploadFile);
    if(!emojiUploadActive) {emojiUploadCode=507;emojiUploadMessage="Cannot create emoji asset file";}
  } else if(upload.status==UPLOAD_FILE_WRITE && emojiUploadActive) {
    const size_t expected=EMOJI_HEADER_BYTES+size_t(EmojiData::COUNT)*EmojiData::STRIDE;
    if(upload.currentSize>expected-emojiUploadBytes) {cancelEmojiUpload();return;}
    const size_t headerPart=emojiUploadBytes<EMOJI_HEADER_BYTES ? min(upload.currentSize,EMOJI_HEADER_BYTES-emojiUploadBytes) : 0;
    if(headerPart) memcpy(emojiUploadHeader+emojiUploadBytes,upload.buf,headerPart);
    if(upload.currentSize>headerPart)
      emojiUploadCrc=TileUpload::crcUpdate(emojiUploadCrc,upload.buf+headerPart,upload.currentSize-headerPart);
    {
      SdLock lock(50);
      if(!lock || emojiUploadFile.write(upload.buf,upload.currentSize)!=upload.currentSize) {
        emojiUploadCode=507;emojiUploadMessage="Asset write failed";cancelEmojiUpload();return;
      }
    }
    emojiUploadBytes+=upload.currentSize;pollLoRa();pollLocalGps();serviceRadioApiKeepalive();
  } else if(upload.status==UPLOAD_FILE_END && emojiUploadActive) {
    SdLock lock(100);if(!lock) {emojiUploadCode=409;emojiUploadMessage="SD busy";cancelEmojiUpload();return;}
    emojiUploadFile.flush();emojiUploadFile.close();emojiUploadActive=false;
    if(!validEmojiPackHeader(emojiUploadHeader,sizeof(emojiUploadHeader)) ||
       emojiUploadBytes!=EMOJI_HEADER_BYTES+size_t(EmojiData::COUNT)*EmojiData::STRIDE ||
       (emojiUploadCrc^0xffffffffU)!=EmojiData::PAYLOAD_CRC) {cancelEmojiUpload();return;}
    closeEmojiAssets();
    const String backup=String(EMOJI_PACK_PATH)+".previous";
    const bool existed=sdCardFilesystem().exists(EMOJI_PACK_PATH);
    if(sdCardFilesystem().exists(backup)) sdCardFilesystem().remove(backup);
    if(existed && !sdCardFilesystem().rename(EMOJI_PACK_PATH,backup)) {
      emojiUploadCode=500;emojiUploadMessage="Could not preserve old pack";initEmojiAssets();return;
    }
    if(!sdCardFilesystem().rename(EMOJI_UPLOAD_PATH,EMOJI_PACK_PATH)) {
      if(existed) sdCardFilesystem().rename(backup,EMOJI_PACK_PATH);
      emojiUploadCode=500;emojiUploadMessage="Could not activate pack";initEmojiAssets();return;
    }
    initEmojiAssets();
    emojiUploadCode=emojiAssetsReady ? 201 : 500;
    emojiUploadMessage=emojiAssetsReady ? "Color emoji assets installed" : "Asset activation failed";
    if(emojiAssetsReady && existed) sdCardFilesystem().remove(backup);
    refreshChatViews(true);lv_obj_invalidate(lv_scr_act());
  } else if(upload.status==UPLOAD_FILE_ABORTED) {emojiUploadMessage="Upload interrupted";cancelEmojiUpload();}
}
static void registerEmojiRoutes() {
  server.on("/assets/emoji/status",HTTP_GET,[]() {
    if(!requireWebAuth()) return;
    server.send(200,"application/json",String("{\"ready\":")+(emojiAssetsReady?"true":"false")+
      ",\"unicode\":\"17.0\",\"count\":"+EmojiData::COUNT+",\"cacheBytes\":"+(EMOJI_CACHE_SLOTS*EMOJI_MAX_BYTES)+
      ",\"hits\":"+emojiCacheHits+",\"misses\":"+emojiCacheMisses+",\"readErrors\":"+emojiReadErrors+"}");
  });
  server.on("/assets/emoji",HTTP_POST,[]() {
    if(!requireWebAuth()) return;
    if(usingDefaultWebCredentials()) {server.send(403,"text/plain","Set a private password first");return;}
    server.send(emojiUploadCode,"text/plain",emojiUploadMessage);
  },handleEmojiUpload);
}

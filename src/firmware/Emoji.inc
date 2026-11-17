// Color image-font glyphs. Only a bounded PSRAM cache is resident; UTF-8 stays
// unchanged in persisted history, radio packets and web responses.
#include "../EmojiText.h"
static const char* EMOJI_PACK_PATH="/s3-lora/assets/emoji17.pack";
static constexpr size_t EMOJI_HEADER_BYTES=32, EMOJI_CACHE_SLOTS=24, EMOJI_MAX_BYTES=18*18*3;
static bool emojiAssetsReady=false;
static uint32_t emojiCacheClock=0,emojiCacheHits=0,emojiCacheMisses=0,emojiReadErrors=0;
static File emojiPackFile;
static uint8_t* emojiPixels=nullptr;
struct EmojiCacheSlot { lv_img_dsc_t image{}; uint16_t id=UINT16_MAX; uint8_t size=0; uint32_t used=0; };
static EmojiCacheSlot emojiCache[EMOJI_CACHE_SLOTS];
static uint32_t emojiU32(const uint8_t* p) { return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24); }
static bool validEmojiPackHeader(const uint8_t* h,size_t n) {
  return n==EMOJI_HEADER_BYTES && memcmp(h,"CYDEMO17",8)==0 && emojiU32(h+8)==EmojiData::COUNT &&
    emojiU32(h+12)==EmojiData::STRIDE && emojiU32(h+16)==uint32_t(EmojiData::COUNT)*EmojiData::STRIDE &&
    emojiU32(h+20)==EmojiData::PAYLOAD_CRC && emojiU32(h+24)==16 && emojiU32(h+28)==18;
}
static void closeEmojiAssets() {
  emojiAssetsReady=false; if(emojiPackFile) emojiPackFile.close();
  for(auto& entry:emojiCache) {
    if(entry.id!=UINT16_MAX) lv_img_cache_invalidate_src(&entry.image);
    entry.id=UINT16_MAX;
  }
}
static void initEmojiAssets() {
  SdLock lock(50); if(!lock) return;
  closeEmojiAssets(); if(!sdStorage.available) return;
  emojiPackFile=sdCardFilesystem().open(EMOJI_PACK_PATH,FILE_READ);
  uint8_t header[EMOJI_HEADER_BYTES];
  if(!emojiPackFile || emojiPackFile.read(header,sizeof(header))!=sizeof(header) ||
     !validEmojiPackHeader(header,sizeof(header)) ||
     emojiPackFile.size()!=EMOJI_HEADER_BYTES+uint32_t(EmojiData::COUNT)*EmojiData::STRIDE) {
    closeEmojiAssets();return;
  }
  if(!emojiPixels) emojiPixels=(uint8_t*)heap_caps_malloc(EMOJI_CACHE_SLOTS*EMOJI_MAX_BYTES,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
  emojiAssetsReady=emojiPixels!=nullptr;
  if(!emojiAssetsReady) closeEmojiAssets();
  if(lv_scr_act()) lv_obj_invalidate(lv_scr_act());
}
static const lv_img_dsc_t* missingEmojiImage(uint8_t size) {
  static uint8_t buffers[2][EMOJI_MAX_BYTES];static lv_img_dsc_t images[2]{};
  const size_t index=size==18 ? 1 : 0;
  auto& image=images[index];auto* pixels=buffers[index];
  if(!image.data) {
    for(unsigned y=2;y<size-2;++y) for(unsigned x=2;x<size-2;++x)
      if(x==2 || x==size-3 || y==2 || y==size-3) {
        size_t at=(y*size+x)*3;pixels[at]=0xff;pixels[at+1]=0xff;pixels[at+2]=180;
      }
    image.header.always_zero=0;image.header.cf=LV_IMG_CF_TRUE_COLOR_ALPHA;image.header.w=image.header.h=size;
    image.data=pixels;image.data_size=size*size*3;
  }
  return &image;
}
static const lv_img_dsc_t* emojiImage(uint16_t id,uint8_t size) {
  if(!emojiAssetsReady) return missingEmojiImage(size);
  for(auto& entry:emojiCache) if(entry.id==id && entry.size==size) {
    entry.used=++emojiCacheClock;++emojiCacheHits;return &entry.image;
  }
  ++emojiCacheMisses;
  EmojiCacheSlot* target=&emojiCache[0];
  for(auto& entry:emojiCache) if(entry.id==UINT16_MAX || entry.used<target->used) target=&entry;
  SdLock lock(0);if(!lock) return missingEmojiImage(size);
  const size_t index=target-emojiCache;
  uint8_t* data=emojiPixels+index*EMOJI_MAX_BYTES;
  if(target->id!=UINT16_MAX) lv_img_cache_invalidate_src(&target->image);
  const uint32_t offset=EMOJI_HEADER_BYTES+uint32_t(id)*EmojiData::STRIDE+(size==18 ? 16*16*3 : 0);
  if(!emojiPackFile.seek(offset) || emojiPackFile.read(data,size*size*3)!=size_t(size*size*3)) {
    ++emojiReadErrors;target->id=UINT16_MAX;return missingEmojiImage(size);
  }
  target->image.header.always_zero=0;target->image.header.cf=LV_IMG_CF_TRUE_COLOR_ALPHA;
  target->image.header.w=target->image.header.h=size;target->image.data=data;target->image.data_size=size*size*3;
  target->id=id;target->size=size;target->used=++emojiCacheClock;return &target->image;
}
struct EmojiFont { lv_font_t font{};const lv_font_t* original=nullptr;uint8_t size=16; };
static EmojiFont emojiFonts[12];
static bool emojiGlyphDsc(const lv_font_t* font,lv_font_glyph_dsc_t* out,uint32_t cp,uint32_t next) {
  auto* ctx=(EmojiFont*)font->user_data;
  if(!EmojiText::isGlyph(cp)) return ctx->original->get_glyph_dsc(ctx->original,out,cp,next);
  out->adv_w=ctx->size;out->box_w=out->box_h=ctx->size;out->ofs_x=0;
  out->ofs_y=-font->base_line;out->bpp=LV_IMGFONT_BPP;out->is_placeholder=0;return true;
}
static const uint8_t* emojiGlyphBitmap(const lv_font_t* font,uint32_t cp) {
  auto* ctx=(EmojiFont*)font->user_data;
  if(!EmojiText::isGlyph(cp)) return ctx->original->get_glyph_bitmap(ctx->original,cp);
  return (const uint8_t*)emojiImage(uint16_t(cp-EmojiText::FIRST),ctx->size);
}
static const lv_font_t* emojiFont(const lv_font_t* original) {
  for(auto& ctx:emojiFonts) if(&ctx.font==original) return original;
  for(auto& ctx:emojiFonts) if(ctx.original==original) return &ctx.font;
  for(auto& ctx:emojiFonts) if(!ctx.original) {
    ctx.original=original;ctx.font=*original;ctx.font.user_data=&ctx;
    ctx.font.get_glyph_dsc=emojiGlyphDsc;ctx.font.get_glyph_bitmap=emojiGlyphBitmap;
    ctx.size=original->line_height>=18 ? 18 : 16;return &ctx.font;
  }
  return original;
}
static void setEmojiLabelText(lv_obj_t* label,const char* text) {
  if(!label) return;
  static char shaped[640];
  lv_label_set_text(label,EmojiText::shape(shaped,sizeof(shaped),text) ? shaped : text);
}

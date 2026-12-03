// Authenticated wire diagnostics; samples may contain receiver coordinates.
static String buildGpsUartJson() {
  String json = "{";
  appendLocalGpsHealthJson(json);
  json += "\"uartRxPin\":" + String(uart_get_RxPin(1)) + ",";
  json += "\"uartTxPin\":" + String(uart_get_TxPin(1)) + ",";
  json += "\"uartReady\":" + String(SerialGPS ? "true" : "false") + ",";
  json += "\"actualBaud\":" + String(SerialGPS.baudRate()) + ",";
  json += "\"rxLevel\":" + String(gpio_get_level((gpio_num_t)gpsUartRxPin)) + ",";
  gpio_io_config_t pinConfig{};
  const bool pinKnown = gpio_get_io_config((gpio_num_t)gpsUartRxPin, &pinConfig) == ESP_OK;
  json += "\"rxInputEnabled\":" + String(pinKnown ? (pinConfig.ie ? "true" : "false") : "null") + ",";
  json += "\"rxOutputEnabled\":" + String(pinKnown ? (pinConfig.oe ? "true" : "false") : "null") + ",";
  json += "\"rxPullUp\":" + String(pinKnown ? (pinConfig.pu ? "true" : "false") : "null") + ",";
  json += "\"rxPullDown\":" + String(pinKnown ? (pinConfig.pd ? "true" : "false") : "null") + ",";
  json += "\"rxMuxFunction\":" + (pinKnown ? String(pinConfig.fun_sel) : String("null")) + ",";
  json += "\"rxInputEnabledBeforeBegin\":" + String(gpsInputEnabledBeforeBegin ? "true" : "false") + ",";
  json += "\"bytesAtBaud\":" + String(gpsUartCapture.total) + ",";
  json += "\"printableAtBaud\":" + String(gpsUartCapture.printable) + ",";
  json += "\"zeroAtBaud\":" + String(gpsUartCapture.zero) + ",";
  json += "\"nmeaAtBaud\":" + String((uint32_t)(localGps.passedChecksum() - gpsBaudNmeaStart)) + ",";
  json += "\"ubxAtBaud\":" + String((uint32_t)(gpsUbxReplies - gpsBaudUbxStart)) + ",";
  json += "\"savedBaud\":" + String(prefs.getUInt("gpsBaud", GPS_BAUD)) + ",";
  json += "\"savedTxEnabled\":" + String(prefs.getBool("gpsTxEnable", GPS_TX_PIN >= 0) ? "true" : "false") + ",";
  json += "\"savedRxInverted\":" + String(prefs.getBool("gpsRxInv", false) ? "true" : "false") + ",";
  json += "\"lineSample\":";
  if (!gpsLineSampleValid) json += "null,";
  else {
    json += "{\"durationUs\":" + String((uint32_t)(gpsLineSample.previous - gpsLineSample.start)) + ",";
    json += "\"initialLevel\":" + String((int)gpsLineSample.initialLevel) + ",\"finalLevel\":" + String((int)gpsLineSample.level) + ",";
    json += "\"edges\":" + String(gpsLineSample.edges) + ",\"highUs\":" + String(gpsLineSample.highUs) + ",\"lowUs\":" + String(gpsLineSample.lowUs) + ",";
    json += "\"minPulseUs\":" + String(gpsLineSample.minPulseUs) + ",\"maxPulseUs\":" + String(gpsLineSample.maxPulseUs) + ",\"widthsUs\":[";
    for (size_t i = 0; i < gpsLineSample.widthCount; ++i) {
      if (i) json += ',';
      json += String(gpsLineSample.widths[i]);
    }
    json += "]},";
  }
  json += "\"sampleHex\":\"";
  static const char hex[] = "0123456789abcdef";
  for (size_t i = 0; i < gpsUartCapture.size; ++i) {
    const uint8_t byte = gpsUartCapture.at(i);
    json += hex[byte >> 4]; json += hex[byte & 15];
  }
  json += "\"}";
  return json;
}

static void registerGpsRoutes() {
  server.on("/diagnostics/gps", HTTP_GET, []() {
    if (!requireWebAuth()) return;
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", buildGpsUartJson());
  });
  server.on("/diagnostics/gps", HTTP_POST, []() {
    if (!requireWebAuth()) return;
    const String action = server.arg("action");
    if (action != "baud" && action != "transport" && action != "rx-pin" && action != "sample-line" && action != "save-baud" && action != "read-rate") {
      server.send(400, "text/plain", "action must be baud, transport, rx-pin, sample-line, save-baud or read-rate"); return;
    }
    int64_t baud = gpsUartBaud, tx = gpsTxEnabled, inverted = gpsRxInverted;
    if ((action == "baud" || (action == "transport" && server.hasArg("baud"))) &&
        (!Reliability::parseInteger(server.arg("baud").c_str(), 4800, 921600, baud) ||
                             !GpsUart::validBaud((uint32_t)baud))) {
      server.send(400, "text/plain", "unsupported baud"); return;
    }
    if (action == "transport" &&
        ((server.hasArg("txEnabled") && !Reliability::parseInteger(server.arg("txEnabled").c_str(), 0, 1, tx)) ||
         (server.hasArg("rxInverted") && !Reliability::parseInteger(server.arg("rxInverted").c_str(), 0, 1, inverted)))) {
      server.send(400, "text/plain", "transport flags must be 0 or 1"); return;
    }
    if (gpsConfig.busy()) { server.send(409, "text/plain", "receiver command in progress"); return; }
    if (action == "rx-pin") {
      int64_t pin = -1;
      if (!Reliability::parseInteger(server.arg("pin").c_str(), 0, 48, pin) ||
          !GpsUart::validTestRxPin((int)pin, GPS_RX_PIN, LORA_RX_PIN, GPS_TX_PIN)) {
        server.send(400, "text/plain", "pin must be the normal GPS RX, GPS TX or Heltec RX test pin"); return;
      }
      if (!setLocalGpsRxPin((int)pin)) { server.send(409, "text/plain", "could not change GPS RX pin"); return; }
    } else if (action == "baud") {
      if (!setLocalGpsBaud((uint32_t)baud)) { server.send(409, "text/plain", "UART busy"); return; }
    } else if (action == "transport") {
      if (!setLocalGpsTransport((uint32_t)baud, tx != 0, inverted != 0)) {
        server.send(409, "text/plain", "could not configure CYD UART"); return;
      }
    } else if (action == "sample-line") {
      sampleGpsRxLine();
    } else if (action == "save-baud") {
      if (gpsRadioSuspended) {
        server.send(409, "text/plain", "temporary RX pin test cannot be saved"); return;
      }
      if (localGps.passedChecksum() == gpsBaudNmeaStart && gpsUbxReplies == gpsBaudUbxStart) {
        server.send(409, "text/plain", "verify NMEA or UBX at this baud before saving"); return;
      }
      if (prefs.putUInt("gpsBaud", gpsUartBaud) != sizeof(uint32_t) ||
          prefs.putBool("gpsTxEnable", gpsTxEnabled) != 1 || prefs.putBool("gpsRxInv", gpsRxInverted) != 1) {
        server.send(500, "text/plain", "could not save CYD UART settings"); return;
      }
    } else {
      if (!gpsConfig.supported || !gpsTxEnabled || GPS_TX_PIN < 0) {
        server.send(409, "text/plain", "receiver polling unavailable"); return;
      }
      if (!gpsConfig.read(millis(), true)) { server.send(409, "text/plain", "receiver busy"); return; }
    }
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", buildGpsUartJson());
  });
}

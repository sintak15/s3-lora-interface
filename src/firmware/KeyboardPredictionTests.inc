// Verification-only tests of the real composer, LVGL pointer input and byte cap.
// No Send/Ready events, radio packets, saved settings or SD writes are issued.
static String keyboardPredictionTestReport;
static lv_point_t testKeyboardPoint;
static lv_indev_state_t testKeyboardTouchState = LV_INDEV_STATE_REL;
static void readTestKeyboardTouch(lv_indev_drv_t*, lv_indev_data_t* data) {
  data->point = testKeyboardPoint; data->state = testKeyboardTouchState;
}
static bool runKeyboardPredictionTests() {
  keyboardPredictionTestReport = "";
  if (landscapeKeyboardOpen || !taPublicInput || !taDirectInput || !taDirectTo) return false;
  const String publicDraft = lv_textarea_get_text(taPublicInput);
  const String directDraft = lv_textarea_get_text(taDirectInput);
  const String recipient = lv_textarea_get_text(taDirectTo);
  auto* savedInput = activeChatInput;
  const bool savedSends = landscapeKeyboardSendsMessage;
  const size_t historyCount = txHistoryCount, historyNext = txHistoryNext;
  bool all = true;
  auto check = [&all](const char* name, bool ok) {
    all &= ok;
    Serial.printf("[test-keyboard] %s: %s\n", name, ok ? "PASS" : "FAIL");
    if (keyboardPredictionTestReport.length()) keyboardPredictionTestReport += ',';
    keyboardPredictionTestReport += String("{\"name\":\"") + name + "\",\"passed\":" + (ok ? "true" : "false") + "}";
  };
  auto draft = [](const char* text, int32_t cursor = LV_TEXTAREA_CURSOR_LAST) {
    lv_textarea_set_text(keyboardText, text);
    lv_textarea_set_cursor_pos(keyboardText, cursor);
    refreshKeyboardSuggestions();
  };
  lv_textarea_set_text(taPublicInput, "");
  openLandscapeKeyboard(taPublicInput, "Public message", 233, true);
  lv_obj_update_layout(keyboardScreen);
  check("Public composer enables offline suggestions", keyboardPredictionEnabled && landscapeKeyboardOpen &&
        lv_disp_get_hor_res(display) == 320 && lv_disp_get_ver_res(display) == 240);
  lv_area_t textArea, suggestions, keys;
  lv_obj_get_coords(keyboardText, &textArea);
  lv_obj_get_coords(keyboardSuggestionRow, &suggestions);
  lv_obj_get_coords(landscapeKeyboard, &keys);
  bool bounds = textArea.y2 < suggestions.y1 && suggestions.y2 < keys.y1 && keys.y2 == 239 &&
                lv_obj_get_height(landscapeKeyboard) == 156;
  for (auto* button : keyboardSuggestionButtons) {
    lv_area_t box; lv_obj_get_coords(button, &box);
    bounds &= box.x1 >= 0 && box.x2 < 320 && box.y1 >= 0 && box.y2 < keys.y1 &&
              lv_obj_get_width(button) == 98 && lv_obj_get_height(button) == 28;
  }
  check("Suggestions fit above unchanged keyboard", bounds);
  check("Starting suggestions contain single words", keyboardSuggestions.count == 3 &&
        strcmp(keyboardSuggestions.words[0], "I") == 0 && strcmp(keyboardSuggestions.words[1], "We") == 0);
  draft("mee");
  check("Typing never accepts a completion automatically", strcmp(lv_textarea_get_text(keyboardText), "mee") == 0 &&
        strcmp(keyboardSuggestions.words[0], "meet") == 0);
  lv_indev_drv_t driver; lv_indev_drv_init(&driver);
  driver.type = LV_INDEV_TYPE_POINTER; driver.read_cb = readTestKeyboardTouch;
  lv_indev_t* pointer = lv_indev_drv_register(&driver);
  bool tapped = false;
  if (pointer) {
    lv_obj_update_layout(keyboardScreen);
    lv_area_t box; lv_obj_get_coords(keyboardSuggestionButtons[0], &box);
    testKeyboardPoint = {(lv_coord_t)((box.x1 + box.x2) / 2), (lv_coord_t)((box.y1 + box.y2) / 2)};
    testKeyboardTouchState = LV_INDEV_STATE_PR;
    lv_indev_read_timer_cb(pointer->driver->read_timer);
    testKeyboardTouchState = LV_INDEV_STATE_REL;
    lv_indev_read_timer_cb(pointer->driver->read_timer);
    tapped = strcmp(lv_textarea_get_text(keyboardText), "meet ") == 0 && lv_textarea_get_cursor_pos(keyboardText) == 5;
    lv_indev_delete(pointer);
  }
  check("Actual LVGL touch inserts the selected completion", tapped);
  draft("On my ");
  check("Next word uses two-word context", strcmp(keyboardSuggestions.words[0], "way") == 0 &&
        acceptKeyboardSuggestion(0) && strcmp(lv_textarea_get_text(keyboardText), "On my way ") == 0);
  draft("MEE");
  check("Typed capitals are preserved", acceptKeyboardSuggestion(0) && strcmp(lv_textarea_get_text(keyboardText), "MEET ") == 0);
  draft("\xf0\x9f\x98\x80 mee");
  check("Emoji and character cursor survive completion", acceptKeyboardSuggestion(0) &&
        strcmp(lv_textarea_get_text(keyboardText), "\xf0\x9f\x98\x80 meet ") == 0 && lv_textarea_get_cursor_pos(keyboardText) == 7);
  draft("meeZZ later", 3);
  check("Editing inside a word preserves following text", acceptKeyboardSuggestion(0) &&
        strcmp(lv_textarea_get_text(keyboardText), "meet later") == 0 && lv_textarea_get_cursor_pos(keyboardText) == 5);
  char nearLimit[234] = {};
  memset(nearLimit, ' ', 229); memcpy(nearLimit + 229, "mee", 4);
  draft(nearLimit);
  check("Exact 233-byte completion omits trailing space", keyboardSuggestions.count == 1 && acceptKeyboardSuggestion(0) &&
        strlen(lv_textarea_get_text(keyboardText)) == 233 && lv_textarea_get_cursor_pos(keyboardText) == 233);
  char emojiDraft[241] = {};
  for (unsigned i = 0; i < 60; ++i) memcpy(emojiDraft + i * 4, "\xf0\x9f\x98\x80", 4);
  draft(emojiDraft);
  check("Byte counter detects over-limit Unicode drafts", keyboardSuggestions.count == 0 &&
        strcmp(lv_label_get_text(keyboardByteCount), "240/233") == 0 && strlen(lv_textarea_get_text(keyboardText)) == 240);
  draft("N0ABC");
  check("Callsigns are left alone", keyboardSuggestions.count == 0 && strcmp(lv_textarea_get_text(keyboardText), "N0ABC") == 0);
  draft("zzqxy");
  check("Unknown words stay editable", keyboardSuggestions.count == 0 && strcmp(lv_textarea_get_text(keyboardText), "zzqxy") == 0);
  for (const char* prefix : {"a", "s", "t", "w"}) draft(prefix);
  check("Lookup stays within a touchscreen frame budget", keyboardPredictionMaxUs < 50000);
  closeLandscapeKeyboard(false);
  lv_textarea_set_text(taDirectTo, "!0123abcd");
  openLandscapeKeyboard(taDirectTo, "Direct recipient", 9, false);
  check("Recipient IDs never show predictions", !keyboardPredictionEnabled && lv_obj_has_flag(keyboardSuggestionRow, LV_OBJ_FLAG_HIDDEN) &&
        strcmp(lv_textarea_get_text(keyboardText), "!0123abcd") == 0);
  closeLandscapeKeyboard(false);
  lv_textarea_set_text(taDirectInput, "meet at the trailhead");
  openLandscapeKeyboard(taDirectInput, "Direct message", 233, true);
  check("Direct message survives previous recipient length limit", keyboardPredictionEnabled &&
        strcmp(lv_textarea_get_text(keyboardText), "meet at the trailhead") == 0);
  closeLandscapeKeyboard(false);
  check("Closing returns to portrait without transmitting", !landscapeKeyboardOpen && lv_disp_get_hor_res(display) == 240 &&
        lv_disp_get_ver_res(display) == 320 && txHistoryCount == historyCount && txHistoryNext == historyNext);
  lv_textarea_set_text(taPublicInput, publicDraft.c_str());
  lv_textarea_set_text(taDirectInput, directDraft.c_str());
  lv_textarea_set_text(taDirectTo, recipient.c_str());
  activeChatInput = savedInput; landscapeKeyboardSendsMessage = savedSends;
  Serial.printf("[test-keyboard] complete: %s; max lookup %lu us\n", all ? "PASS" : "FAIL", (unsigned long)keyboardPredictionMaxUs);
  return all;
}

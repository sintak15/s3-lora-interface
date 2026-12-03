static bool messagePredictionInput(lv_obj_t* input, bool sendsMessage) {
  return input && sendsMessage && (input == taPublicInput || input == taDirectInput || input == taFamilyInput);
}

static void layoutKeyboardSuggestions(bool enabled) {
  if (!keyboardSuggestionRow || !keyboardText || !keyboardPrompt) return;
  lv_obj_set_y(keyboardPrompt, enabled ? 0 : 5);
  lv_obj_set_width(keyboardPrompt, enabled ? SCREEN_H - 96 : SCREEN_H - 16);
  lv_obj_set_y(keyboardText, enabled ? 20 : 24);
  lv_obj_set_style_pad_ver(keyboardText, enabled ? 4 : 8, 0);
  lv_obj_set_height(keyboardText, enabled ? 32 : 50);
  for (auto* object : {keyboardSuggestionRow, keyboardByteCount}) {
    if (enabled) lv_obj_clear_flag(object, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(object, LV_OBJ_FLAG_HIDDEN);
  }
}

static void refreshKeyboardSuggestions() {
  if (!landscapeKeyboardOpen || !keyboardPredictionEnabled || keyboardPredictionUpdating || !keyboardSuggestionRow) return;
  const char* text = lv_textarea_get_text(keyboardText);
  const size_t bytes = strlen(text);
  const size_t cursor = TextPrediction::byteCursor(text, lv_textarea_get_cursor_pos(keyboardText));
  if (keyboardSuggestions.bytes == bytes && keyboardSuggestions.cursor == cursor && keyboardSuggestions.hash == TextPrediction::textHash(text, bytes)) return;
  const uint32_t started = micros();
  keyboardSuggestions = TextPrediction::suggest(PredictionDictionary::english, text, cursor);
  keyboardPredictionLastUs = uint32_t(micros() - started);
  keyboardPredictionMaxUs = max(keyboardPredictionMaxUs, keyboardPredictionLastUs);
  char count[20]; snprintf(count, sizeof(count), "%u/233", (unsigned)bytes);
  lv_label_set_text(keyboardByteCount, count);
  lv_obj_set_style_text_color(keyboardByteCount, lv_color_hex(bytes > TextPrediction::messageBytes ? 0xFF5A5F : COLOR_MUTED), 0);
  for (size_t i = 0; i < TextPrediction::choices; ++i) {
    auto* button = keyboardSuggestionButtons[i];
    if (i < keyboardSuggestions.count) {
      lv_label_set_text(lv_obj_get_child(button, 0), keyboardSuggestions.words[i]);
      lv_obj_clear_flag(button, LV_OBJ_FLAG_HIDDEN);
    } else lv_obj_add_flag(button, LV_OBJ_FLAG_HIDDEN);
  }
  if (keyboardSuggestions.count) lv_obj_add_flag(keyboardSuggestionHint, LV_OBJ_FLAG_HIDDEN);
  else {
    lv_label_set_text(keyboardSuggestionHint, bytes > TextPrediction::messageBytes ? "Message exceeds byte limit" : "Keep typing");
    lv_obj_clear_flag(keyboardSuggestionHint, LV_OBJ_FLAG_HIDDEN);
  }
}

static bool acceptKeyboardSuggestion(size_t choice) {
  if (!landscapeKeyboardOpen || !keyboardPredictionEnabled) return false;
  const char* text = lv_textarea_get_text(keyboardText);
  const size_t cursor = TextPrediction::byteCursor(text, lv_textarea_get_cursor_pos(keyboardText));
  char accepted[TextPrediction::messageBytes + 1]; size_t next = 0;
  if (!TextPrediction::apply(text, cursor, keyboardSuggestions, choice, accepted, sizeof(accepted), next)) {
    refreshKeyboardSuggestions(); return false;
  }
  const size_t characters = TextPrediction::characterCursor(accepted, next);
  if (characters == TextPrediction::invalid) return false;
  keyboardPredictionUpdating = true;
  lv_textarea_set_text(keyboardText, accepted);
  lv_textarea_set_cursor_pos(keyboardText, (int32_t)characters);
  keyboardPredictionUpdating = false;
  refreshKeyboardSuggestions();
  return true;
}

static void buildKeyboardSuggestions() {
  keyboardByteCount = lv_label_create(keyboardScreen);
  styleBoundedLabel(keyboardByteCount, 80, COLOR_MUTED);
  lv_obj_set_style_text_align(keyboardByteCount, LV_TEXT_ALIGN_RIGHT, 0);
  lv_obj_align(keyboardByteCount, LV_ALIGN_TOP_RIGHT, -8, 0);
  lv_obj_add_flag(keyboardByteCount, LV_OBJ_FLAG_HIDDEN);
  keyboardSuggestionRow = lv_obj_create(keyboardScreen);
  lv_obj_remove_style_all(keyboardSuggestionRow);
  lv_obj_set_size(keyboardSuggestionRow, SCREEN_H - 16, 28);
  lv_obj_align(keyboardSuggestionRow, LV_ALIGN_TOP_MID, 0, 54);
  lv_obj_clear_flag(keyboardSuggestionRow, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  for (size_t i = 0; i < TextPrediction::choices; ++i) {
    auto* button = lv_btn_create(keyboardSuggestionRow);
    keyboardSuggestionButtons[i] = button;
    lv_obj_set_pos(button, int(i) * 103, 0);
    lv_obj_set_size(button, 98, 28);
    styleDarkObject(button, 0x102238);
    styleDarkBorder(button, i == 0 ? COLOR_ACCENT : COLOR_BORDER);
    lv_obj_set_style_radius(button, 6, 0);
    lv_obj_set_style_pad_all(button, 2, 0);
    lv_obj_clear_flag(button, LV_OBJ_FLAG_CLICK_FOCUSABLE | LV_OBJ_FLAG_SCROLL_ON_FOCUS);
    lv_obj_add_event_cb(button, [](lv_event_t* event) {
      acceptKeyboardSuggestion((size_t)(uintptr_t)lv_event_get_user_data(event));
    }, LV_EVENT_CLICKED, (void*)(uintptr_t)i);
    auto* label = lv_label_create(button);
    styleBoundedLabel(label, 90, COLOR_TEXT);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(label);
  }
  keyboardSuggestionHint = lv_label_create(keyboardSuggestionRow);
  styleBoundedLabel(keyboardSuggestionHint, SCREEN_H - 24, COLOR_MUTED);
  lv_obj_set_style_text_align(keyboardSuggestionHint, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_center(keyboardSuggestionHint);
  lv_obj_clear_flag(keyboardSuggestionHint, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_flag(keyboardSuggestionRow, LV_OBJ_FLAG_HIDDEN);
}

// A full-width map below the status bar. Only mapLayer moves while panning;
// chrome and navigation remain fixed and never forward button presses to it.
static void buildMapScreen() {
  lv_obj_set_size(pageGps, SCREEN_W, MAP_PLOT_H);
  lv_obj_set_pos(pageGps, 0, STATUS_BAR_H);
  lv_obj_set_style_pad_all(pageGps, 0, 0);
  lv_obj_set_style_radius(pageGps, 0, 0);
  lv_obj_clear_flag(pageGps, LV_OBJ_FLAG_SCROLLABLE);

  mapPlot = lv_obj_create(pageGps);
  lv_obj_remove_style_all(mapPlot);
  lv_obj_set_pos(mapPlot, 0, 0);
  lv_obj_set_size(mapPlot, MAP_PLOT_W, MAP_PLOT_H);
  lv_obj_set_style_bg_color(mapPlot, lv_color_hex(0x09182A), 0);
  lv_obj_set_style_bg_opa(mapPlot, LV_OPA_COVER, 0);
  lv_obj_clear_flag(mapPlot, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_ON_FOCUS);
  lv_obj_add_flag(mapPlot, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK);
  lv_obj_add_event_cb(mapPlot, mapDragEvent, LV_EVENT_ALL, nullptr);
  mapLayer = lv_obj_create(mapPlot);
  lv_obj_remove_style_all(mapLayer);
  lv_obj_set_pos(mapLayer, 0, 0);
  lv_obj_set_size(mapLayer, MAP_PLOT_W, MAP_PLOT_H);
  lv_obj_clear_flag(mapLayer, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  if (mapCanvasBuf) {
    mapCanvas = lv_canvas_create(mapLayer);
    lv_canvas_set_buffer(mapCanvas, mapCanvasBuf, MAP_PLOT_W, MAP_PLOT_H, LV_IMG_CF_TRUE_COLOR);
    lv_canvas_fill_bg(mapCanvas, lv_color_hex(0x09182A), LV_OPA_COVER);
    lv_obj_set_pos(mapCanvas, 0, 0);
    lv_obj_clear_flag(mapCanvas, LV_OBJ_FLAG_CLICKABLE);
  }
  for (size_t i = 0; i < MAP_DOT_COUNT; ++i) {
    mapDots[i] = lv_obj_create(mapLayer);
    styleDarkObject(mapDots[i], COLOR_ACCENT);
    lv_obj_set_size(mapDots[i], 8, 8);
    lv_obj_set_style_radius(mapDots[i], LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(mapDots[i], 0, 0);
    lv_obj_add_flag(mapDots[i], LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(mapDots[i], LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
  }

  lblMapNotice = lv_label_create(mapPlot);
  styleBoundedLabel(lblMapNotice, MAP_PLOT_W - 76, COLOR_TEXT, LV_LABEL_LONG_WRAP);
  lv_obj_set_style_text_align(lblMapNotice, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_style_bg_color(lblMapNotice, lv_color_hex(COLOR_BG), 0);
  lv_obj_set_style_bg_opa(lblMapNotice, LV_OPA_80, 0);
  lv_obj_set_style_pad_all(lblMapNotice, 6, 0);
  lv_label_set_text(lblMapNotice, "Waiting for location");
  lv_obj_align(lblMapNotice, LV_ALIGN_LEFT_MID, 8, -10);
  lv_obj_clear_flag(lblMapNotice, LV_OBJ_FLAG_CLICKABLE);

  mapChrome = lv_obj_create(mapPlot);
  lv_obj_remove_style_all(mapChrome);
  lv_obj_set_pos(mapChrome, 0, 0);
  lv_obj_set_size(mapChrome, MAP_PLOT_W, MAP_PLOT_H);
  lv_obj_clear_flag(mapChrome, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_ON_FOCUS);

  auto* sourceBadge = lv_obj_create(mapChrome);
  lv_obj_set_pos(sourceBadge, 60, 8);
  lv_obj_set_size(sourceBadge, MAP_PLOT_W - 132, 44);
  styleDarkObject(sourceBadge, 0x102238);
  styleDarkBorder(sourceBadge, COLOR_BORDER);
  lv_obj_set_style_bg_opa(sourceBadge, LV_OPA_90, 0);
  lv_obj_set_style_pad_all(sourceBadge, 2, 0);
  lv_obj_set_style_radius(sourceBadge, 8, 0);
  lv_obj_clear_flag(sourceBadge, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  lblMapStats = lv_label_create(sourceBadge);
  styleBoundedLabel(lblMapStats, MAP_PLOT_W - 140, COLOR_TEXT, LV_LABEL_LONG_WRAP);
  lv_obj_set_style_text_align(lblMapStats, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_style_text_line_space(lblMapStats, 0, 0);
  setReadoutText(lblMapStats, "Finding GPS\nFollowing");
  lv_obj_center(lblMapStats);

  lblMapCoverage = lv_label_create(mapChrome);
  styleBoundedLabel(lblMapCoverage, MAP_PLOT_W - 76, COLOR_TEXT);
  lv_obj_set_pos(lblMapCoverage, 8, 60);
  lv_obj_set_style_bg_color(lblMapCoverage, lv_color_hex(COLOR_BG), 0);
  lv_obj_set_style_bg_opa(lblMapCoverage, LV_OPA_80, 0);
  lv_obj_clear_flag(lblMapCoverage, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_flag(lblMapCoverage, LV_OBJ_FLAG_HIDDEN);

  mapScale = lv_obj_create(mapChrome);
  lv_obj_set_pos(mapScale, 8, MAP_PLOT_H - 89);
  lv_obj_set_size(mapScale, 90, 29);
  styleDarkObject(mapScale, COLOR_BG);
  lv_obj_set_style_bg_opa(mapScale, LV_OPA_80, 0);
  lv_obj_set_style_border_width(mapScale, 0, 0);
  lv_obj_set_style_pad_all(mapScale, 0, 0);
  lv_obj_set_style_radius(mapScale, 5, 0);
  lv_obj_clear_flag(mapScale, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  lblMapScale = lv_label_create(mapScale);
  styleBoundedLabel(lblMapScale, 82, COLOR_TEXT);
  lv_obj_set_pos(lblMapScale, 4, 0);
  mapScaleBar = lv_obj_create(mapScale);
  lv_obj_remove_style_all(mapScaleBar);
  lv_obj_set_pos(mapScaleBar, 4, 23);
  lv_obj_set_size(mapScaleBar, 60, 2);
  styleDarkObject(mapScaleBar, COLOR_TEXT);
  mapScaleEnd = lv_obj_create(mapScale);
  lv_obj_remove_style_all(mapScaleEnd);
  lv_obj_set_pos(mapScaleEnd, 63, 19);
  lv_obj_set_size(mapScaleEnd, 1, 6);
  styleDarkObject(mapScaleEnd, COLOR_TEXT);
  auto* scaleStart = lv_obj_create(mapScale);
  lv_obj_remove_style_all(scaleStart);
  lv_obj_set_pos(scaleStart, 4, 19);
  lv_obj_set_size(scaleStart, 1, 6);
  styleDarkObject(scaleStart, COLOR_TEXT);
  for (auto* child : {lblMapScale, mapScaleBar, mapScaleEnd, scaleStart}) lv_obj_clear_flag(child, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_flag(mapScale, LV_OBJ_FLAG_HIDDEN);

  auto button = [](const char* text, int x, int y, int width, lv_event_cb_t callback) {
    auto* object = lv_btn_create(mapChrome);
    lv_obj_set_pos(object, x, y);
    lv_obj_set_size(object, width, 44);
    styleDarkObject(object, 0x102238);
    styleDarkBorder(object, 0x365B82);
    lv_obj_set_style_bg_opa(object, LV_OPA_90, 0);
    lv_obj_set_style_radius(object, 10, 0);
    lv_obj_set_style_pad_all(object, 2, 0);
    lv_obj_set_style_bg_color(object, lv_color_hex(0x145875), LV_STATE_CHECKED);
    lv_obj_set_style_border_color(object, lv_color_hex(COLOR_ACCENT), LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(object, LV_OPA_50, LV_STATE_DISABLED);
    lv_obj_add_flag(object, LV_OBJ_FLAG_PRESS_LOCK);
    lv_obj_clear_flag(object, LV_OBJ_FLAG_EVENT_BUBBLE | LV_OBJ_FLAG_GESTURE_BUBBLE | LV_OBJ_FLAG_SCROLL_ON_FOCUS);
    lv_obj_add_event_cb(object, callback, LV_EVENT_CLICKED, nullptr);
    auto* label = lv_label_create(object);
    styleBoundedLabel(label, width - 8, COLOR_TEXT);
    lv_obj_set_style_text_font(label, UI_FONT_DEFAULT, 0);
    lv_obj_set_height(label, UI_FONT_DEFAULT->line_height);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_text(label, text);
    lv_obj_center(label);
    return object;
  };
  btnMapBack = button("", 8, 8, 44, [](lv_event_t*) { lv_event_send(btnNavBack, LV_EVENT_CLICKED, nullptr); });
  lv_obj_center(makeThemeIcon(btnMapBack, UiIcons::Id::Back, 24, COLOR_TEXT));
  btnMapCoverage = button("Z14", MAP_PLOT_W - 64, 8, 56, [](lv_event_t*) {
    showPage(pageMapCoverage);
    lastMapUiRefreshMs = 0;
    refreshMapUi();
  });
  lblMapZoom = lv_obj_get_child(btnMapCoverage, 0);
  btnMapZoomIn = button("+", MAP_PLOT_W - 52, 88, 44, [](lv_event_t*) { setMapZoom(mapView.zoom + 1); });
  btnMapZoomOut = button("-", MAP_PLOT_W - 52, 140, 44, [](lv_event_t*) { setMapZoom(mapView.zoom - 1); });
  for (auto* zoom : {btnMapZoomIn, btnMapZoomOut}) {
    auto* label = lv_obj_get_child(zoom, 0);
    lv_obj_set_style_text_font(label, UI_FONT_READABLE, 0);
    lv_obj_set_height(label, UI_FONT_READABLE->line_height);
    lv_obj_center(label);
  }
  btnMapHome = button("", 8, MAP_PLOT_H - 52, 44, [](lv_event_t*) { lv_event_send(btnNavHome, LV_EVENT_CLICKED, nullptr); });
  lv_obj_center(makeThemeIcon(btnMapHome, UiIcons::Id::Home, 24, COLOR_TEXT));
  btnMapFollow = button("Follow on", 60, MAP_PLOT_H - 52, MAP_PLOT_W - 128, [](lv_event_t*) { setMapFollow(!mapView.follow); });
  lblMapFollow = lv_obj_get_child(btnMapFollow, 0);
  btnMapLocate = button("", MAP_PLOT_W - 52, MAP_PLOT_H - 52, 44, [](lv_event_t*) { setMapFollow(true); });
  lv_obj_center(makeThemeIcon(btnMapLocate, UiIcons::Id::Gps, 24, COLOR_TEXT));
  updateMapControls();
}

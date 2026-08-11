# EXAMPLES.md

Quick-reference examples for every LVGL v8.x widget used in this project
(installed LVGL version: **8.4.0**, API style: `lv_obj_t *`, `lv_label_create`,
etc.).

The snippets below are meant to be read by an LLM agent (or human) that needs to
add or modify widgets in this codebase. They are **not** a separate program:
they assume LVGL is already initialized by the project port.

---

## Context: how this project runs LVGL

- LVGL runs in its **own FreeRTOS task** (`lvgl_v8_port.cpp`). The UI is
  updated by `lv_timer_handler()` inside that task.
- Any LVGL call made from `setup()`, `loop()` or another task **must** be
  wrapped with the project's mutex:

```c
lvgl_port_lock(-1);        // block until the mutex is acquired
/* ... LVGL calls ... */
lvgl_port_unlock();
```

- The active screen is `lv_scr_act()`. The app creates a full-screen
  `lv_tabview` with a single "Wi-Fi" tab.
- Fonts enabled in `src/lv_conf.h` (only these are linkable):
  `lv_font_montserrat_14`, `lv_font_montserrat_16`, `lv_font_montserrat_30`.
  `LV_FONT_DEFAULT` is montserrat_14.
- Colors: use `lv_color_black()`, `lv_color_white()`, `lv_color_hex(0xRRGGBB)`
  and the palette helpers `lv_palette_main(LV_PALETTE_BLUE)`,
  `lv_palette_lighten(...)`, `lv_palette_darken(...)`.

---

## Common patterns

### Creating an object on the current screen

```c
lv_obj_t * obj = lv_btn_create(lv_scr_act());
lv_obj_set_size(obj, 120, 40);
lv_obj_align(obj, LV_ALIGN_CENTER, 0, 0);
```

### Event callbacks

```c
static void my_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);   // e.g. LV_EVENT_CLICKED
    lv_obj_t * target   = lv_event_get_target(e);  // object that fired
    void * user_data    = lv_event_get_user_data(e); // optional payload
}

/* Register: */
lv_obj_add_event_cb(obj, my_event_cb, LV_EVENT_CLICKED, /* user_data */ NULL);
```

Common codes: `LV_EVENT_CLICKED`, `LV_EVENT_VALUE_CHANGED`, `LV_EVENT_PRESSED`,
`LV_EVENT_RELEASED`, `LV_EVENT_FOCUSED`, `LV_EVENT_ALL`.

### Styles

```c
static lv_style_t st;
lv_style_init(&st);
lv_style_set_bg_color(&st, lv_palette_main(LV_PALETTE_BLUE));
lv_style_set_text_color(&st, lv_color_white());
lv_style_set_radius(&st, 8);
lv_obj_add_style(obj, &st, 0);            /* selector 0 = main part, default state */
```

One-off style on an existing object (no `lv_style_t` needed):

```c
lv_obj_set_style_bg_color(obj, lv_color_black(), 0);
lv_obj_set_style_text_color(obj, lv_color_white(), 0);
```

### Timers (periodic UI update)

```c
static void timer_cb(lv_timer_t * t)
{
    lv_obj_t * lbl = (lv_obj_t *) lv_timer_get_user_data(t);
    lv_label_set_text_fmt(lbl, "Value: %d", lv_slider_get_value(slider));
}

lv_timer_t * tm = lv_timer_create(timer_cb, 500 /* ms */, lbl);
lv_timer_pause(tm);      // lv_timer_resume(tm); lv_timer_del(tm);
```

### Animation

```c
lv_anim_t a;
lv_anim_init(&a);
lv_anim_set_var(&a, obj);
lv_anim_set_exec_cb(&a, lv_obj_set_x);         /* animates obj->x */
lv_anim_set_values(&a, 0, 200);
lv_anim_set_time(&a, 1000);
lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
lv_anim_start(&a);
```

---

## Widget examples

### lv_label — static / formatted text

```c
lv_obj_t * lbl = lv_label_create(lv_scr_act());
lv_label_set_text(lbl, "Hello World!");
lv_label_set_text_fmt(lbl, "Firmware %d.%d.%d", 1, 2, 0);
lv_obj_set_style_text_font(lbl, &lv_font_montserrat_30, 0);
lv_obj_align(lbl, LV_ALIGN_CENTER, 0, -20);

/* Wrap long text: */
lv_label_set_long_mode(lbl, LV_LABEL_LONG_WRAP);
lv_obj_set_width(lbl, 300);

/* Read back: const char * s = lv_label_get_text(lbl); */
```

### lv_btn — button

```c
lv_obj_t * btn = lv_btn_create(lv_scr_act());
lv_obj_set_size(btn, 140, 50);
lv_obj_t * btn_lbl = lv_label_create(btn);
lv_label_set_text(btn_lbl, "Press");
lv_obj_center(btn_lbl);
lv_obj_add_event_cb(btn, my_event_cb, LV_EVENT_CLICKED, NULL);

/* Disable: lv_obj_add_state(btn, LV_STATE_DISABLED); */
/* Enable : lv_obj_clear_state(btn, LV_STATE_DISABLED); */
```

### lv_switch — on/off toggle

```c
lv_obj_t * sw = lv_switch_create(lv_scr_act());
lv_obj_add_state(sw, LV_STATE_CHECKED);                       /* turn on */
bool is_on = lv_obj_has_state(sw, LV_STATE_CHECKED);          /* read */
lv_obj_add_event_cb(sw, my_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
```

### lv_slider — draggable value

```c
lv_obj_t * sl = lv_slider_create(lv_scr_act());
lv_slider_set_range(sl, 0, 100);
lv_slider_set_value(sl, 50, LV_ANIM_ON);                      /* animate move */
int32_t v = lv_slider_get_value(sl);                          /* read */
lv_obj_add_event_cb(sl, my_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
```

### lv_bar — progress indicator (read-only)

```c
lv_obj_t * bar = lv_bar_create(lv_scr_act());
lv_bar_set_range(bar, 0, 100);
lv_bar_set_value(bar, 70, LV_ANIM_ON);
/* Update later: lv_bar_set_value(bar, new_value, LV_ANIM_ON); */
```

### lv_arc — adjustable arc (default draggable knob)

```c
lv_obj_t * arc = lv_arc_create(lv_scr_act());
lv_obj_set_size(arc, 150, 150);
lv_arc_set_range(arc, 0, 100);
lv_arc_set_value(arc, 60);
int32_t v = lv_arc_get_value(arc);

/* Make it read-only (just a gauge): */
lv_obj_remove_flag(arc, LV_OBJ_FLAG_CLICKABLE);
```

### lv_checkbox — checkable label

```c
lv_obj_t * cb = lv_checkbox_create(lv_scr_act());
lv_checkbox_set_text(cb, "Accept terms");
lv_obj_add_state(cb, LV_STATE_CHECKED);
bool checked = lv_obj_has_state(cb, LV_STATE_CHECKED);
```

### lv_dropdown — pop-up selection list

```c
lv_obj_t * dd = lv_dropdown_create(lv_scr_act());
lv_dropdown_set_options(dd, "Red\nGreen\nBlue");   /* options separated by \n */
lv_dropdown_set_selected(dd, 1);                    /* pre-select "Green" */
lv_obj_add_event_cb(dd, my_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

/* Read selection (index 0..2): */
uint16_t sel = lv_dropdown_get_selected(dd);
```

### lv_textarea — single/multi-line text input

```c
lv_obj_t * ta = lv_textarea_create(lv_scr_act());
lv_textarea_set_one_line(ta, true);
lv_textarea_set_placeholder_text(ta, "Your SSID");
lv_textarea_set_password_mode(ta, true);          /* dots instead of chars */
lv_obj_set_width(ta, 300);

const char * txt = lv_textarea_get_text(ta);      /* read */
lv_textarea_set_text(ta, "my network");           /* write */

/* Show a keyboard when the textarea is focused: */
lv_obj_t * kb = lv_keyboard_create(lv_scr_act());
lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
lv_obj_add_event_cb(ta, my_event_cb, LV_EVENT_ALL, kb);
```

### lv_keyboard — on-screen keyboard

```c
lv_obj_t * kb = lv_keyboard_create(lv_scr_act());
lv_keyboard_set_textarea(kb, ta);                 /* attach to a textarea */
lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);          /* start hidden */
lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN);        /* show */
/* Usually driven by LV_EVENT_FOCUSED on the textarea; see ta_event_cb in
 * src/app/ui/ui.c for the exact show/hide pattern used in this repo. */
```

### lv_table — grid of strings

```c
lv_obj_t * table = lv_table_create(lv_scr_act());
lv_table_set_row_cnt(table, 3);
lv_table_set_col_cnt(table, 2);
lv_table_set_col_width(table, 0, 100);
lv_table_set_cell_value(table, 0, 0, "Name");
lv_table_set_cell_value(table, 1, 0, "Ana");
lv_table_set_cell_value(table, 2, 0, "Bob");
```

### lv_img — image

```c
LV_IMG_DECLARE(img_lvgl_logo);                    /* declare an image declared in some .c file */
lv_obj_t * img = lv_img_create(lv_scr_act());
lv_img_set_src(img, &img_lvgl_logo);
```

### lv_line — connected points

```c
static lv_point_t points[] = { {5, 5}, {40, 40}, {80, 5} };
lv_obj_t * line = lv_line_create(lv_scr_act());
lv_line_set_points(line, points, 3);
lv_obj_add_style(line, &style_line, 0);           /* style_line sets line_color/width */
```

### lv_roller — scrollable single-choice wheel

```c
lv_obj_t * roll = lv_roller_create(lv_scr_act());
lv_roller_set_options(roll, "Mon\nTue\nWed\nThu", LV_ROLLER_MODE_NORMAL);
lv_roller_set_selected(roll, 1, LV_ANIM_OFF);
char buf[16];
lv_roller_get_selected_str(roll, buf, sizeof(buf));  /* read as string */
```

### lv_btnmatrix — grid of buttons

```c
static const char * map[] = {"1", "2", "3",
                             "\n",            /* line break */
                             "4", "5", "6",
                             ""};             /* terminating entry, required */

lv_obj_t * bm = lv_btnmatrix_create(lv_scr_act());
lv_btnmatrix_set_map(bm, map);
lv_obj_add_event_cb(bm, my_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
/* In the callback: uint16_t id = lv_btnmatrix_get_selected_btn(bm); */
```

### lv_canvas — draw pixels manually

```c
static lv_color_t cbuf[LV_CANVAS_BUF_SIZE_TRUE_COLOR(120, 80)];

lv_obj_t * canvas = lv_canvas_create(lv_scr_act());
lv_canvas_set_buffer(canvas, cbuf, 120, 80, LV_IMG_CF_TRUE_COLOR);
lv_canvas_fill_bg(canvas, lv_color_black(), LV_OPA_COVER);

lv_draw_rect_dsc_t dsc;
lv_draw_rect_dsc_init(&dsc);
dsc.bg_color = lv_palette_main(LV_PALETTE_BLUE);
dsc.radius = 4;
lv_canvas_draw_rect(canvas, 10, 10, 60, 30, &dsc);
```

### lv_animimg — animated image (multiple frames)

```c
LV_IMG_DECLARE(img_frame_1);
LV_IMG_DECLARE(img_frame_2);
const void * frames[] = { &img_frame_1, &img_frame_2 };

lv_obj_t * anim = lv_animimg_create(lv_scr_act());
lv_animimg_set_src(anim, frames, 2);           /* array + count */
lv_animimg_set_duration(anim, 500);            /* ms for one full loop */
lv_animimg_start(anim);
```

### lv_calendar — date picker

```c
lv_obj_t * cal = lv_calendar_create(lv_scr_act());
lv_calendar_set_today_date(cal, 2026, 8, 10);
lv_calendar_set_showed_date(cal, 2026, 8);
lv_obj_add_event_cb(cal, my_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

/* In the callback: */
lv_calendar_date_t date;
if(lv_calendar_get_pressed_date(cal, &date) == LV_RES_OK) {
    /* date.year, date.month, date.day */
}
```

### lv_chart — line / bar / scatter charts

```c
lv_obj_t * chart = lv_chart_create(lv_scr_act());
lv_chart_set_type(chart, LV_CHART_TYPE_LINE);
lv_chart_set_point_count(chart, 10);
lv_chart_set_range(chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100);

lv_chart_series_t * ser = lv_chart_add_series(
    chart, lv_palette_main(LV_PALETTE_BLUE), LV_CHART_AXIS_PRIMARY_Y);

lv_chart_set_next_value(chart, ser, 42);       /* append (scrolls old points) */
lv_chart_set_value_by_id(chart, ser, 3, 80);   /* set point #3 explicitly */
lv_chart_refresh(chart);
```

### lv_colorwheel — color picker

```c
lv_obj_t * cw = lv_colorwheel_create(lv_scr_act(), true /* knob on top */);
lv_colorwheel_set_rgb(cw, lv_color_hex(0x0078ff));   /* set color */
lv_color_t c = lv_colorwheel_get_rgb(cw);            /* read RGB color */
```

### lv_imgbtn — image-based button

```c
LV_IMG_DECLARE(img_btn_off);
LV_IMG_DECLARE(img_btn_on);

lv_obj_t * ib = lv_imgbtn_create(lv_scr_act());
lv_imgbtn_set_src(ib, LV_IMGBTN_STATE_RELEASED, NULL, &img_btn_off, NULL);
lv_imgbtn_set_src(ib, LV_IMGBTN_STATE_CHECKED_RELEASED, NULL, &img_btn_on, NULL);
lv_obj_add_flag(ib, LV_OBJ_FLAG_CHECKABLE);    /* toggles to CHECKED state */
```

### lv_led — indicator light

```c
lv_obj_t * led = lv_led_create(lv_scr_act());
lv_led_set_color(led, lv_palette_main(LV_PALETTE_RED));
lv_led_on(led);                                /* lv_led_off(led); */
lv_led_set_brightness(led, 128);               /* 0..255 */
```

### lv_list — vertical list with text headers and buttons

```c
lv_obj_t * list = lv_list_create(lv_scr_act());
lv_list_add_text(list, "Menu");
lv_obj_t * item = lv_list_add_btn(list, LV_SYMBOL_WIFI, "Wi-Fi");
lv_obj_add_event_cb(item, my_event_cb, LV_EVENT_CLICKED, NULL);
```

### lv_menu — hierarchical side-menu / page navigation

```c
lv_obj_t * menu = lv_menu_create(lv_scr_act());

lv_obj_t * root = lv_menu_page_create(menu, NULL);
lv_menu_set_page(menu, root);
lv_obj_t * cont = lv_menu_cont_create(root);
lv_obj_t * lbl = lv_label_create(cont);
lv_label_set_text(lbl, "Settings");
```

### lv_meter — gauge with arcs / scales / needles

```c
lv_obj_t * meter = lv_meter_create(lv_scr_act());
lv_obj_set_size(meter, 200, 200);

lv_meter_scale_t * sc = lv_meter_add_scale(meter);
lv_meter_set_scale_ticks(meter, sc, 10 /*cnt*/, 2 /*w*/, 10 /*len*/,
                         lv_palette_main(LV_PALETTE_GREY));
lv_meter_set_scale_major_ticks(meter, sc, 4 /*nth*/, 4 /*w*/, 15 /*len*/,
                               lv_color_black(), 15 /*label_gap*/);

lv_meter_indicator_t * ind = lv_meter_add_needle_line(
    meter, sc, 4 /*width*/, lv_palette_main(LV_PALETTE_RED), -25 /*r_mod*/);
lv_meter_set_indicator_value(meter, ind, 60);

/* Update later: lv_meter_set_indicator_value(meter, ind, new_value); */
```

### lv_msgbox — modal dialog with buttons

```c
static const char * btns[] = {"OK", "Cancel", ""};  /* "" terminates the list */

lv_obj_t * mbox = lv_msgbox_create(NULL, "Title", "Message body", btns, false);
lv_obj_center(mbox);
lv_obj_add_event_cb(mbox, my_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

/* In the callback, the pressed button id is: */
/* uint16_t id = lv_msgbox_get_active_btn(mbox); */
/* Close with: lv_msgbox_close(mbox); */
```

### lv_span — mixed-style text (colored words inside one label)

```c
lv_obj_t * label = lv_label_create(lv_scr_act());
lv_obj_set_width(label, 300);
lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);

lv_span_t * s1 = lv_spangroup_new_span(label);
lv_span_set_text(s1, "Hello ");
lv_style_set_text_color(&s1->style, lv_palette_main(LV_PALETTE_RED));

lv_span_t * s2 = lv_spangroup_new_span(label);
lv_span_set_text(s2, "world");
lv_style_set_text_color(&s2->style, lv_palette_main(LV_PALETTE_GREEN));
```

### lv_spinbox — number input with +/- buttons

```c
lv_obj_t * sb = lv_spinbox_create(lv_scr_act());
lv_spinbox_set_range(sb, -100, 100);
lv_spinbox_set_digit_format(sb, 4 /*digits*/, 2 /*separator pos*/);
lv_spinbox_set_value(sb, 50);
lv_spinbox_step_next(sb);    /* edit next digit  */
lv_spinbox_step_prev(sb);    /* edit prev digit  */
int32_t v = lv_spinbox_get_value(sb);
```

### lv_spinner — animated loading indicator

```c
lv_obj_t * sp = lv_spinner_create(lv_scr_act(), 1000 /*time ms*/, 60 /*angle*/);
lv_obj_set_size(sp, 100, 100);
lv_obj_align(sp, LV_ALIGN_CENTER, 0, 0);
```

### lv_tabview — tabs (used by the app shell)

```c
lv_obj_t * tv = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, 50 /*btn h*/);
lv_obj_t * tab1 = lv_tabview_add_tab(tv, "Tab 1");
lv_obj_t * tab2 = lv_tabview_add_tab(tv, "Tab 2");

/* Children are created inside the tab objects: */
lv_label_create(tab1);   /* then style/align it */
```

### lv_tileview — swipeable full-screen tiles

```c
lv_obj_t * tv = lv_tileview_create(lv_scr_act());
lv_obj_t * tile1 = lv_tileview_add_tile(tv, 0 /*col*/, 0 /*row*/, LV_DIR_RIGHT);
lv_obj_t * tile2 = lv_tileview_add_tile(tv, 1 /*col*/, 0 /*row*/, LV_DIR_LEFT);
lv_obj_set_style_bg_color(tile1, lv_palette_main(LV_PALETTE_RED), 0);
lv_obj_set_style_bg_color(tile2, lv_palette_main(LV_PALETTE_BLUE), 0);
```

### lv_win — window with title bar and close button

```c
lv_obj_t * win = lv_win_create(lv_scr_act(), 40 /*header height*/);
lv_win_add_title(win, "Window");
lv_obj_t * close_btn = lv_win_add_btn(win, LV_SYMBOL_CLOSE, 40);
lv_obj_add_event_cb(close_btn, my_event_cb, LV_EVENT_CLICKED, NULL);

/* Real content goes inside the window body: */
lv_obj_t * cont = lv_win_get_content(win);
lv_obj_t * lbl = lv_label_create(cont);
lv_label_set_text(lbl, "Body text");
```

---

## Reference: symbols

`LV_SYMBOL_*` constants are usable as label/list/button text (e.g.
`LV_SYMBOL_WIFI`, `LV_SYMBOL_CLOSE`, `LV_SYMBOL_ENVELOPE`,
`LV_SYMBOL_TINT`). See `src/app/ui/ui.c` (the Wi-Fi tab) for a real usage of a
textarea + button + `wifi_utils_*` flow.

## Adding a widget to the app UI

1. In `src/app/ui/ui.c`, add the widget to the Wi-Fi tab (the `wifi_create`
   function) or create a new tab:

```c
lv_obj_t * t2 = lv_tabview_add_tab(tv, "My tab");
my_widget_create(t2);
```

2. Wrap any LVGL call that happens outside the LVGL task with
   `lvgl_port_lock(-1)` / `lvgl_port_unlock()`.

3. Rebuild: `~/.platformio/penv/bin/pio run` (must end with `[SUCCESS]`).

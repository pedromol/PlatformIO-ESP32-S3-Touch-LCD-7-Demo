/**
 * @file ui.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "ui.h"
#include "services/wifi/wifi_utils.h"

#include <stdio.h>
#include <string.h>

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef enum {
    DISP_SMALL,
    DISP_MEDIUM,
    DISP_LARGE,
} disp_size_t;

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void wifi_create(lv_obj_t * parent);
static void color_changer_create(lv_obj_t * parent);

static void color_changer_event_cb(lv_event_t * e);
static void color_event_cb(lv_event_t * e);
static void ta_event_cb(lv_event_t * e);
static void connect_btn_event_cb(lv_event_t * e);
static void disconnect_btn_event_cb(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/
static disp_size_t disp_size;

static lv_obj_t * tv;
static lv_style_t style_text_muted;
static lv_style_t style_title;
static lv_style_t style_bullet;

static lv_obj_t * status_label;
static lv_obj_t * ssid_ta;
static lv_obj_t * pwd_ta;
static lv_obj_t * connect_btn;
static lv_obj_t * disconnect_btn;

static const lv_font_t * font_large;
static const lv_font_t * font_normal;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void app_ui_init(void)
{
    if(LV_HOR_RES <= 320) disp_size = DISP_SMALL;
    else if(LV_HOR_RES < 720) disp_size = DISP_MEDIUM;
    else disp_size = DISP_LARGE;

    font_large = LV_FONT_DEFAULT;
    font_normal = LV_FONT_DEFAULT;

    lv_coord_t tab_h;
    if(disp_size == DISP_LARGE) {
        tab_h = 70;
        LV_LOG_WARN("LV_FONT_MONTSERRAT_24 is not enabled for the app UI. Using LV_FONT_DEFAULT instead.");
        font_normal    = &lv_font_montserrat_16;
    }
    else if(disp_size == DISP_MEDIUM) {
        tab_h = 45;
        LV_LOG_WARN("LV_FONT_MONTSERRAT_20 is not enabled for the app UI. Using LV_FONT_DEFAULT instead.");
        font_normal    = &lv_font_montserrat_14;
    }
    else {   /* disp_size == DISP_SMALL */
        tab_h = 45;
        LV_LOG_WARN("LV_FONT_MONTSERRAT_18 is not enabled for the app UI. Using LV_FONT_DEFAULT instead.");
        LV_LOG_WARN("LV_FONT_MONTSERRAT_12 is not enabled for the app UI. Using LV_FONT_DEFAULT instead.");
    }

    lv_theme_default_init(NULL, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), LV_THEME_DEFAULT_DARK,
                          font_normal);

    lv_style_init(&style_text_muted);
    lv_style_set_text_opa(&style_text_muted, LV_OPA_50);

    lv_style_init(&style_title);
    lv_style_set_text_font(&style_title, font_large);

    lv_style_init(&style_bullet);
    lv_style_set_border_width(&style_bullet, 0);
    lv_style_set_radius(&style_bullet, LV_RADIUS_CIRCLE);

    tv = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, tab_h);

    lv_obj_set_style_text_font(lv_scr_act(), font_normal, 0);

    if(disp_size == DISP_LARGE) {
        lv_obj_t * tab_btns = lv_tabview_get_tab_btns(tv);
        lv_obj_set_style_pad_left(tab_btns, LV_HOR_RES / 2, 0);

        lv_obj_t * label = lv_label_create(lv_scr_act());
        lv_obj_add_style(label, &style_title, 0);
        lv_label_set_text(label, "Home Assistant");
        lv_obj_align(label, LV_ALIGN_TOP_LEFT, 15, 8);

        label = lv_label_create(lv_scr_act());
        lv_label_set_text(label, "Control Panel");
        lv_obj_add_style(label, &style_text_muted, 0);
        lv_obj_align(label, LV_ALIGN_TOP_LEFT, 15, 38);
    }

    lv_obj_t * t1 = lv_tabview_add_tab(tv, "Wi-Fi");
    wifi_create(t1);

    color_changer_create(tv);
}

void app_ui_set_status_desc(const char * txt)
{
    if(status_label != NULL) {
        lv_label_set_text(status_label, txt);
    }
}

void app_ui_set_connected(bool connected)
{
    if(connect_btn != NULL) lv_obj_clear_state(connect_btn, LV_STATE_DISABLED);
    if(disconnect_btn != NULL) lv_obj_clear_state(disconnect_btn, LV_STATE_DISABLED);

    if(connected) {
        if(connect_btn != NULL) lv_obj_add_state(connect_btn, LV_STATE_DISABLED);
    }
    else {
        if(disconnect_btn != NULL) lv_obj_add_state(disconnect_btn, LV_STATE_DISABLED);
    }
}

void app_ui_close(void)
{
    /*Delete all animation*/
    lv_anim_del(NULL, NULL);

    lv_obj_clean(lv_scr_act());

    lv_style_reset(&style_text_muted);
    lv_style_reset(&style_title);
    lv_style_reset(&style_bullet);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wifi_create(lv_obj_t * parent)
{
    lv_obj_t * panel = lv_obj_create(parent);
    lv_obj_set_width(panel, lv_pct(100));
    lv_obj_set_height(panel, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(panel, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(panel, 8, 0);

    lv_obj_t * title = lv_label_create(panel);
    lv_label_set_text(title, "Your Wi-Fi");
    lv_obj_add_style(title, &style_title, 0);

    lv_obj_t * status = lv_label_create(panel);
    lv_obj_add_style(status, &style_text_muted, 0);
    status_label = status;
    lv_label_set_text(status, "Not connected");
    lv_label_set_long_mode(status, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(status, lv_pct(100));

    lv_obj_t * ssid_label = lv_label_create(panel);
    lv_label_set_text(ssid_label, "SSID");
    lv_obj_add_style(ssid_label, &style_text_muted, 0);

    ssid_ta = lv_textarea_create(panel);
    lv_textarea_set_one_line(ssid_ta, true);
    lv_textarea_set_placeholder_text(ssid_ta, "Your SSID");
    lv_obj_set_width(ssid_ta, lv_pct(100));

    lv_obj_t * pwd_label = lv_label_create(panel);
    lv_label_set_text(pwd_label, "Password");
    lv_obj_add_style(pwd_label, &style_text_muted, 0);

    pwd_ta = lv_textarea_create(panel);
    lv_textarea_set_one_line(pwd_ta, true);
    lv_textarea_set_password_mode(pwd_ta, true);
    lv_textarea_set_placeholder_text(pwd_ta, "Wi-Fi password");
    lv_obj_set_width(pwd_ta, lv_pct(100));

    connect_btn = lv_btn_create(panel);
    lv_obj_set_width(connect_btn, lv_pct(100));
    lv_obj_set_height(connect_btn, LV_SIZE_CONTENT);
    lv_obj_add_event_cb(connect_btn, connect_btn_event_cb, LV_EVENT_ALL, NULL);
    lv_obj_t * label = lv_label_create(connect_btn);
    lv_label_set_text(label, "Connect");
    lv_obj_center(label);

    disconnect_btn = lv_btn_create(panel);
    lv_obj_set_width(disconnect_btn, lv_pct(100));
    lv_obj_set_height(disconnect_btn, LV_SIZE_CONTENT);
    lv_obj_add_state(disconnect_btn, LV_STATE_DISABLED);
    lv_obj_add_event_cb(disconnect_btn, disconnect_btn_event_cb, LV_EVENT_ALL, NULL);
    label = lv_label_create(disconnect_btn);
    lv_label_set_text(label, "Disconnect");
    lv_obj_center(label);

    /*Create a keyboard*/
    lv_obj_t * kb = lv_keyboard_create(lv_scr_act());
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(ssid_ta, ta_event_cb, LV_EVENT_ALL, kb);
    lv_obj_add_event_cb(pwd_ta, ta_event_cb, LV_EVENT_ALL, kb);
}

static void color_changer_create(lv_obj_t * parent)
{
    static lv_palette_t palette[] = {
        LV_PALETTE_BLUE, LV_PALETTE_GREEN, LV_PALETTE_BLUE_GREY,  LV_PALETTE_ORANGE,
        LV_PALETTE_RED, LV_PALETTE_PURPLE, LV_PALETTE_TEAL, _LV_PALETTE_LAST
    };

    lv_obj_t * color_cont = lv_obj_create(parent);
    lv_obj_remove_style_all(color_cont);
    lv_obj_set_flex_flow(color_cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(color_cont, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_add_flag(color_cont, LV_OBJ_FLAG_FLOATING);

    lv_obj_set_style_bg_color(color_cont, lv_color_white(), 0);
    lv_obj_set_style_pad_right(color_cont, disp_size == DISP_SMALL ? LV_DPX(47) : LV_DPX(55), 0);
    lv_obj_set_style_bg_opa(color_cont, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(color_cont, LV_RADIUS_CIRCLE, 0);

    if(disp_size == DISP_SMALL) lv_obj_set_size(color_cont, LV_DPX(52), LV_DPX(52));
    else lv_obj_set_size(color_cont, LV_DPX(60), LV_DPX(60));

    lv_obj_align(color_cont, LV_ALIGN_BOTTOM_RIGHT, - LV_DPX(10),  - LV_DPX(10));

    uint32_t i;
    for(i = 0; palette[i] != _LV_PALETTE_LAST; i++) {
        lv_obj_t * c = lv_btn_create(color_cont);
        lv_obj_set_style_bg_color(c, lv_palette_main(palette[i]), 0);
        lv_obj_set_style_radius(c, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_opa(c, LV_OPA_TRANSP, 0);
        lv_obj_set_size(c, 20, 20);
        lv_obj_add_event_cb(c, color_event_cb, LV_EVENT_ALL, &palette[i]);
        lv_obj_clear_flag(c, LV_OBJ_FLAG_SCROLL_ON_FOCUS);
    }

    lv_obj_t * btn = lv_btn_create(parent);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(btn, lv_color_white(), LV_STATE_CHECKED);
    lv_obj_set_style_pad_all(btn, 10, 0);
    lv_obj_set_style_radius(btn, LV_RADIUS_CIRCLE, 0);
    lv_obj_add_event_cb(btn, color_changer_event_cb, LV_EVENT_ALL, color_cont);
    lv_obj_set_style_shadow_width(btn, 0, 0);
    lv_obj_set_style_bg_img_src(btn, LV_SYMBOL_TINT, 0);

    if(disp_size == DISP_SMALL) {
        lv_obj_set_size(btn, LV_DPX(42), LV_DPX(42));
        lv_obj_align(btn, LV_ALIGN_BOTTOM_RIGHT, -LV_DPX(15), -LV_DPX(15));
    }
    else {
        lv_obj_set_size(btn, LV_DPX(50), LV_DPX(50));
        lv_obj_align(btn, LV_ALIGN_BOTTOM_RIGHT, -LV_DPX(15), -LV_DPX(15));
    }
}

static void color_changer_anim_cb(void * var, int32_t v)
{
    lv_obj_t * obj = var;
    lv_coord_t max_w = lv_obj_get_width(lv_obj_get_parent(obj)) - LV_DPX(20);
    lv_coord_t w;

    if(disp_size == DISP_SMALL) {
        w = lv_map(v, 0, 256, LV_DPX(52), max_w);
        lv_obj_set_width(obj, w);
        lv_obj_align(obj, LV_ALIGN_BOTTOM_RIGHT, - LV_DPX(10),  - LV_DPX(10));
    }
    else {
        w = lv_map(v, 0, 256, LV_DPX(60), max_w);
        lv_obj_set_width(obj, w);
        lv_obj_align(obj, LV_ALIGN_BOTTOM_RIGHT, - LV_DPX(10),  - LV_DPX(10));
    }

    if(v > LV_OPA_COVER) v = LV_OPA_COVER;

    uint32_t i;
    for(i = 0; i < lv_obj_get_child_cnt(obj); i++) {
        lv_obj_set_style_opa(lv_obj_get_child(obj, i), v, 0);
    }

}

static void color_changer_event_cb(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        lv_obj_t * color_cont = lv_event_get_user_data(e);
        if(lv_obj_get_width(color_cont) < LV_HOR_RES / 2) {
            lv_anim_t a;
            lv_anim_init(&a);
            lv_anim_set_var(&a, color_cont);
            lv_anim_set_exec_cb(&a, color_changer_anim_cb);
            lv_anim_set_values(&a, 0, 256);
            lv_anim_set_time(&a, 200);
            lv_anim_start(&a);
        }
        else {
            lv_anim_t a;
            lv_anim_init(&a);
            lv_anim_set_var(&a, color_cont);
            lv_anim_set_exec_cb(&a, color_changer_anim_cb);
            lv_anim_set_values(&a, 256, 0);
            lv_anim_set_time(&a, 200);
            lv_anim_start(&a);
        }
    }
}
static void color_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);

    if(code == LV_EVENT_FOCUSED) {
        lv_obj_t * color_cont = lv_obj_get_parent(obj);
        if(lv_obj_get_width(color_cont) < LV_HOR_RES / 2) {
            lv_anim_t a;
            lv_anim_init(&a);
            lv_anim_set_var(&a, color_cont);
            lv_anim_set_exec_cb(&a, color_changer_anim_cb);
            lv_anim_set_values(&a, 0, 256);
            lv_anim_set_time(&a, 200);
            lv_anim_start(&a);
        }
    }
    else if(code == LV_EVENT_CLICKED) {
        lv_palette_t * palette_primary = lv_event_get_user_data(e);
        lv_palette_t palette_secondary = (*palette_primary) + 3; /*Use another palette as secondary*/
        if(palette_secondary >= _LV_PALETTE_LAST) palette_secondary = 0;
        lv_theme_default_init(NULL, lv_palette_main(*palette_primary), lv_palette_main(palette_secondary),
                              LV_THEME_DEFAULT_DARK, font_normal);
    }
}

static void ta_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * ta = lv_event_get_target(e);
    lv_obj_t * kb = lv_event_get_user_data(e);
    if(code == LV_EVENT_FOCUSED) {
        if(lv_indev_get_type(lv_indev_get_act()) != LV_INDEV_TYPE_KEYPAD) {
            lv_keyboard_set_textarea(kb, ta);
            lv_obj_set_style_max_height(kb, LV_HOR_RES * 2 / 3, 0);
            lv_obj_update_layout(tv);   /*Be sure the sizes are recalculated*/
            lv_obj_set_height(tv, LV_VER_RES - lv_obj_get_height(kb));
            lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN);
            lv_obj_scroll_to_view_recursive(ta, LV_ANIM_OFF);
        }
    }
    else if(code == LV_EVENT_DEFOCUSED) {
        lv_keyboard_set_textarea(kb, NULL);
        lv_obj_set_height(tv, LV_VER_RES);
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
        lv_indev_reset(NULL, ta);

    }
    else if(code == LV_EVENT_READY || code == LV_EVENT_CANCEL) {
        lv_obj_set_height(tv, LV_VER_RES);
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_state(ta, LV_STATE_FOCUSED);
        lv_indev_reset(NULL, ta);   /*To forget the last clicked object to make it focusable again*/
    }
}

static void connect_btn_event_cb(lv_event_t * e)
{
    if(lv_event_get_code(e) != LV_EVENT_CLICKED) return;

    if(ssid_ta == NULL) return;
    const char * ssid = lv_textarea_get_text(ssid_ta);
    if(ssid == NULL || strlen(ssid) == 0) return;

    const char * pwd = (pwd_ta != NULL) ? lv_textarea_get_text(pwd_ta) : "";
    wifi_utils_begin(ssid, pwd);

    if(status_label != NULL) {
        char buf[96];
        snprintf(buf, sizeof(buf), "Connecting to %s...", ssid);
        lv_label_set_text(status_label, buf);
    }
}

static void disconnect_btn_event_cb(lv_event_t * e)
{
    if(lv_event_get_code(e) != LV_EVENT_CLICKED) return;

    wifi_utils_disconnect();

    if(status_label != NULL) {
        lv_label_set_text(status_label, "Disconnected");
    }
}


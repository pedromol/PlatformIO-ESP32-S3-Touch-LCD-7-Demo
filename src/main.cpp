#include <Arduino.h>
#include <esp_display_panel.hpp>

#include <lvgl.h>
#include "core/lvgl_v8_port.h"
#include "app/ui/ui.h"
#include "services/wifi/wifi_utils.h"

using namespace esp_panel::drivers;
using namespace esp_panel::board;

static bool wifi_was_connected = false;

void setup()
{
    Serial.begin(115200);

    bool auto_connect = wifi_utils_load_saved();
    if(auto_connect) {
        Serial.printf("Saved Wi-Fi config found for \"%s\", connecting...\n", wifi_utils_get_ssid());
    }

    Serial.println("Initializing board");
    Board *board = new Board();
    board->init();

    auto lcd = board->getLCD();
    // When avoid tearing function is enabled, the frame buffer number should be set in the board driver
    lcd->configFrameBufferNumber(LVGL_PORT_DISP_BUFFER_NUM);
    auto lcd_bus = lcd->getBus();
    /**
     * As the anti-tearing feature typically consumes more PSRAM bandwidth, for the ESP32-S3, we need to utilize the
     * "bounce buffer" functionality to enhance the RGB data bandwidth.
     * This feature will consume `bounce_buffer_size * bytes_per_pixel * 2` of SRAM memory.
     */
    if (lcd_bus->getBasicAttributes().type == ESP_PANEL_BUS_TYPE_RGB) {
        static_cast<BusRGB *>(lcd_bus)->configRGB_BounceBufferSize(lcd->getFrameWidth() * 10);
    }
    assert(board->begin());

    Serial.println("Initializing LVGL");
    lvgl_port_init(board->getLCD(), board->getTouch());

    Serial.println("Creating UI");
    /* Lock the mutex due to the LVGL APIs are not thread-safe */
    lvgl_port_lock(-1);

    /**
     * Create the simple labels
     */
    lv_obj_t *label_1 = lv_label_create(lv_scr_act());
    lv_label_set_text(label_1, "Hello World!");
    lv_obj_set_style_text_font(label_1, &lv_font_montserrat_30, 0);
    lv_obj_align(label_1, LV_ALIGN_CENTER, 0, -20);
    lv_obj_t *label_2 = lv_label_create(lv_scr_act());
    lv_label_set_text_fmt(
        label_2, "ESP32_Display_Panel (%d.%d.%d)",
        ESP_PANEL_VERSION_MAJOR, ESP_PANEL_VERSION_MINOR, ESP_PANEL_VERSION_PATCH
    );
    lv_obj_set_style_text_font(label_2, &lv_font_montserrat_16, 0);
    lv_obj_align_to(label_2, label_1, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
    lv_obj_t *label_3 = lv_label_create(lv_scr_act());
    lv_label_set_text_fmt(label_3, "LVGL (%d.%d.%d)", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);
    lv_obj_set_style_text_font(label_3, &lv_font_montserrat_16, 0);
    lv_obj_align_to(label_3, label_2, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);

    /* Launch the application UI */
    app_ui_init();

    /* Dark mode: black background + white text */
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_black(), 0);
    lv_obj_set_style_text_color(lv_scr_act(), lv_color_white(), 0);

    if(auto_connect) {
        char status_txt[96];
        snprintf(status_txt, sizeof(status_txt), "Connecting to %s...", wifi_utils_get_ssid());
        app_ui_set_status_desc(status_txt);
    }

    /* Release the mutex */
    lvgl_port_unlock();
}

void loop()
{
    bool connected = wifi_utils_is_connected();

    if(connected && !wifi_was_connected) {
        wifi_utils_save_credentials();

        char status_txt[64];
        snprintf(status_txt, sizeof(status_txt), "This is %s at %s",
                 wifi_utils_get_ip(), wifi_utils_get_ssid());
        Serial.printf("WiFi connected: %s (%s)\n", wifi_utils_get_ssid(), wifi_utils_get_ip());

        lvgl_port_lock(-1);
        app_ui_set_connected(true);
        app_ui_set_status_desc(status_txt);
        lvgl_port_unlock();
    }
    else if(!connected && wifi_was_connected) {
        Serial.println("WiFi disconnected");

        lvgl_port_lock(-1);
        app_ui_set_connected(false);
        lvgl_port_unlock();
    }

    wifi_was_connected = connected;
    delay(100);
}

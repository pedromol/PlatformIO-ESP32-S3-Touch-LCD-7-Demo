# ESP32-S3 Touch LCD 7" — Application Firmware (PlatformIO)

PlatformIO application firmware for the **Waveshare ESP32-S3-Touch-LCD-7** board.
It boots into an **LVGL v8** touch UI with a single **Wi-Fi** tab where you can
type an SSID/password on the display and connect or disconnect. The board
auto-reconnects to the last saved network on boot (credentials stored in NVS).

The project started as a trimmed-down copy of the Espressif LVGL porting
example (with the LVGL **widgets demo**) and has since evolved into a
standalone application: the demo-only tabs, assets and the LVGL demo umbrella
were removed, and the UI/source tree was reorganized into a production layout.

## Hardware

- **Board**: Waveshare ESP32-S3-Touch-LCD-7
- **Display**: 7-inch RGB LCD (800x480)
- **Driver**: ST7262 (RGB Interface)
- **Touch**: GT911 (I2C)
- **Backlight / Reset**: controlled through the CH422G IO expander

## Project structure

```
.
├── platformio.ini                 # Build configuration (board, flags, lib deps)
├── src/
│   ├── main.cpp                   # Entry point: board + LVGL init, UI + Wi-Fi lifecycle
│   ├── lv_conf.h                  # LVGL configuration
│   ├── board/
│   │   └── esp_panel_board_custom_conf.h  # Pin / driver config for this board
│   ├── core/
│   │   └── lvgl_v8_port.h/.cpp    # LVGL porting layer (display/touch + task loop)
│   ├── app/
│   │   └── ui/
│   │       └── ui.h/.c            # Application UI (tabview, Wi-Fi tab, keyboard)
│   └── services/
│       └── wifi/
│           └── wifi_utils.h/.cpp  # Wi-Fi service (station mode + NVS credentials)
```

## Prerequisites

- [PlatformIO](https://platformio.org/) (VS Code extension or CLI)
- Python 3.10+ (used by PlatformIO)

## Build and run

> Use the penv PlatformIO core. The system `pio` in `PATH` is obsolete and fails
> with a Python version error.

```bash
~/.platformio/penv/bin/pio run               # build
~/.platformio/penv/bin/pio run -t upload     # build and flash to the board (USB)
~/.platformio/penv/bin/pio device monitor    # serial monitor (115200 baud)
```

## Configuration

- **Board / pins**: `src/board/esp_panel_board_custom_conf.h`
- **LVGL settings**: `src/lv_conf.h`
  - `LV_MEM_SIZE` should be at least 48KB.
  - `LV_USE_DEMO_WIDGETS` is disabled (`0`) — the project no longer ships LVGL demos.
- **Build / libraries**: `platformio.ini`
  - Uses `lvgl` (v8.3.x), `ESP32_Display_Panel`, `ESP32_IO_Expander` and
    `esp-lib-utils`.
  - Include roots: `src` and `src/board` (for the custom board config).

## Wi-Fi

- The **Wi-Fi** tab (in `src/app/ui/ui.c`) lets you type an **SSID** and
  **password** and press **Connect** / **Disconnect** on the screen.
- All Wi-Fi logic lives in `src/services/wifi/wifi_utils.*` (API prefix
  `wifi_utils_`). `main.cpp` drives the lifecycle: auto-connect from saved NVS
  credentials on boot (`wifi_utils_load_saved()`), persist on first connect
  (`wifi_utils_save_credentials()`), and push state to the UI through
  `app_ui_set_status_desc()` and `app_ui_set_connected()` under the
  `lvgl_port_lock()` mutex.
- Credentials are stored in NVS (namespace `wifi`, keys `ssid`, `password`).

## Notes

- PSRAM is enabled (OPI) as required by the RGB panel.
- Anti-tearing mode is enabled by default (see `LVGL_PORT_AVOID_TEARING_MODE`
  in `src/core/lvgl_v8_port.h`).

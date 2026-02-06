# LVGL Porting Example (PlatformIO)

This is a PlatformIO port of the `09_lvgl_Porting` example for the Waveshare ESP32-S3-Touch-LCD-7 board.

## Hardware Support
- **Board**: Waveshare ESP32-S3-Touch-LCD-7
- **Display**: 7-inch RGB LCD (800x480) with GT911 Touch
- **Driver**: ST7262 (RGB Interface)

## Prerequisites
- [PlatformIO](https://platformio.org/) (VS Code Extension or CLI)

## Build and Run
1.  Open this folder in VS Code with PlatformIO extension.
2.  Wait for dependencies to download.
3.  Build the project:
    - Click the **Build** icon (check mark) in the status bar.
    - Or run `pio run` in the terminal.
4.  Upload to the board:
    - Connect the board via USB.
    - Click the **Upload** icon (arrow) in the status bar.
    - Or run `pio run -t upload`.

## Configuration
- **Hardware Config**: The board pins and settings are defined in `src/esp_panel_board_custom_conf.h`.
- **LVGL Config**: LVGL settings are in `src/lv_conf.h`.
- **Dependencies**: Managed via `platformio.ini`.

## Notes
- The project uses `esp-arduino-libs/ESP32_Display_Panel` and `lvgl`.
- PSRAM is enabled (OPI) as required for the RGB panel.

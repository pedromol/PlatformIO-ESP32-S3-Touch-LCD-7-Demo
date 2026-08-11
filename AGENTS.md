# AGENTS.md

Guidance for AI agents and contributors working in this repository.

## ⚠️ CRITICAL RULE — NEVER TOUCH DOT-DIRECTORIES

> **YOU MUST NOT READ, WRITE, MODIFY, LIST, SEARCH, OR IN ANY WAY ACCESS ANY
> DIRECTORY WHOSE NAME STARTS WITH A DOT (`.`) — e.g. `.pio`, `.ralph`, `.vscode`,
> `.git`, `.opencode`.**
>
> **THIS IS A HARD RULE. IT APPLIES TO ALL TOOLS AND ALL COMMANDS (READ, WRITE,
> EDIT, GLOB, GREP, BASH, ETC.).**
>
> **IF A TOOL OR COMMAND WOULD TOUCH A DOT-DIRECTORY, YOU MUST REFUSE TO RUN IT
> AND EXPLAIN WHY TO THE USER.**

## Project overview

PlatformIO application firmware for the **Waveshare ESP32-S3-Touch-LCD-7** board
that boots into an **LVGL v8** touch UI. The project started as the Espressif
`08_lvgl_Porting` example (LVGL **widgets demo**) but has been turned into a
standalone application: the other LVGL demos (`benchmark`, `music`,
`keypad_encoder`, `stress`), the upstream Profile/Analytics/Shop tabs and their
assets were removed and must NOT be reintroduced.

The UI is a single **Wi-Fi** tab (SSID/password fields + Connect/Disconnect)
plus the hooks (`app_ui_set_status_desc()`, `app_ui_set_connected()`) that
`main.cpp` uses to report Wi-Fi status. Wi-Fi logic lives in
`src/services/wifi/wifi_utils.*` (station mode + NVS credential storage,
namespace `wifi`).

## Environment notes

- Multiple PlatformIO cores are installed on this machine. The system `pio` in
  `PATH` is obsolete (6.1.16, Python 3.9) and fails with
  `Python version must be 3.10...`. Always use the penv core:

  ```bash
  ~/.platformio/penv/bin/pio --version   # 6.1.19
  ~/.platformio/penv/bin/pio run
  ```

## Commands

```bash
~/.platformio/penv/bin/pio run                 # build
~/.platformio/penv/bin/pio run -t upload       # build + flash over USB
~/.platformio/penv/bin/pio device monitor      # serial monitor (115200 baud)
```

After any change that touches compilation (source edits, deletions, config),
run `~/.platformio/penv/bin/pio run` and confirm it ends with `[SUCCESS]`.

## Project structure

```
platformio.ini                     # board, build flags, lib deps
src/
  main.cpp                         # entry point: init board + LVGL, launch UI, Wi-Fi lifecycle
  lv_conf.h                        # LVGL config
  board/
    esp_panel_board_custom_conf.h  # board pin/driver config (Waveshare 7" RGB)
  core/
    lvgl_v8_port.h / lvgl_v8_port.cpp  # LVGL porting (display/touch/task/mutex)
  app/
    ui/
      ui.h / ui.c                  # application UI (tabview, Wi-Fi tab, keyboard)
  services/
    wifi/
      wifi_utils.h / wifi_utils.cpp    # Wi-Fi station helpers + NVS credential storage
```

## Conventions

- **LVGL version**: v8.3.x API (e.g. `lv_obj_t`, `lv_label_create`). Do not mix
  LVGL v9 APIs.
- **Framework**: Arduino (`framework = arduino`). Code is C++ (`setup`/`loop`);
  the UI file is plain C (`ui.c`) compiled as C — do not rename it to `.cpp`.
- **Board config**: any hardware/pin change goes in
  `src/board/esp_panel_board_custom_conf.h` (include root `-I src/board` in
  `platformio.ini`). The file is generated from Espressif templates; keep the
  `*_FILE_VERSION_*` macros intact.
- **LVGL config**: widget toggles live in `src/lv_conf.h`.
  `LV_USE_DEMO_WIDGETS` is `0` (no LVGL demos are built); `LV_MEM_SIZE` must
  stay >= 48KB.
- **UI include**: `src/app/ui/ui.c` includes `services/wifi/wifi_utils.h`
  (relative to the `-I src` include root) and calls it directly from the
  Connect/Disconnect handlers.
- **UI customization**: `src/app/ui/ui.c` is no longer upstream LVGL. Only the
  Wi-Fi tab (`wifi_create()`) remains, along with the tabview shell, the
  status label and the exported hooks
  `app_ui_set_status_desc()` / `app_ui_set_connected()`.
  Keep these; don't revert to upstream or reintroduce the removed tabs/assets.
- **Wi-Fi**: all Wi-Fi logic lives in `src/services/wifi/wifi_utils.*` (API
  prefix `wifi_utils_`). `main.cpp` drives the lifecycle: auto-connect from
  saved NVS credentials on boot (`wifi_utils_load_saved()`), persist on first
  connect (`wifi_utils_save_credentials()`), and push state to the UI under the
  `lvgl_port_lock()` mutex. The NVS namespace is `wifi` (keys `ssid`,
  `password`).

## Do / Don't

- Do launch the UI from `main.cpp` via `app_ui_init()`.
- Do route Wi-Fi through `wifi_utils.*`; never call `WiFi.` / `Preferences`
  directly from `main.cpp` or the UI.
- Don't reintroduce the removed demos or reference `LV_USE_DEMO_BENCHMARK`,
  `LV_USE_DEMO_MUSIC`, `LV_USE_DEMO_STRESS`, `LV_USE_DEMO_KEYPAD_AND_ENCODER`
  or `LV_USE_DEMO_WIDGETS` as a build requirement.
- Don't commit secrets, `.pio/`, or auto-generated `.vscode/` files (`.pio` is
  already gitignored).
- Only commit when explicitly asked.

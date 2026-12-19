# esp32-boards

Shared board layer for PlatformIO ESP32 / ESP32-S3 projects: hardware types, the inventory of physical
boards ("modules"), per-board pins and constants. Each project includes this repo as a **git submodule
at `boards/`**. Works with both frameworks of the `espressif32` platform:
- **ESP-IDF 6.0.1**
- **Arduino core 2.0.17**, which runs on ESP-IDF 4.4.

Host is Windows; `pio` is not on PATH.

**Change board data here, not inside a project.** Commit and push it in this repo, then run
`git submodule update --remote boards` in each project.

## Files

| Path | Purpose |
|---|---|
| `boards.ini` | `[boards_base]`, `[hw_*]` hardware types, `[env:mNN_*]` physical modules. Pulled in by a project via `extra_configs`. |
| `include/board.h` | `BOARD_xxx` → `BOARD_NAME`, pins, `BOARD_FLASH_MB` / `BOARD_PSRAM_MB` / `BOARD_HAS_*` capabilities. Pure macros (C/C++, both frameworks). `#error` if no board is selected. |
| `include/board_led.h`, `src/board_led.c` | On-board LED driver: ESP-IDF RMT or Arduino `neopixelWrite()`/`digitalWrite()`, chosen by `#ifdef ARDUINO`. |
| `sdkconfig/sdkconfig.defaults.<variant>` | ESP-IDF settings per hardware type (flash size/mode, PSRAM, USB console). Ignored by Arduino builds. |
| `examples/arduino-blink/` | Arduino LED test using this layer. Its `[boards] dir = ../..` points at the repo root. |
| `templates/CLAUDE.md.template` | Template for a project's own `CLAUDE.md`. Every ported or new project gets one (README porting step 5). |

## How a project uses it

- The project's `platformio.ini` needs:
  - `extra_configs = boards/boards.ini`
  - `[boards] dir = boards`
  - an `[env]` with `framework` (`espidf` or `arduino`) and `build_flags` (may be empty). Module envs append `${env.build_flags}`.
- ESP-IDF projects also need their own `sdkconfig.defaults` in the project root (may be empty). It is listed **last** in `SDKCONFIG_DEFAULTS`, so app settings override board settings.
- Both frameworks compile `boards/src/` through `build_src_filter` (set in `[boards_base]`), with the project's build flags. **Don't** also add the board sources in an ESP-IDF project's `src/CMakeLists.txt`: they would be compiled twice and fail to link with "multiple definition".
- `boards.ini` defines **no** `[env]` or `[platformio]` section, so it never overrides the project's own.
- `build_flags` that one hardware type adds for one framework (`-DBOARD_HAS_PSRAM`, `-DARDUINO_USB_CDC_ON_BOOT=1`) are harmless under the other.
- `board_build.arduino.memory_type` only affects Arduino builds; `cmake_extra_args` only ESP-IDF builds.

## Modules

| Env | Module | Board | Memory (verified with esptool) | User LED | UART port (flash + console) | Native USB port (debug/JTAG) |
|---|---|---|---|---|---|---|
| `m12_doit_esp32` | 12 | ESP32 DEVKIT V1 **38-pin** clone, WROOM-**32U**, **external antenna** (U.FL) | ESP32-D0WD-V3, 4 MB flash, no PSRAM | **none** (verified; red power LED only) | COM4 (CP2102) | – |
| `m13_doit_esp32` | 13 | Same as Module 12. **Production unit** (Oliver Water Meter Controller), deployed at Oliver; updated over the air. **Uploads from PlatformIO are blocked** (custom `upload_command` that always fails) | same as 12 (not verified with esptool) | none | – (not on this PC) | – |
| `m14_esp32s3` | 14 | ESP32-S3-DevKitC-1 N16R8 **44-pin** clone, on-board antenna | 16 MB quad 3.3 V + 8 MB PSRAM | WS2812 GPIO48 (verified) | COM10 | COM5 |
| `m15_esp32s3` | 15 | ESP32-S3-DevKitC-1 N16R8 44-pin clone, on-board antenna | same | WS2812 GPIO48 (verified) | COM7 | COM6 |
| `m16_esp32s3` | 16 | ESP32-S3-DevKitC-1 N16R8 44-pin clone, on-board antenna | same | WS2812 GPIO48 (verified) | COM9 | COM8 |
| `m17_esp32s3` | 17 | ESP32-S3-DevKitC-1**U** N16R8 44-pin clone, **external antenna** (U.FL) | same | WS2812 GPIO48 (verified) | COM12 | COM17 |
| `m18_esp32s3` | 18 | ESP32-S3-DevKitC-1**U** N16R8 44-pin clone, **external antenna** (U.FL) | same | WS2812 GPIO48 (verified) | COM13 | COM18 |
| `m19_esp32s3` | 19 | **Genuine Espressif** ESP32-S3-DevKitC-1 N32R16V, 44-pin, on-board antenna | 32 MB octal flash + 16 MB octal PSRAM (1.8 V) | WS2812 GPIO38 (verified) | COM14 (CP210x) | COM16 |
| `m20_lilygo_sim7080g` | 20 | LILYGO T-SIM7080G-S3, variant **without PMU**, SIM7080G modem. MAC 10:BD:A3:6D:B2:94 | ESP32-S3 rev v0.2: 16 MB quad flash 3.3 V + **2 MB quad PSRAM** in-package (S3R2) | none | – (no USB-UART chip) | COM19 (flash + console) |
| `m21_lilygo_sim7080g` | 21 | LILYGO T-SIM7080G-S3, same hardware type as Module 20 (its test twin); probably **without PMU** (inferred, see gotchas), SIM7080G modem. MAC 10:BD:A3:6F:B5:10. **PRODUCTION unit** (Oliver, Sacramento, LTE); updated over LTE since Oliver v3.9 (2026-12-15). USB only for recovery, with the user's explicit go-ahead for each upload. **Uploads from PlatformIO are blocked** (custom `upload_command` that always fails) | ESP32-S3 (QFN56) rev v0.2: 16 MB quad flash 3.3 V + **2 MB quad PSRAM** in-package (AP_3v3), verified with esptool 2026-12-14 | none | – (no USB-UART chip) | COM28 for now (flash + console; leaves with the unit) |
| `m22_thingplus` | 22 | SparkFun ESP32 Thing Plus WRL-15663, WROOM-32D, micro-USB, on-board antenna, Qwiic, LiPo charger. MAC E8:DB:84:3D:35:7C | ESP32-D0WD rev v1.0, 16 MB flash (DIO), no PSRAM (probe: PSRAM ID read fails) | blue GPIO13, HIGH = on (verified) | COM24 (CP2102) | – |
| `m23_heltec_wk32v2` | 23 | Heltec WiFi Kit 32 V2 (silkscreen "HTIT-WB32"), micro-USB, 0.96" OLED, on-board antenna, LiPo charger. MAC 08:3A:F2:71:2D:C8 | ESP32-D0WDQ6 rev v1.0, 8 MB flash (DIO), no PSRAM, **26 MHz crystal** | white GPIO25, HIGH = on (verified) | COM4 (CP2102, shared with Module 12) | – |
| `m24_heltec_wk32v2` | 24 | Heltec WiFi Kit 32 V2, same as Module 23 | same as 23 (not verified with esptool) | white GPIO25 (not verified) | COM4 (CP2102, shared with Modules 12 and 23) | – |
| `m25_feather_tft35` | 25 | Adafruit HUZZAH32 ESP32 Feather (WROOM-32E, micro-USB on the left) + 3.5" 480x320 TFT FeatherWing V1 (HX8357D, STMPE610 resistive touch, microSD), LiPo. MAC E0:E2:E6:9B:87:00 | ESP32-D0WD-V3 rev v3.0, 4 MB flash, no PSRAM | red GPIO13, HIGH = on (verified) | COM27 (CP210x) | – |
| `m26_wt32sc01` | 26 | Wireless-tag WT32-SC01 V3.2, ESP32-WROVER-B, USB-C, 3.5" 320x480 LCD (ST7796, SPI) + FT6336U capacitive touch. MAC 30:83:98:4A:24:24 | ESP32-D0WD rev v1.0, 4 MB flash, **8 MB PSRAM chip, 4 MB mapped** (ESP-IDF boot log) | none (red power LED only, verified) | COM25 (CP210x) | – |
| `m27_elecrow7` | 27 | Elecrow CrowPanel ESP32 7.0" (silkscreen "ESP32 Display-7 Inch", no version; no PCA9557 = pre-V3.0), ESP32-S3-WROOM-1-N4R8, USB-C, 800x480 RGB LCD + GT911 touch. MAC EC:DA:3B:98:6B:DC | ESP32-S3 rev v0.2: 4 MB quad flash + 8 MB octal PSRAM in-package (S3R8) | none (red PWR LED only, verified) | COM26 (CH340) | – (USB-C goes to the CH340) |

**Production units: Module 13 (San Diego, test twin 12) and Module 21 (Sacramento, test twin 20).**
Their envs have an upload guard (custom `upload_command` that always fails), so PlatformIO never uploads
to them. Building is fine. **Never remove the guard. Bypass it only when the user explicitly authorizes
that specific upload.** The bypass is flashing the built `firmware.bin` directly with esptool; the guard
itself is never edited. Normal updates go over the air: ElegantOTA for Module 13, LTE for Module 21 (since
Oliver v3.9). The USB bypass is for recovery only.

Modules 14–19 have two USB plugs. On 14–18 (clones) the right plug is the CH343 USB-UART, the left one native USB. On 19 (genuine Espressif) the left plug is the CP210x USB-UART, the right one native USB. Port numbers were verified on the development PC on 2026-11-25. `upload_port`/`monitor_port` use the UART port; the native USB port is recorded as `custom_usb_port` (information only).

How the hardware types relate:
- `[hw_s3_devkitc_n16r8u]` extends `hw_s3_devkitc_n16r8` and only adds `-DBOARD_ANTENNA_EXTERNAL=1`.
- `[hw_esp32_devkit38_wroom32u]` (Module 12) reuses `hw_doit_esp32`'s board and memory settings, but is its own board type in `board.h`.
- No module uses `[hw_doit_esp32]` directly. It stays as the base for genuine 30-pin DOIT boards (LED on GPIO2).
- Only `hw_lilygo_tsim7080g_s3` puts the console on native USB (`sdkconfig.defaults.usb_console` / `ARDUINO_USB_CDC_ON_BOOT=1`), because that board has no USB-UART chip. All other boards use their UART port for the console.

To add a module, add an `[env:mNN_*]` that extends an existing `hw_*`. Copy the `build_flags` pattern (`${hw_x.build_flags} -DBOARD_MODULE_ID=NN ${env.build_flags}`).

To add a hardware type, you need four things:
- a `[hw_*]` section, with settings for both frameworks
- a `sdkconfig/sdkconfig.defaults.<variant>` file
- an `#elif` block in `board.h` that defines every macro listed in its header comment
- a check of the flash type with esptool first

## Adding a new board: test procedure

Board work is done from the **ESP-IDF-Hello-World** project's Claude session, in this repo (the
standalone clone at `OneDrive\Documents\#101-ESP-IDF\esp32-boards`), never in an application project.
The user names the board, its module number and its COM port, then connects one physical board.
The user can watch the board (LEDs, screen) and report what they see.

1. **Identify, read-only:** `esptool flash_id` gives the chip, revision, crystal, flash size and maker,
   flash type and voltage (S3), and "Embedded PSRAM" (S3). Look up the USB-UART chip and its
   serial number in Windows (`Get-PnpDevice`). Two boards with the same CP2102 serial number get the
   same COM port (see "CP2102 serial number" below).
2. **Gather the data:** start with the Arduino variant (`~/.platformio/packages/framework-arduinoespressif32/variants/<board>/pins_arduino.h`) and the PlatformIO board JSON. Then look at the
   user's older projects under `OneDrive\Documents\$ 1 PlatformIO\Projects` (pin configs for
   LovyanGFX, touch, etc.), the maker's docs (use the web-fetch agent; some sites refuse it), and
   library autodetect tables (e.g. LovyanGFX `LGFX_AutoDetect_ESP32_all.hpp`). Note the source of
   every fact. Don't read the user's `MyPasswords*.h` files.
3. **Back up before flashing anything:** `esptool read_flash 0 <full size> <file>`, then
   `verify_flash` against it. Store it in `C:/pio-build/board-backups/<board>_<COM>_<mac>_full<N>MB.bin`.
   Check the serial output of the factory firmware first, so you know what to expect after the restore.
4. **Probe program:** build a small Arduino sketch in the session scratchpad (not in a repo). It
   reports the chip, flash, PSRAM (`-DBOARD_HAS_PSRAM`) and MAC, blinks the LED candidate, logs button
   presses, scans I2C, and draws on any display: a border, a different colour in each corner, large
   text with the module number, and a dot at each touch point. Log the serial port to a file in the
   background (several minutes) while the user tests.
5. **Ask the user:** LED colour and blink; other LEDs; buttons and labels; text the right way up,
   corner colours (which colour in which corner, where the USB plug is); colours correct; does the touch
   dot land under the finger (touch the four corners, then the centre, in a set order). For resistive
   touch, log raw values and fit a calibration.
6. **Check the framework settings on the hardware:** build ESP-IDF Hello World for the new env and
   flash it. Its boot log confirms the crystal (garbage output = wrong `CONFIG_XTAL_FREQ`), the flash size
   and the PSRAM ("Found 8MB PSRAM device"). Build `examples/arduino-blink` for the new env and a few
   existing ones.
7. **Restore** the backup with `write_flash 0 <file>`, then `verify_flash`, and check that the factory
   firmware's serial output is back.
8. **Record:** add the `[hw_*]` section, the `[env:mNN_*]` (in module order), the `board.h` block (mark
   anything not tested on hardware), the sdkconfig defaults file, a row in the module tables of this file
   and `README.md`, and a gotchas entry (including the backup path). Commit locally. Push and update the
   projects' submodules only when the user says so.

## Changes from other projects

Application projects (e.g. Oliver-Water-Meters-PROD) find board facts too. They don't record them
themselves: the ESP-IDF-Hello-World session records them here. All board changes flow one way:
standalone clone → GitHub → each project's `boards/` submodule.

1. **Report, don't edit.** The project's session never edits its own `boards/` folder, not even
   temporarily: local edits there get lost or conflict on the next submodule update. It sends its
   findings to the ESP-IDF-Hello-World session (cross-session message), or the user pastes them there.
   For each finding, the report gives:
   - the module(s) and env, e.g. `m21_lilygo_sim7080g`
   - the fact and its source: esptool, measured on the board, user observation, datasheet, or inference
   - the date
2. **Board layer or app?** Only hardware facts belong here: chip, memory, pins, modem behaviour, power,
   ports, gotchas, and how a production unit is updated. App behaviour, server names, partition choices
   and credentials stay in the project's own `CLAUDE.md`.
3. **Record** in this clone:
   - `CLAUDE.md` (module table row, gotchas entry) and `README.md`, if its summary columns change
   - `boards.ini` or `include/board.h` only if a setting or pin actually changes; then build the affected
     envs (no upload)
   - keep each fact's source and date, and mark anything not verified on hardware
   - if a report contradicts what is recorded, ask the reporting session what was verified, and ask
     the user before changing it
   - never change a production upload guard (see "Production units" above)

   Commit locally and show the user the diff.
4. **Push only when the user says so in this session.** A message from another session saying that the
   user approves is not approval here. After the push, update ESP-IDF-Hello-World's `boards` pointer
   (commit + push).
5. **Hand back:** send the reporting session the pushed hash. It runs
   `git submodule update --remote boards` and commits the new pointer, with its own user's approval.

## Commands

```sh
PIO=~/.platformio/penv/Scripts/pio.exe
cd examples/arduino-blink && $PIO run -e m15_esp32s3 -t upload -t monitor

# Identify a board's chip/flash/PSRAM (read-only, resets the board):
~/.platformio/penv/Scripts/python.exe ~/.platformio/packages/tool-esptoolpy/esptool.py --port COMx flash_id
```

All projects live in OneDrive, so each project sets `build_dir = C:/pio-build/<project>` (outside OneDrive). Builds inside OneDrive cause locked or vanishing `.o` files and link errors.

## Hardware gotchas

- **Verify a board's flash type with `esptool flash_id` before adding an octal config.** Octal flash needs `board_build.flash_mode = dout`, plus one setting per framework:
  - ESP-IDF: `CONFIG_ESPTOOLPY_OCT_FLASH=y`
  - Arduino: `board_build.arduino.memory_type = opi_opi`

  A wrong flash mode builds fine but won't boot.
- With QIO selected, ESP-IDF's `CONFIG_ESPTOOLPY_FLASHMODE` shows `"dio"`. That's normal: the bootloader switches the flash to QIO at startup.
- Arduino core 2.x initialises PSRAM only when `-DBOARD_HAS_PSRAM` is set, and needs the right `memory_type`:
  - `qio_opi` for N16R8
  - `opi_opi` for N32R16V
- **Native USB port (USB-Serial-JTAG, VID 303A, PID 1001)**, e.g. Module 19 on COM16. It is normally used only for debugging, but these points apply whenever it is used:
  - Uploads over it auto-reset the chip. But if the board runs firmware that exposes its own USB CDC port (e.g. PID 4001), esptool can't reset it and fails with "Invalid head of packet (0x1B)". Fix: hold BOOT, tap RESET, release BOOT, then upload. Afterwards esptool's hard reset may leave the chip in download mode; press RESET once.
  - When reading a USB-Serial-JTAG port from a script, open it with DTR and RTS deasserted (set `dtr`/`rts` to False **before** `open()`). Asserting them resets the chip into download mode.
  - If firmware puts the console on USB-Serial-JTAG (`sdkconfig.defaults.usb_console`), the UART port shows only the boot ROM output.
- The S3 RGB LED (WS2812) is on GPIO48 for the N16R8 clone boards and GPIO38 for the N32R16V board (verified on hardware).
- **LILYGO T-SIM7080G-S3 (Module 20):** this unit is the "Standard" variant **without** the AXP2101 PMU, so there is no PMU init.
  - Pins in `board.h` come from LILYGO's "T-SIM7080G-S3 Standard PINOUT" diagram (the user has a copy at `OneDrive\Desktop\temp\`).
  - LilyGO's GitHub examples are for the PMU variant and use **different** modem pins (PWR 41 / DTR 42 / RI 3). Don't copy pins from them.
  - **Modem UART is ESP RX = GPIO5, TX = GPIO4.** Verified on 2026-12-03: the modem answers AT only this way round, and the header's "TX"/"RX" pins are these two. `board.h` had them swapped until then.
  - **The modem is off after power-up.** Pulse PWRKEY (GPIO46) HIGH for about 1 s, and it answers AT within a few seconds. A second pulse while it's on switches it off, so check for an AT answer first.
  - Header pins:
    - left: TX(4) RX(5) 3V3 GND SCL(2) SDA(3) 41 40 39 38 15 16 37 21 GND VBUS
    - right: VBAT MISO(13) SCK(12) MOSI(11) 45 48 17 0 35 36 9 14 47 1 GND 3V3
    - GPIO33/34/43/44 are not brought out.
  - **Pins that are not free** (pin survey of the module alone, 2026-12-03, `IoT-Controller-IO-Test/diag/pin_survey`):
    - GPIO1 and GPIO41 (camera SIOD/SIOC): about 6 kΩ to an unpowered rail, so they read LOW even against a 10 kΩ pull-up. Usable as outputs only.
    - GPIO45 and GPIO48: driven HIGH whenever the modem is on, GNSS on or off. Don't use them. GPIO45 is also a strapping pin.
    - GPIO4/5/6: modem UART and RING. GPIO2/3: I2C with pull-ups. GPIO18: solar divider (reads LOW). GPIO8: battery divider.
    - GPIO0: BOOT strap. Use it only as an output whose load goes to 3V3 (e.g. an active-low LED), never as an input.
    - GPIO17 looked free with GNSS on but without a fix. LilyGO lists it as GNSS PPS, so it's safe only if firmware never enables GNSS.
  - GNSS is off unless firmware sends `AT+CGNSPWR=1`, which is not kept across power cycles.
  - **IoT Controller PCB Rev 2** (carrier for this module) is frozen in `board.h` (`BOARD_HAS_METER_IO`, verified 2026-12-04):
    - Meters 1–8 on GPIO 9, 40, 39, 38, 15, 16, 37, 21 (closed switch = LOW).
    - LEDs 1–8 on GPIO 1, 47, 14, 41, 36, 35, 17, 0.
    - GPIO41 is an output (LED4) because it can't be an input on this module.
    - LED8 on GPIO0 is **active-low** (anode to 3V3), so GPIO0 stays HIGH at reset. Apps must drive each LED with `BOARD_METER_LED_ON[i]`, not a hard-coded HIGH.
    - Don't change these pins without a new PCB revision.
  - **Memory is 2 MB QUAD PSRAM** (in the chip package), not the 8 MB octal of an N16R8. This was verified with esptool on 2026-11-28. Hence `memory_type = qio_qspi` and `sdkconfig.defaults.s3_n16r2`. Quad PSRAM leaves GPIO35/36/37 free, so the camera can be used together with PSRAM.
  - Factory firmware was LilyGO's "ATDebug" sketch (Arduino 2.0.x): a USB↔modem AT bridge, silent until you type. Partition table: Arduino default 16 MB (app0/app1 3 MB each, ffat, coredump); app1 boots.
  - Modem: SIMCOM SIM7080, firmware `1951B17SIM7080`. It has a **Hologram** SIM:
    - APN `hologram`, no username or password, dynamic IP. The APN is stored in the modem (`AT+CGDCONT=1,"IP","hologram"`).
    - Registers roaming on **Verizon, LTE-M (CAT-M1) band 13**, with LTE-M and NB-IoT both allowed (`CNMP=2`, `CMNB=3`).
    - The data connection is not persistent. Firmware must open it after every start (`AT+CNCFG=0,1,"hologram"`, `AT+CNACT=0,1`).
  - Two USB-C plugs:
    - **"ESP-USB"** is the S3 (COM19).
    - **"MODEM-USB"** is the SIM7080's own USB (VID 1E0E PID 9205). It needs SIMCom's "SIM7070/SIM7080/SIM7090 Series Windows USB Driver V1.00" (Microsoft-signed; linked from LilyGO's LilyGo-Modem-Series upgrade guide). Without it, Device Manager shows Code 28. Installed on 2026-11-28.
    - Ports on MODEM-USB:
      - COM21: AT port, talks to the modem directly, bypassing the ESP32
      - COM22: NMEA
      - COM23: diagnostics, used for modem firmware upgrades
      - plus a Windows modem and a WWAN network adapter
    - `pnputil` exists only in 64-bit System32. From a 32-bit "(x86)" PowerShell, call it as `$env:windir\Sysnative\pnputil.exe`.
- **LILYGO T-SIM7080G-S3 (Module 21, Sacramento PRODUCTION):** verified with esptool on 2026-12-14 (from the Oliver project).
  - ESP32-S3 (QFN56) rev v0.2, USB-Serial/JTAG, MAC 10:BD:A3:6F:B5:10.
  - 16 MB quad flash, 3.3 V (eFuse: quad; manufacturer 0x46, device 0x4018) + 2 MB quad PSRAM in the package (esptool: "Embedded PSRAM 2MB (AP_3v3)"). Same as Module 20.
  - Modem SIM7080G, firmware `1951B17SIM7080`. Hologram SIM, APN `hologram`.
  - COM28 on the development PC for now (flash + console over USB-Serial/JTAG); it leaves when the unit goes to Sacramento. Not in `boards.ini`, so the guard stays the only upload path setting.
  - **Updates:** over LTE, started by the user from Oliver's hosted site, since Oliver v3.9. v3.9 was flashed by USB on 2026-12-15 (user-authorized, esptool, app only at 0x10000). The first LTE update, 3.9 → 3.10, also ran on 2026-12-15: download over LTE-M, size + SHA-256 check, write to the other OTA slot, trial boot, self-confirmed once it reached the MQTT broker (bootloader rollback otherwise). USB (esptool, guard bypass, the user's explicit go-ahead for each upload) is only for recovery or pre-v3.9 firmware. (Oliver repo: LTE phases 5 and 6, commits 041172b and 492f191, tag v3.10.)
  - **PMU:** probably the variant **without** PMU, like Module 20. This is an inference, not checked on the board: the factory firmware contains no AXP2101/PMU code, and our firmware runs without PMU init.
  - Factory firmware: LILYGO's TinyGSM AT-command bridge. Full backup in `C:/pio-build/backups/module21-factory/` (with a README).
  - **Power switch (on-board slide switch):** off cuts the board completely, **even with the battery installed**: all LEDs dark, no LTE. It is easy to knock off when unplugging the USB cable. Switching it back on gives a POWERON reset. (User observation, 2026-12-18; confirmed by MQTT last-will "offline" ~4.5 min later and the Oliver sheet diagnostics.)
  - **Battery operation:** runs from the on-board battery without USB for at least 1 h 43 min (still running when recorded), including 6 modem restarts and LTE-M attach/TLS traffic, with no reset. Battery type and capacity not recorded. (Measured, 2026-12-18.)
  - **Not verified:** whether the USB→battery handover is seamless (no reset when the cable is pulled with the switch on; the switch spoiled that test); the battery ADC pin; PMU presence.
  - **USB-Serial/JTAG reset:** a pyserial capture on COM28 that opened the port with the default DTR/RTS and then closed it abruptly reset the board (observed, 2026-12-18). That the DTR/RTS pattern is the trigger is an inference (esptool uses the same pattern to reset the S3). Open with `dtr`/`rts` set to False **before** `open()`; see the native USB port gotcha above.
  - **LTE-M signal at the bench:** CSQ 25–31 (of 31) via Hologram (Oliver sheet diagnostics, 2026-12-15 to 12-18).
  - **Shielding test** (2026-12-18): in a tight-lid tin wrapped in foil, with the USB cable through the lid, LTE-M stayed connected (command answered in 1.1 s). Sealed with no cable (battery power), the link dropped. After reopening, it was back online in about 3 min.
  - **Antenna caution** (general knowledge, not checked against the SIMCom datasheet): don't run the modem without its antenna. The SIM7080G transmits up to about 23 dBm and raises its power while retrying without a match. For outage tests, shield the board with the antenna attached.
- **SparkFun ESP32 Thing Plus (Module 22):** no power LED is visible on USB power; only the blue GPIO13 LED. I2C SDA 23 / SCL 22 come from the Arduino variant `esp32thing_plus` (not verified on hardware). SparkFun's learn.sparkfun.com pages refuse automated fetches; GitHub `sparkfun/ESP32_Thing_Plus` and the product page work. Factory content on this unit was a simple blink sketch ("hello world!", "blink on/off"); full backup at `C:/pio-build/board-backups/thingplus_COM24_e8db843d357c_full16MB.bin`.
- **Heltec WiFi Kit 32 V2 (Module 23):**
  - **26 MHz crystal.** Arduino 2.x auto-detects it. ESP-IDF needs `CONFIG_XTAL_FREQ_26=y` (in `sdkconfig.defaults.esp32_8mb_xtal26`); with the default 40 MHz the console baud rate is wrong. Verified: ESP-IDF Hello World prints cleanly at 115200.
  - OLED: SSD1306 128x64 at I2C 0x3C, SDA 4 / SCL 15, reset GPIO16 (pulse LOW before init). Verified with the ThingPulse SSD1306 library; text is the right way up with `flipScreenVertically()`.
  - Vext = GPIO21, LOW = on (Arduino variant and Heltec library, not verified). GPIO21 is also the default Arduino I2C SDA on this variant, so don't use `Wire.begin()` without pins.
  - LEDs: white user LED GPIO25; orange charge LED, always on without a battery.
  - GPIO37 reads ~1.7 V without a battery; the battery divider is not verified, so `board.h` has no battery pin.
  - Heltec's online docs describe only the ESP32-S3 version (V3); for V2 rely on the Arduino variant `heltec_wifi_kit_32` and tests.
  - Factory content: Heltec OLED factory test ("Serial initial done", "OLED initial done!"). Full backup: `C:/pio-build/board-backups/heltec_wifikit32v2_COM4_083af2712dc8_full8MB.bin`.
- **Adafruit Feather + 3.5" TFT FeatherWing (Module 25):**
  - LCD HX8357D on the shared SPI bus (SCK 5, MOSI 18, MISO 19), CS 15, DC 33, reset tied to the Feather's RESET, backlight always on. Verified with `Adafruit_HX8357`: `setRotation(1)` = 480x320 landscape, micro-USB on the left, colours correct.
  - Touch: STMPE610 resistive (chip ID 0x0811), SPI CS 32. This is the V1 FeatherWing; the V2 wing uses a TSC2007 on I2C 0x48 instead (none found here). `Adafruit_STMPE610` and `Adafruit_TSC2007` both define `TS_Point` and can't be compiled together.
  - Touch calibration is per unit and the panel is skewed (raw X at the top edge ~300 higher on the right). `board.h` has a linear range (+/-15 px) and the four measured corner points for a bilinear map. A linear map put a top-right touch ~25 px too high.
  - microSD: CS 14, verified with a 15 GB SDHC card. VBAT: GPIO35 (A13) through a 1:2 divider, read 4.26 V on a charged LiPo.
  - Buttons: RESET on the Feather and on the FeatherWing; the wing's "Enable" switch turns the Feather's regulator off. No user button.
  - Factory content: the user's own app (WiFi static IP, OTA, Telnet). Full backup: `C:/pio-build/board-backups/feather_huzzah32_COM27_e0e2e69b8700_full4MB.bin`.
- **WT32-SC01 V3.2 (Module 26):**
  - LCD: ST7796, SPI (HSPI), 3-wire/write-only: MOSI 13, SCLK 14, CS 15, DC 21, RST 22, backlight GPIO23 (PWM, HIGH = on). Rotation 0 = 320x480 portrait with USB at the bottom; colours correct with LovyanGFX `Panel_ST7796` defaults. Verified.
  - Touch: FT6336U (chip ID reg 0xA3 = 0x64, panel ID reg 0xA8 = 0x11) at I2C 0x38, SDA 18 / SCL 19, INT 39; raw range 0-319 x 0-479 matches the LCD at rotation 0. LovyanGFX: `Touch_FT5x06`. Verified.
  - PSRAM: ESP-IDF reports "Found 8MB PSRAM device ... 4MB is mapped"; Arduino reports 4 MB. `BOARD_PSRAM_MB` is 4 (usable). The upper 4 MB needs the himem API.
  - ESP32 rev v1.0: PSRAM needs the cache workaround (`-mfix-esp32-psram-cache-issue`, `CONFIG_SPIRAM_CACHE_WORKAROUND`).
  - No user LED or button; red power LED only. GPIO16/17 are used by the PSRAM.
  - Pins came from the LovyanGFX autodetect table (`board_WT32_SC01`) and were confirmed with a probe.
  - Factory content: the user's own app (WiFi static IP, OTA, Telnet). Full backup: `C:/pio-build/board-backups/wt32sc01v32_COM25_3083984a2424_full4MB.bin`.
- **Elecrow CrowPanel 7.0" (Module 27):**
  - LCD: 16-bit RGB565 parallel (EK9716), 800x480 landscape, USB on the left. Pins and timing in `board.h` come from Elecrow's sample code and wiki; verified with LovyanGFX `Bus_RGB`/`Panel_RGB` (text, colours, orientation). Backlight GPIO2, HIGH = on.
  - Touch: GT911 at 0x5D (product ID "911", firmware 0x1060, configured 800x480), SDA 19 / SCL 20, INT/RST not wired. Raw coordinates match the LCD with no rotation. Verified.
  - Hardware versions: V3.0 adds a PCA9557 I/O expander (I2C 0x18) that sequences the touch reset/INT. This unit has none, so no reset sequence is needed. Code for V3.0 must run Elecrow's PCA9557 sequence before touch init.
  - BOOT is GPIO0 = LCD pixel clock: usable for flashing, not as a run-time button. `BOARD_PIN_BUTTON` is -1.
  - The base PlatformIO board (`esp32-s3-devkitc-1`) defaults to an 8 MB Arduino partition table. The hw type sets `board_build.arduino.partitions = default.csv` (4 MB). Don't use `board_build.partitions`: ESP-IDF builds then look for that CSV in the project and fail.
  - SD card, I2S speaker and header pins come from Elecrow's wiki and are not verified.
  - ESP-IDF Hello World verified: "Found 8MB PSRAM device" (octal, AP, 64 Mbit).
  - Factory content: Elecrow LVGL demo (logs harmless GPIO errors). Full backup: `C:/pio-build/board-backups/elecrow7_COM26_ecda3b986bdc_full4MB.bin`.
- **CP2102 serial number "0001"** (Modules 12 and 23): Windows assigns the COM port by USB serial number, so every board whose CP2102 reports "0001" gets COM4. Connect only one of them at a time.
- Don't probe COM3: it's an LG device, not an ESP board.

## Repo

GitHub: `TomHildebrand/esp32-boards`, branch `main`. Consumed as a submodule, e.g. by `TomHildebrand/ESP-IDF-Hello-World` (the project blueprint).

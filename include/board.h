#pragma once
/*
 * Board-specific constants (esp32-boards). The hardware type is selected by a
 * -DBOARD_xxx define and the physical module by -DBOARD_MODULE_ID=nn, both set in
 * boards.ini. Pure preprocessor macros: usable from ESP-IDF and Arduino, C and C++.
 *
 * Every board block defines:
 *   BOARD_NAME            human-readable description
 *   BOARD_FLASH_MB        flash size in MB
 *   BOARD_PSRAM_MB        PSRAM size in MB (0 = none)
 *   BOARD_HAS_NATIVE_USB  1 = chip has USB-OTG / USB-Serial-JTAG (ESP32-S3)
 *   BOARD_PIN_LED         user LED GPIO, -1 = none
 *   BOARD_LED_IS_RGB      1 = WS2812 RGB LED, 0 = plain LED
 *   BOARD_PIN_BUTTON      user/BOOT button GPIO (active low), -1 = none
 * plus optional feature flags (BOARD_HAS_MODEM, BOARD_HAS_SD_CARD, BOARD_HAS_CAMERA_PORT,
 * BOARD_HAS_METER_IO) and their pins. BOARD_HAS_METER_IO = the module sits on the
 * IoT Controller PCB: BOARD_METER_GPIOS / BOARD_METER_LED_GPIOS / BOARD_METER_LED_ON
 * (per-LED "on" level, 1 or 0) / BOARD_METER_CLOSED, BOARD_METER_COUNT entries each.
 * BOARD_HAS_DISPLAY = built-in display: BOARD_DISPLAY_DRIVER (string, e.g. "SSD1306"),
 * BOARD_DISPLAY_WIDTH / _HEIGHT (pixels, native orientation), BOARD_DISPLAY_BUS_I2C (1 = I2C)
 * with BOARD_DISPLAY_I2C_ADDR / _SDA / _SCL, or BOARD_DISPLAY_BUS_SPI (1 = SPI) with
 * BOARD_DISPLAY_SPI_HOST_NUM (1 = HSPI/SPI2, 2 = VSPI/SPI3) / _MOSI / _MISO / _SCLK / _CS / _DC;
 * or BOARD_DISPLAY_BUS_RGB (1 = 16-bit RGB565 parallel, ESP32-S3) with BOARD_DISPLAY_RGB_DATA
 * (16 GPIOs: B0-B4, G0-G5, R0-R4) / _HSYNC / _VSYNC / _DE / _PCLK, BOARD_DISPLAY_PCLK_HZ and the
 * timing BOARD_DISPLAY_H/V_FRONT_PORCH / _PULSE_WIDTH / _BACK_PORCH, BOARD_DISPLAY_PCLK_ACTIVE_NEG;
 * BOARD_DISPLAY_RST (-1 = none), BOARD_DISPLAY_BL (backlight, -1 = none) / BOARD_DISPLAY_BL_ON.
 * BOARD_HAS_TOUCH = touch panel: BOARD_TOUCH_DRIVER (string), BOARD_TOUCH_I2C_ADDR / _SDA / _SCL /
 * _INT / _RST (-1 = none), raw range BOARD_TOUCH_X_MAX / _Y_MAX in the display's native orientation.
 * Resistive SPI touch instead: BOARD_TOUCH_RESISTIVE 1, BOARD_TOUCH_BUS_SPI 1, BOARD_TOUCH_SPI_CS, and a
 * per-unit calibration BOARD_TOUCH_CAL_* (see the board block).
 * BOARD_PIN_VEXT / BOARD_VEXT_ON: switched peripheral power rail and the level that turns it on.
 * Apps state their requirements with #if checks, e.g.
 *   #if BOARD_PSRAM_MB < 2
 *   #error "This app needs at least 2 MB PSRAM"
 *   #endif
 */

#ifndef BOARD_MODULE_ID
    #define BOARD_MODULE_ID     0
#endif

/* 1 = external antenna via U.FL connector (e.g. WROOM-1U), 0 = on-board PCB antenna */
#ifndef BOARD_ANTENNA_EXTERNAL
    #define BOARD_ANTENNA_EXTERNAL  0
#endif

/* ---------------------------------------------------------------------------- */
#if defined(BOARD_DOIT_ESP32_DEVKIT_V1)
    #define BOARD_NAME          "DOIT ESP32 DEVKIT V1 (WROOM-32), on-board antenna"
    #define BOARD_PIN_LED       2       // blue on-board LED
    #define BOARD_LED_IS_RGB    0
    #define BOARD_PIN_BUTTON    0       // BOOT button (active low)
    #define BOARD_FLASH_MB      4
    #define BOARD_PSRAM_MB      0
    #define BOARD_HAS_NATIVE_USB 0

/* ---------------------------------------------------------------------------- */
#elif defined(BOARD_ESP32_DEVKIT_V1_38PIN)
    #define BOARD_NAME          "ESP32 DEVKIT V1 38-pin (WROOM-32U), external antenna"
    // GPIO6-11 are wired to the SPI flash (exposed on the 38-pin header) - don't use them.
    #define BOARD_PIN_LED       (-1)    // no user LED - only the red power LED (verified)
    #define BOARD_LED_IS_RGB    0
    #define BOARD_PIN_BUTTON    0       // BOOT button (active low)
    #define BOARD_FLASH_MB      4
    #define BOARD_PSRAM_MB      0
    #define BOARD_HAS_NATIVE_USB 0

/* ---------------------------------------------------------------------------- */
#elif defined(BOARD_SPARKFUN_ESP32_THING_PLUS)
    // SparkFun ESP32 Thing Plus WRL-15663 (micro-USB, Feather form factor), ESP32-WROOM-32D,
    // on-board antenna, CP2102 USB-UART, Qwiic connector, LiPo charger (JST 2-pin).
    // Verified on Module 22 (2026-12-06): ESP32-D0WD rev v1.0, 16 MB flash (DIO), no PSRAM,
    // blue LED on GPIO13 (HIGH = on), BOOT button on GPIO0. No other LED lit on USB power.
    // GPIO6-11 are wired to the SPI flash; GPIO34/36/39 are input-only.
    #define BOARD_NAME          "SparkFun ESP32 Thing Plus (WROOM-32D), on-board antenna"
    #define BOARD_PIN_LED       13      // blue LED labelled "13" (verified)
    #define BOARD_LED_IS_RGB    0
    #define BOARD_PIN_BUTTON    0       // BOOT button (active low, verified)
    #define BOARD_FLASH_MB      16
    #define BOARD_PSRAM_MB      0
    #define BOARD_HAS_NATIVE_USB 0

    // Qwiic / I2C (from the Arduino variant esp32thing_plus, not verified on hardware)
    #define BOARD_I2C_SDA       23
    #define BOARD_I2C_SCL       22

/* ---------------------------------------------------------------------------- */
#elif defined(BOARD_HELTEC_WIFI_KIT_32_V2)
    // Heltec WiFi Kit 32 V2 (silkscreen "HTIT-WB32"), ESP32-D0WDQ6, micro-USB, CP2102,
    // 0.96" OLED, on-board antenna, LiPo charger (SH1.25 2-pin).
    // Verified on Module 23 (2026-12-06): ESP32-D0WDQ6 rev v1.0, 8 MB flash (DIO), no PSRAM,
    // 26 MHz CRYSTAL (ESP-IDF needs CONFIG_XTAL_FREQ_26), white LED GPIO25 (HIGH = on),
    // PRG button GPIO0, OLED answers at 0x3C on SDA 4 / SCL 15 after a reset pulse on GPIO16.
    // The orange LED is the charge LED (always on without a battery), not GPIO-controlled.
    // GPIO6-11 are wired to the SPI flash; GPIO34-39 are input-only.
    #define BOARD_NAME          "Heltec WiFi Kit 32 V2 (HTIT-WB32), OLED, on-board antenna"
    #define BOARD_PIN_LED       25      // white LED (verified)
    #define BOARD_LED_IS_RGB    0
    #define BOARD_PIN_BUTTON    0       // PRG button (active low, verified)
    #define BOARD_FLASH_MB      8
    #define BOARD_PSRAM_MB      0
    #define BOARD_HAS_NATIVE_USB 0

    // 0.96" OLED, 128x64, I2C (verified: text drawn, correct way up with flipScreenVertically()
    // in the ThingPulse SSD1306 library). Pulse RST LOW for ~50 ms before init.
    #define BOARD_HAS_DISPLAY       1
    #define BOARD_DISPLAY_DRIVER    "SSD1306"
    #define BOARD_DISPLAY_WIDTH     128
    #define BOARD_DISPLAY_HEIGHT    64
    #define BOARD_DISPLAY_BUS_I2C   1
    #define BOARD_DISPLAY_I2C_ADDR  0x3C
    #define BOARD_DISPLAY_SDA       4
    #define BOARD_DISPLAY_SCL       15
    #define BOARD_DISPLAY_RST       16

    // Vext (switched 3V3 for external parts), from the Arduino variant and Heltec's library
    // (LOW = on). The probe drove it LOW; not verified whether the OLED needs it.
    #define BOARD_PIN_VEXT      21
    #define BOARD_VEXT_ON       0

/* ---------------------------------------------------------------------------- */
#elif defined(BOARD_WT32_SC01_V32)
    // Wireless-tag WT32-SC01 V3.2: ESP32-WROVER-B, 3.5" 320x480 LCD (ST7796, SPI),
    // FT6336U capacitive touch, USB-C with CP210x. Verified on Module 26 (2026-12-06):
    // ESP32-D0WD rev v1.0, 4 MB flash, PSRAM found, LCD + touch + backlight working
    // (rotation 0 = portrait with USB at the bottom; colours correct; touch matches).
    // Red power LED only, no user LED. GPIO6-11: flash; GPIO16/17: PSRAM (WROVER).
    #define BOARD_NAME          "Wireless-tag WT32-SC01 V3.2 (WROVER-B), 3.5\" LCD + touch"
    #define BOARD_PIN_LED       (-1)    // no user LED (red power LED only, verified)
    #define BOARD_LED_IS_RGB    0
    #define BOARD_PIN_BUTTON    (-1)    // no user button
    #define BOARD_FLASH_MB      4
    #define BOARD_PSRAM_MB      4       // usable: 8 MB chip (ESP-IDF "Found 8MB PSRAM device"), but the
                                        // ESP32 maps only 4 MB; the upper 4 MB only via the himem API
    #define BOARD_HAS_NATIVE_USB 0

    // 3.5" LCD, 320x480 portrait (USB at the bottom), ST7796 on SPI (write-only, 3-wire)
    #define BOARD_HAS_DISPLAY           1
    #define BOARD_DISPLAY_DRIVER        "ST7796"
    #define BOARD_DISPLAY_WIDTH         320
    #define BOARD_DISPLAY_HEIGHT        480
    #define BOARD_DISPLAY_BUS_SPI       1
    #define BOARD_DISPLAY_SPI_HOST_NUM  1       // HSPI (SPI2)
    #define BOARD_DISPLAY_SPI_MOSI      13
    #define BOARD_DISPLAY_SPI_MISO      (-1)    // not readable
    #define BOARD_DISPLAY_SPI_SCLK      14
    #define BOARD_DISPLAY_SPI_CS        15
    #define BOARD_DISPLAY_SPI_DC        21
    #define BOARD_DISPLAY_RST           22
    #define BOARD_DISPLAY_BL            23      // backlight, PWM-dimmable
    #define BOARD_DISPLAY_BL_ON         1

    // Capacitive touch: FT6336U (chip ID 0xA3 = 0x64, panel ID 0xA8 = 0x11), I2C
    #define BOARD_HAS_TOUCH         1
    #define BOARD_TOUCH_DRIVER      "FT6336U"   // FT5x06 family (LovyanGFX: Touch_FT5x06)
    #define BOARD_TOUCH_I2C_ADDR    0x38
    #define BOARD_TOUCH_SDA         18
    #define BOARD_TOUCH_SCL         19
    #define BOARD_TOUCH_INT         39          // input-only pin
    #define BOARD_TOUCH_RST         (-1)
    #define BOARD_TOUCH_X_MAX       319
    #define BOARD_TOUCH_Y_MAX       479

/* ---------------------------------------------------------------------------- */
#elif defined(BOARD_ADAFRUIT_FEATHER_ESP32_TFT35)
    // Adafruit HUZZAH32 ESP32 Feather (WROOM-32E, micro-USB, CP210x) + Adafruit 3.5" 480x320 TFT
    // FeatherWing V1 (HX8357D LCD, STMPE610 resistive touch, microSD), stacked.
    // Verified on Module 25 (2026-12-06): ESP32-D0WD-V3 rev v3.0, 4 MB flash, no PSRAM; red LED
    // GPIO13; LCD text/colours/orientation; STMPE610 (ID 0x0811); SD card read (SDHC 15 GB);
    // VBAT 4.26 V on a charged LiPo. Buttons: RESET on both boards (no user button); the
    // FeatherWing's "Enable" switch turns the Feather's 3V3 regulator on/off.
    #define BOARD_NAME          "Adafruit HUZZAH32 Feather + 3.5\" 480x320 TFT FeatherWing"
    #define BOARD_PIN_LED       13      // red LED (verified)
    #define BOARD_LED_IS_RGB    0
    #define BOARD_PIN_BUTTON    (-1)    // RESET only
    #define BOARD_FLASH_MB      4
    #define BOARD_PSRAM_MB      0
    #define BOARD_HAS_NATIVE_USB 0

    #define BOARD_BAT_ADC_PIN       35      // A13, VBAT through a 1:2 divider (x2 = battery voltage)
    #define BOARD_BAT_ADC_DIVIDER   2

    // Shared SPI bus (Feather default VSPI pins): LCD, touch and SD card
    #define BOARD_SPI_SCK       5
    #define BOARD_SPI_MOSI      18
    #define BOARD_SPI_MISO      19
    #define BOARD_I2C_SDA       23      // Feather I2C (nothing on it with the FeatherWing alone)
    #define BOARD_I2C_SCL       22

    // 3.5" LCD HX8357D, native 320x480 portrait. Verified landscape: rotation 1 (Adafruit_HX8357
    // setRotation(1)) = 480x320 with the Feather's micro-USB on the LEFT.
    #define BOARD_HAS_DISPLAY           1
    #define BOARD_DISPLAY_DRIVER        "HX8357D"
    #define BOARD_DISPLAY_WIDTH         320
    #define BOARD_DISPLAY_HEIGHT        480
    #define BOARD_DISPLAY_BUS_SPI       1
    #define BOARD_DISPLAY_SPI_HOST_NUM  2       // VSPI (SPI3), shared with touch and SD
    #define BOARD_DISPLAY_SPI_MOSI      BOARD_SPI_MOSI
    #define BOARD_DISPLAY_SPI_MISO      BOARD_SPI_MISO
    #define BOARD_DISPLAY_SPI_SCLK      BOARD_SPI_SCK
    #define BOARD_DISPLAY_SPI_CS        15
    #define BOARD_DISPLAY_SPI_DC        33
    #define BOARD_DISPLAY_RST           (-1)    // tied to the Feather's RESET
    #define BOARD_DISPLAY_BL            (-1)    // always on ("Lite" pin not connected to a GPIO)
    #define BOARD_DISPLAY_BL_ON         1

    // Resistive touch STMPE610 on the shared SPI bus. Use a stylus or fingernail.
    #define BOARD_HAS_TOUCH         1
    #define BOARD_TOUCH_DRIVER      "STMPE610"
    #define BOARD_TOUCH_RESISTIVE   1
    #define BOARD_TOUCH_BUS_SPI     1
    #define BOARD_TOUCH_SPI_CS      32
    #define BOARD_TOUCH_INT         (-1)
    #define BOARD_TOUCH_RST         (-1)
    // Calibration of THIS unit (Module 25), landscape rotation 1, raw 12-bit values.
    // Raw Y runs left -> right, raw X runs bottom -> top (so swap and invert):
    //   screen_x = map(raw_y, BOARD_TOUCH_CAL_RAWY_LEFT, BOARD_TOUCH_CAL_RAWY_RIGHT, 0, 479)
    //   screen_y = map(raw_x, BOARD_TOUCH_CAL_RAWX_TOP,  BOARD_TOUCH_CAL_RAWX_BOTTOM, 0, 319)
    // That linear map is accurate to about +/-15 px. The panel is skewed: raw X at the top edge
    // reads ~300 higher on the right than on the left. For better accuracy interpolate
    // bilinearly between the four corner points measured at screen (20,20) (459,20) (20,299) (459,299):
    //   top-left raw (x 2865, y 279), top-right (3169, 3733), bottom-left (330, 260), bottom-right (319, 3722)
    #define BOARD_TOUCH_CAL_ROTATION    1
    #define BOARD_TOUCH_CAL_RAWY_LEFT   120
    #define BOARD_TOUCH_CAL_RAWY_RIGHT  3884
    #define BOARD_TOUCH_CAL_RAWX_TOP    3200
    #define BOARD_TOUCH_CAL_RAWX_BOTTOM 130

    #define BOARD_HAS_SD_CARD   1       // microSD on the FeatherWing (verified)
    #define BOARD_SD_SCK        BOARD_SPI_SCK
    #define BOARD_SD_MISO       BOARD_SPI_MISO
    #define BOARD_SD_MOSI       BOARD_SPI_MOSI
    #define BOARD_SD_CS         14

/* ---------------------------------------------------------------------------- */
#elif defined(BOARD_S3_DEVKITC1_N16R8)
    // 44-pin ESP32-S3-DevKitC-1 clones (CH343 USB-UART), WROOM-1 / WROOM-1U module
    #if BOARD_ANTENNA_EXTERNAL
        #define BOARD_NAME      "ESP32-S3-DevKitC-1U N16R8 44-pin clone, external antenna"
    #else
        #define BOARD_NAME      "ESP32-S3-DevKitC-1 N16R8 44-pin clone, on-board antenna"
    #endif
    #define BOARD_PIN_LED       48      // WS2812 RGB LED (verified on Modules 14-18)
    #define BOARD_LED_IS_RGB    1
    #define BOARD_PIN_BUTTON    0       // BOOT button (active low)
    #define BOARD_FLASH_MB      16
    #define BOARD_PSRAM_MB      8
    #define BOARD_HAS_NATIVE_USB 1

/* ---------------------------------------------------------------------------- */
#elif defined(BOARD_S3_DEVKITC1_N32R16V)
    // Genuine Espressif 44-pin board, ESP32-S3-WROOM-2 module, on-board antenna
    #define BOARD_NAME          "Espressif ESP32-S3-DevKitC-1 N32R16V 44-pin, on-board antenna"
    // Octal-flash/PSRAM module: GPIO35-37 are used by the flash/PSRAM bus.
    #define BOARD_PIN_LED       38      // WS2812 RGB LED (verified on Module 19; DevKitC-1 v1.0 used GPIO48)
    #define BOARD_LED_IS_RGB    1
    #define BOARD_PIN_BUTTON    0       // BOOT button (active low)
    #define BOARD_FLASH_MB      32
    #define BOARD_PSRAM_MB      16
    #define BOARD_HAS_NATIVE_USB 1

/* ---------------------------------------------------------------------------- */
#elif defined(BOARD_ELECROW_CROWPANEL_7)
    // Elecrow CrowPanel ESP32 HMI 7.0" (DIS08070H), silkscreen "ESP32 Display-7 Inch", no version
    // number. ESP32-S3-WROOM-1-N4R8, CH340 USB-C (UART0), 800x480 RGB TN LCD, GT911 touch.
    // Verified on Module 27 (2026-12-06): ESP32-S3 rev v0.2, 4 MB quad flash, 8 MB octal PSRAM,
    // LCD text/colours/orientation correct (landscape, USB on the left), touch matches the LCD.
    // No PCA9557 on I2C, so this is a pre-V3.0 board (V3.0 adds a PCA9557 for touch timing).
    // Red PWR LED only. BOOT is GPIO0 = the LCD pixel clock: not readable as a user button.
    // The RGB bus uses GPIO0/1/3-9/14-16/21/39-41/45-48, so few pins are left (see headers below).
    #define BOARD_NAME          "Elecrow CrowPanel ESP32 7.0\" 800x480 RGB LCD + GT911 touch"
    #define BOARD_PIN_LED       (-1)    // red PWR LED only (verified)
    #define BOARD_LED_IS_RGB    0
    #define BOARD_PIN_BUTTON    (-1)    // BOOT = GPIO0 = LCD PCLK, not usable at run time
    #define BOARD_FLASH_MB      4
    #define BOARD_PSRAM_MB      8
    #define BOARD_HAS_NATIVE_USB 1      // chip has it, but the USB-C plug goes to the CH340

    // 7.0" TN LCD (EK9716BD3 + EK73002ACGB), 800x480 landscape, 16-bit RGB565 parallel.
    // Pins and timing from Elecrow's sample code (also on their wiki); verified with LovyanGFX Bus_RGB.
    #define BOARD_HAS_DISPLAY           1
    #define BOARD_DISPLAY_DRIVER        "EK9716"
    #define BOARD_DISPLAY_WIDTH         800
    #define BOARD_DISPLAY_HEIGHT        480
    #define BOARD_DISPLAY_BUS_RGB       1
    //                                   B0  B1  B2  B3  B4  G0  G1  G2  G3  G4  G5  R0  R1  R2  R3  R4
    #define BOARD_DISPLAY_RGB_DATA      { 15,  7,  6,  5,  4,  9, 46,  3,  8, 16,  1, 14, 21, 47, 48, 45 }
    #define BOARD_DISPLAY_HSYNC         39
    #define BOARD_DISPLAY_VSYNC         40
    #define BOARD_DISPLAY_DE            41
    #define BOARD_DISPLAY_PCLK          0
    #define BOARD_DISPLAY_PCLK_HZ       15000000
    #define BOARD_DISPLAY_H_FRONT_PORCH 40
    #define BOARD_DISPLAY_H_PULSE_WIDTH 48
    #define BOARD_DISPLAY_H_BACK_PORCH  40
    #define BOARD_DISPLAY_V_FRONT_PORCH 1
    #define BOARD_DISPLAY_V_PULSE_WIDTH 31
    #define BOARD_DISPLAY_V_BACK_PORCH  13
    #define BOARD_DISPLAY_PCLK_ACTIVE_NEG 1     // HSYNC/VSYNC polarity 0, DE idle low, PCLK idle low
    #define BOARD_DISPLAY_RST           (-1)
    #define BOARD_DISPLAY_BL            2       // backlight (HIGH = on, PWM-dimmable)
    #define BOARD_DISPLAY_BL_ON         1

    // Capacitive touch GT911 (product ID "911", firmware 0x1060, configured 800x480), verified.
    // INT/RST are not wired to the ESP32 on this version, so it answers at 0x5D.
    #define BOARD_HAS_TOUCH         1
    #define BOARD_TOUCH_DRIVER      "GT911"
    #define BOARD_TOUCH_I2C_ADDR    0x5D
    #define BOARD_TOUCH_SDA         19      // also the HY2.0 "I2C" header
    #define BOARD_TOUCH_SCL         20
    #define BOARD_TOUCH_INT         (-1)
    #define BOARD_TOUCH_RST         (-1)
    #define BOARD_TOUCH_X_MAX       799
    #define BOARD_TOUCH_Y_MAX       479

    #define BOARD_I2C_SDA       19      // shared with the touch controller
    #define BOARD_I2C_SCL       20

    // From Elecrow's wiki, NOT verified on hardware:
    #define BOARD_HAS_SD_CARD   1       // TF card, SPI mode
    #define BOARD_SD_SCK        12
    #define BOARD_SD_MISO       13
    #define BOARD_SD_MOSI       11
    #define BOARD_SD_CS         10
    #define BOARD_I2S_BCLK      42      // speaker amplifier (SPK, PH2.0)
    #define BOARD_I2S_LRCLK     18
    #define BOARD_I2S_DOUT      17
    #define BOARD_PIN_GPIO_HEADER 38    // HY2.0 "GPIO_D" header
    // HY2.0 "UART" header: RX 44 / TX 43 (= UART0, shared with the CH340 console)

/* ---------------------------------------------------------------------------- */
#elif defined(BOARD_LILYGO_T_SIM7080G_S3)
    // "Standard" variant WITHOUT the AXP2101 PMU. Pins from LILYGO's
    // "T-SIM7080G-S3 Standard PINOUT" diagram. (LilyGO's GitHub examples are
    // for the PMU variant and use DIFFERENT modem pins - don't copy them.)
    #define BOARD_NAME          "LILYGO T-SIM7080G-S3 Standard (no PMU)"
    #define BOARD_PIN_LED       (-1)    // no user LED
    #define BOARD_LED_IS_RGB    0
    #define BOARD_PIN_BUTTON    0       // BOOT button (active low)
    #define BOARD_FLASH_MB      16
    #define BOARD_PSRAM_MB      2       // QUAD PSRAM in the chip package (ESP32-S3R2), verified with esptool
    #define BOARD_HAS_NATIVE_USB 1

    #define BOARD_HAS_MODEM     1
    #define BOARD_HAS_SD_CARD   1
    #define BOARD_HAS_CAMERA_PORT 1

    // SIM7080G modem (UART pins from the ESP32-S3's point of view). RX/TX verified on
    // Module 20: the modem answers AT only with RX=5/TX=4. They are also the header's
    // "RX"/"TX" pins. The modem is OFF after power-up: pulse PWRKEY HIGH for ~1 s.
    #define BOARD_MODEM_PWR_PIN 46      // PWRKEY (GPIO46 is a strapping pin)
    #define BOARD_MODEM_DTR_PIN 7
    #define BOARD_MODEM_RI_PIN  6       // RING
    #define BOARD_MODEM_RX_PIN  5       // ESP RX  <- modem TXD
    #define BOARD_MODEM_TX_PIN  4       // ESP TX  -> modem RXD

    // I2C on the 2x STEMMA QT / Qwiic connectors
    #define BOARD_I2C_SDA       3
    #define BOARD_I2C_SCL       2

    // Analog inputs (voltage dividers)
    #define BOARD_BAT_ADC_PIN   8       // 18650 battery voltage
    #define BOARD_SOLAR_ADC_PIN 18      // solar input (5-6 V) voltage

    // TF (microSD) card, SPI mode
    #define BOARD_SD_SCK        12
    #define BOARD_SD_MISO       13
    #define BOARD_SD_MOSI       11
    #define BOARD_SD_CS         10

    // Optional camera (DVP). Y2/Y6/PCLK use GPIO35/36/37. That is fine here: this
    // board's PSRAM is QUAD and leaves 35-37 free (octal PSRAM would need them).
    // Without a camera, SIOD (GPIO1) and SIOC (GPIO41) still carry ~6 kOhm to an
    // unpowered rail (pin survey, Module 20): fine as OUTPUTS, useless as inputs.
    #define BOARD_CAM_PWDN      (-1)
    #define BOARD_CAM_RESET     (-1)    // NC
    #define BOARD_CAM_XCLK      21
    #define BOARD_CAM_SIOD      1       // SCCB SDA
    #define BOARD_CAM_SIOC      41      // SCCB SCL
    #define BOARD_CAM_VSYNC     9
    #define BOARD_CAM_HREF      14
    #define BOARD_CAM_PCLK      37
    #define BOARD_CAM_Y9        40
    #define BOARD_CAM_Y8        39
    #define BOARD_CAM_Y7        38
    #define BOARD_CAM_Y6        36
    #define BOARD_CAM_Y5        16
    #define BOARD_CAM_Y4        47
    #define BOARD_CAM_Y3        15
    #define BOARD_CAM_Y2        35

    // IoT Controller PCB Rev 2 (carrier board for this module). FROZEN 2026-12-04:
    // verified on Module 20 with the I/O test, channels 1, 2, 3, 8 populated.
    // Uses the camera pins, so the camera connector must stay empty.
    //  - Meter inputs: 10 kOhm pull-up to 3V3 on the PCB, 220 Ohm to the screw terminal,
    //    reed/Hall switch to GND. Closed switch = LOW. Use INPUT_PULLUP as well.
    //  - LED outputs: 680 Ohm + LED. LED1-7 to GND (HIGH = on).
    //  - Two pins are used "the other way round":
    //    * GPIO41 is an OUTPUT (LED4), not an input: on this module GPIO41 and GPIO1 carry
    //      ~6 kOhm to an unpowered rail (camera SIOC/SIOD pull-ups), so they can't be inputs.
    //    * GPIO0 (LED8) is the BOOT strap and must be HIGH at reset, so LED8 is ACTIVE-LOW:
    //      GPIO0 -> 680 Ohm -> LED cathode, LED anode -> 3V3. LOW = on. LED8 also lights
    //      while the BOOT button is held. Never use GPIO0 as an input on this PCB.
    //  - Kept free: SD card (11/12/13, CS 10), I2C/Qwiic (2/3). Unusable: 45/48 (modem).
    #define BOARD_HAS_METER_IO      1
    #define BOARD_METER_COUNT       8
    //                               Meter1 Meter2 Meter3 Meter4 Meter5 Meter6 Meter7 Meter8
    #define BOARD_METER_GPIOS       {     9,    40,    39,    38,    15,    16,    37,    21 }
    //                               LED1   LED2   LED3   LED4   LED5   LED6   LED7   LED8
    #define BOARD_METER_LED_GPIOS   {     1,    47,    14,    41,    36,    35,    17,     0 }
    #define BOARD_METER_LED_ON      {     1,     1,     1,     1,     1,     1,     1,     0 }  // level that lights the LED
    #define BOARD_METER_CLOSED      0       // input level while the reed/Hall switch is closed

/* ---------------------------------------------------------------------------- */
#else
    #error "No board selected: add -DBOARD_xxx to build_flags in platformio.ini"
#endif

/* Optional features default to "not present" */
#ifndef BOARD_HAS_MODEM
    #define BOARD_HAS_MODEM         0
#endif
#ifndef BOARD_HAS_SD_CARD
    #define BOARD_HAS_SD_CARD       0
#endif
#ifndef BOARD_HAS_CAMERA_PORT
    #define BOARD_HAS_CAMERA_PORT   0
#endif
#ifndef BOARD_HAS_METER_IO
    #define BOARD_HAS_METER_IO      0
#endif
#ifndef BOARD_HAS_DISPLAY
    #define BOARD_HAS_DISPLAY       0
#endif
#ifndef BOARD_HAS_TOUCH
    #define BOARD_HAS_TOUCH         0
#endif

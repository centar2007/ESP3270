## ESP3270 v3.10 screenshots

**Illustrative screen renderings (Build 183).** These 640—480 PNG images were produced using the firmware's bitmap fonts, VGA color palette, menu layouts, status-line formatters and screen saver geometry. The session contents, hostnames, network addresses and diagnostics are examples. These are not photographs or frame captures from a physical TTGO VGA32 board.

| Connection manager | Settings |
| --- | --- |
| ![Two live sessions and connection profiles](screenshots/01-connection-manager.png) | ![Network, display, clock, audio and security](screenshots/02-settings.png) |

| Manual date & time | System information |
| --- | --- |
| ![Offline date and time configuration](screenshots/03-date-and-time.png) | ![Example memory, network and display diagnostics](screenshots/04-system-information.png) |

| 3270 over TLS | 3270 over TCP |
| --- | --- |
| ![Example mainframe application over TLS](screenshots/05-3270-tls.png) | ![Example mainframe application over TCP](screenshots/06-3270-tcp.png) |

| SSH terminal | Digital clock preview |
| --- | --- |
| ![Example ANSI-color shell session](screenshots/07-ssh-terminal.png) | ![Live screen saver preview panel](screenshots/08-screen-saver-preview.png) |

| Bouncing bubbles preview | Moving digital clock |
| --- | --- |
| ![Animated saver preview panel](screenshots/09-moving-saver-preview.png) | ![Smooth moving clock with date](screenshots/10-digital-clock.png) |

| Mystify | Fireworks |
| --- | --- |
| ![Animated geometric screen saver](screenshots/11-mystify.png) | ![Animated fireworks screen saver](screenshots/12-fireworks.png) |

ESP3270 by Centar â€” Version 3.10 / Build 183
Complete firmware and documentation package
============================================

A stand-alone Wi-Fi TN3270 TCP/TLS and SSH terminal for TTGO VGA32.
Recommended: v1.4 with working 4 MB PSRAM, 640x480 VGA at 60Hz,
PS/2 keyboard in port 0. Earlier v1.2 and v1.4 were tested; this
full-resolution release is not validated on v1.2 without usable PSRAM.

START HERE
----------
Documentation/Quick_Start.txt                 First-time setup
Documentation/ESP3270_v3_10_User_Guide.docx    Everyday operation
Documentation/ESP3270_v3_10_Technical_Manual.docx
                                             Complete technical reference
Documentation/ESP3270_v3_10_User_Guide.txt     Plain-text guide
Documentation/ESP3270_v3_10_Technical_Manual.txt
                                             Plain-text reference
Documentation/Release_Notes.txt              Changes and host tests
Screen_Saver_Guide.txt                       Ten styles and live preview
Compile_ESP3270.cmd                          Windows compile-only launcher
ESP3270_v3_10_Build183/                       Complete sketch (five files)

VERSION 3.10 HIGHLIGHTS
----------------------
- Live dBm reading on all terminal status lines when space permits.
- Full hostname/port priority; no Alt+F12 or SSH peer hint text.
- Shared full-width WiFi meter and date/time footer on five local pages.
- Manual and NTP clock modes with 16 time-zone presets and 12/24-hour
  display, including Newfoundland.
- Smooth moving time and date; 10 screen saver styles, moving geometry,
  configurable appearance, live preview and optional independent lock.
- Two slots for TCP/TLS/SSH subject to memory; profiles, auto-connect,
  optional auto-login, local administration, non-secret CFG1 backups.
- No firmware source changes in this documentation edition.

SECURITY AND UPGRADE
--------------------
TCP is unencrypted; TLS and SSH pin first-use identity (no independent
first-use CA validation). Verify any expected identity change before
forgetting a pin. Saved credentials are not firmware-encrypted.
Keep erase-all-flash disabled when upgrading. Export a USB CFG1 backup
before destructive maintenance; it excludes credentials, pins, slot
history, clock source/zone/format and saver appearance. Clock must be
set again after power loss in Manual mode. See the technical manual.

NORMAL ARDUINO IDE BUILD
------------------------
1. Extract the complete ZIP to a normal writable folder (e.g. Downloads).
2. Open ESP3270_v3_10_Build183/ESP3270_v3_10_Build183.ino in Arduino IDE.
   Keep all five sketch source files together. Do not just copy the .ino.
3. Use the working board and library setup documented below.
   ESP32 Dev Module; ESP32 core 2.0.17; Huge APP (3MB); PSRAM Enabled
   on equipped boards; CPU 240 MHz; 4MB flash QIO.
   FabGL 1.0.9 (stock 40000) and LibSSH-ESP32 5.10.0 baseline.
4. Verify/compile first, then upload normally if successful.

IF ARDUINO IDE CLOSES OR RESTARTS
--------------------------------
1. Close the Arduino IDE completely.
2. Double-click Compile_ESP3270.cmd in the extracted package directory.
   This uses the Arduino CLI already shipped with Arduino IDE when it
   can find it, including the IDE's existing CLI configuration file.
   It runs at single-job parallelism if the CLI version supports it.
   It DOES NOT upload, erase flash, install libraries or edit settings.
3. Wait for the window to show SUCCESS or an error/exit code.
4. Send ESP3270_compile.log if it fails. The log is always written to
   the package directory rather than an IDE output window.
5. If successful, the compiled binary files are in the Compiled folder.
   Compilation alone does not flash the board.

If the launcher cannot find the CLI, open Command Prompt and find the
arduino-cli.exe shipped with your Arduino IDE installation. The common
system-wide location is:
C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe
The user-local installation may be under AppData\Local\Programs.
The compile syntax is:
arduino-cli compile --fqbn esp32:esp32:esp32:PSRAM=enabled,PartitionScheme=huge_app,CPUFreq=240,FlashMode=qio,FlashSize=4M --verbose "PATH_TO_EXTRACTED_SKETCH_FOLDER"

The settings in the launcher match the preceding compiler log (ESP32
Dev Module, PSRAM, Huge APP, 240 MHz, and QIO). No network connection is
intentionally requested by the launcher. It uses existing installed
platforms/libraries. If CLI cannot see your libraries, send the log.

If even a known working Build 171 or a simple Blink sketch causes
Arduino IDE to restart, the failure is not isolated to Build 183.
Check Windows Reliability Monitor for the application crash entry and
send its faulting application/module information together with the log.

VALIDATION
----------
See Documentation/Release_Notes.txt for existing host test results.
No firmware was changed or newly compiled for this documentation
edition. Full ESP32 compilation and physical VGA checks remain required.


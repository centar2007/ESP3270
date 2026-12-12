[ESP3270_v1.12_README.txt](https://github.com/user-attachments/files/36248649/ESP3270_v1.12_README.txt)
ESP3270 by Centar  -  Version 1.12

BIN directory for users that want precompiled bin files ESP3270.ino for everyone else.
Doesn't use a SD card.

A TN3270 terminal emulator (IBM 3278 models 2, 3 and 4) for ESP32 VGA boards, built on the FabGL
library. It connects over WiFi to any TN3270 server (a Hercules console port, a TN3270 gateway, a
3270 BBS or forum ...), shows the 3270 screen on a VGA monitor and takes input from a PS/2 keyboard.

---------------------------------------------------------------------------------------------
HARDWARE
  - TTGO VGA32 board, versions 1.2 and 1.4 (both tested with this sketch), or a compatible FabGL VGA board
  - VGA monitor (4:3 works well), PS/2 keyboard in the keyboard port (port 0)
  - Optional: speaker or headphones on the board's 3.5 mm audio jack (used for the alarm bell)

BUILD
  - Arduino IDE, board "ESP32 Dev Module", Tools > PSRAM > Disabled for boards without PSRAM (PSRAM is not required)
  - arduino-esp32 core 2.0.x   (FabGL does NOT build on core 3.x)
  - FabGL library 1.0.9
  - Serial monitor at 115200 baud prints diagnostics (video size, WiFi scan, connection, terminal
    type and structured-field traffic)

STARTUP
  - First run (no WiFi saved): opens WiFi settings so you can scan and pick your network.
  - After that: connects to WiFi and straight to the LAST USED connection, or to the FIRST one in the
    list if none has been used yet.
  - If the last run crashed, the board opens the connection menu instead of auto-connecting.
  - If WiFi has not connected after 30 s, or the host cannot be reached or closes the session, you
    are returned to the connection menu with a message.
  - Alt+F12 (or Ctrl+Alt+W) opens the connection menu at any time, even during a session.

CONNECTION MENU  (Alt+F12)
  - Up/Down select, Enter connects. Up to 8 connections (name, host or IP address, port) are saved.
      A = add     E = edit     D or Del = delete (asks Y to confirm)     W = WiFi settings
      Esc or Alt+F12 = resume the session you came from
  - Rows below the list:
      [ Add connection ]      [ Delete connection ] (pick one from a list)
      [ WiFi settings ]
      [ Screen size ]         cycles 24 rows (IBM-3278-2), 32 rows (IBM-3278-3), 43 rows (IBM-3278-4);
                              takes effect with the next connection and is remembered;
                              the default is 32 rows (IBM-3278-3-E)
      [ Alarm ]               Bell (default) or Flash screen; Left/Right adjusts bell volume (0-100%, default 100%).
      [ Key click ]           On (default) or Off; Left/Right adjusts click volume (0-100%, default 100%).
      [ Click frequency ]     100-2000 Hz, adjustable in 50 Hz steps; default 450 Hz.
      [ Click duration ]      2-20 ms, adjustable in 1 ms steps; default 6 ms.
      [ Resume session ] / [ Disconnect session ]   only while a session is open
  - A built-in connection, Forum3270 (www.moshix.tech, port 2300), is added once; delete or edit it freely.
  - A host name or an IP address both work. A DNS name needs a DNS server from your router (DHCP).

WIFI SETTINGS  (menu > WiFi settings, or W)
  - Scan for WiFi networks (strongest first; open networks need no password), or enter a hidden
    SSID manually. F2 shows or hides the password while typing.
  - Forget saved WiFi network. WiFi name and password are stored in the board's flash in plain text.

KEYBOARD
  Enter / Right Ctrl / KP Enter   ENTER            Esc                CLEAR
  Left Ctrl                       RESET (unlock)   F1..F12            PF1..PF12
  Shift+F1..F12                   PF13..PF24       PgUp / PgDn        PF7 / PF8
  Shift+PgUp / Shift+PgDn         PF19 / PF20      Alt+1 / 2 / 3      PA1 / PA2 / PA3
  Tab / Shift+Tab                 next / previous input field
  Home                            first input field
  End                             Erase EOF (clear to end of field)
  Insert                          toggle insert mode (INS shown on the status line)
  Backspace / Delete              delete character left / at cursor
  Arrow keys                      move the cursor

SCREEN AND STATUS LINE
  - 80 columns by 24, 32 or 43 rows, plus a status line at the bottom showing: terminal type, lock
    indicator (X SYSTEM), error messages, an Alt+F12=Setup reminder, INS, connection state and the
    cursor row/column.
  - Video is standard 640x480 @ 60 Hz using an 8-colour VGA controller with a custom
    black/blue/green/cyan/red/magenta/yellow/white palette. Normal and bright variants
    share the same colour because the controller has only eight palette entries. The row height and font
    (16, 14, 9 or 8 pixel) are chosen automatically so that each screen size fills the picture.
  - 3270 colours and reverse video / underscore highlighting are shown; blinking is not.

ALARM
  When the host sets the alarm flag in a write command, the board either plays a short alternating 1200/800 Hz bell warble (30 ms per tone, 240 ms total)
  on the audio jack or flashes the screen briefly, depending on the Alarm menu setting.

TERMINAL TYPE AND PROTOCOL
  - Announces IBM-3278-3-E (32 rows, the default), IBM-3278-2 (24 rows) or IBM-3278-4-E (43 rows).
  - TN3270 over telnet: TERMINAL-TYPE, BINARY and END-OF-RECORD. TN3270E is not supported, and
    neither is TLS.
  - Write, Erase/Write, Erase/Write Alternate, Erase All Unprotected, Read Buffer, Read Modified and
    Read Modified All, plus Write Structured Field (Query reply with screen size, Erase/Reset and
    Outbound 3270DS). Extended attributes (SFE, SA, MF) are handled for colour and highlighting.
  - Not supported: APL / graphic-escape character sets (shown as plain characters), light pen,
    printing, partitions and graphics.
  - Some servers (e.g. a plain Hercules console) always run 24 rows, whatever the client announces.

TUNING (near the top of the sketch)
  VGA_CTRL      display driver (VGA8Controller uses less framebuffer memory than VGA16Controller)
  FabGL memory  keep the default FABGLIB_MINFREELARGESTBLOCK = 40000.
  No modifications to fabglconf.h or other FabGL library files are required.
  The sketch uses a 128-entry drawing queue and initializes VGA before WiFi.
  VGA_VIEW_H    frame buffer height requested from FabGL (480 = full screen)
  USABLE_LINES  picture lines used for text; lower it if the bottom or top of the picture is cut off
  TERM_FONT_H   0 = automatic; 14 or 9 limits the biggest font used
  KEY_BRACKET_L / KEY_BRACKET_R   EBCDIC codes sent for [ and ]  (0xAD/0xBD, or 0xBA/0xBB for CP037)

Credit: ESP3270 by Centar


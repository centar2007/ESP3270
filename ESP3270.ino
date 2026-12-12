/*
 * ESP3270 by Centar  -  Version 1.12 (Build46)  -  hercules_tn3270.ino
 *
 * A TN3270 terminal emulator (IBM 3278 models 2, 3 and 4) for ESP32 VGA boards, built on the FabGL
 * library. It connects over WiFi to any TN3270 server (a Hercules console port, a TN3270 gateway, a
 * 3270 BBS or forum ...), shows the 3270 screen on a VGA monitor and takes input from a PS/2 keyboard.
 *
 * ---------------------------------------------------------------------------------------------
 * HARDWARE
 *   - TTGO VGA32 board, versions 1.2 and 1.4 (both tested with this sketch), or a compatible FabGL VGA board
 *   - VGA monitor (4:3 works well), PS/2 keyboard in the keyboard port (port 0)
 *   - Optional: speaker or headphones on the board's 3.5 mm audio jack (used for the alarm bell)
 *
 * BUILD
 *   - Arduino IDE, board "ESP32 Dev Module", Tools > PSRAM > Disabled for boards without PSRAM (PSRAM is not required)
 *   - arduino-esp32 core 2.0.x   (FabGL does NOT build on core 3.x)
 *   - FabGL library 1.0.9
 *   - Serial monitor at 115200 baud prints diagnostics (video size, WiFi scan, connection, terminal
 *     type and structured-field traffic)
 *
 * STARTUP
 *   - First run (no WiFi saved): opens WiFi settings so you can scan and pick your network.
 *   - After that: connects to WiFi and straight to the LAST USED connection, or to the FIRST one in the
 *     list if none has been used yet.
 *   - If the last run crashed, the board opens the connection menu instead of auto-connecting.
 *   - If WiFi has not connected after 30 s, or the host cannot be reached or closes the session, you
 *     are returned to the connection menu with a message.
 *   - Alt+F12 (or Ctrl+Alt+W) opens the connection menu at any time, even during a session.
 *
 * CONNECTION MENU  (Alt+F12)
 *   - Up/Down select, Enter connects. Up to 8 connections (name, host or IP address, port) are saved.
 *       A = add     E = edit     D or Del = delete (asks Y to confirm)     W = WiFi settings
 *       Esc or Alt+F12 = resume the session you came from
 *   - Rows below the list:
 *       [ Add connection ]      [ Delete connection ] (pick one from a list)
 *       [ WiFi settings ]
 *       [ Screen size ]         cycles 24 rows (IBM-3278-2), 32 rows (IBM-3278-3), 43 rows (IBM-3278-4);
 *                               takes effect with the next connection and is remembered;
 *                               the default is 32 rows (IBM-3278-3-E)
 *       [ Alarm ]               Bell (default) or Flash screen; Left/Right adjusts bell volume (0-100%, default 100%).
 *       [ Key click ]           On (default) or Off; Left/Right adjusts click volume (0-100%, default 100%).
 *       [ Click frequency ]     100-2000 Hz, adjustable in 50 Hz steps; default 450 Hz.
 *       [ Click duration ]      2-20 ms, adjustable in 1 ms steps; default 6 ms.
 *       [ Resume session ] / [ Disconnect session ]   only while a session is open
 *   - A built-in connection, Forum3270 (www.moshix.tech, port 2300), is added once; delete or edit it freely.
 *   - A host name or an IP address both work. A DNS name needs a DNS server from your router (DHCP).
 *
 * WIFI SETTINGS  (menu > WiFi settings, or W)
 *   - Scan for WiFi networks (strongest first; open networks need no password), or enter a hidden
 *     SSID manually. F2 shows or hides the password while typing.
 *   - Forget saved WiFi network. WiFi name and password are stored in the board's flash in plain text.
 *
 * KEYBOARD
 *   Enter / Right Ctrl / KP Enter   ENTER            Esc                CLEAR
 *   Left Ctrl                       RESET (unlock)   F1..F12            PF1..PF12
 *   Shift+F1..F12                   PF13..PF24       PgUp / PgDn        PF7 / PF8
 *   Shift+PgUp / Shift+PgDn         PF19 / PF20      Alt+1 / 2 / 3      PA1 / PA2 / PA3
 *   Tab / Shift+Tab                 next / previous input field
 *   Home                            first input field
 *   End                             Erase EOF (clear to end of field)
 *   Insert                          toggle insert mode (INS shown on the status line)
 *   Backspace / Delete              delete character left / at cursor
 *   Arrow keys                      move the cursor
 *
 * SCREEN AND STATUS LINE
 *   - 80 columns by 24, 32 or 43 rows, plus a status line at the bottom showing: terminal type, lock
 *     indicator (X SYSTEM), error messages, an Alt+F12=Setup reminder, INS, connection state and the
 *     cursor row/column.
 *   - Video is standard 640x480 @ 60 Hz using an 8-colour VGA controller with a custom
 *     black/blue/green/cyan/red/magenta/yellow/white palette. Normal and bright variants
 *     share the same colour because the controller has only eight palette entries. The row height and font
 *     (16, 14, 9 or 8 pixel) are chosen automatically so that each screen size fills the picture.
 *   - 3270 colours and reverse video / underscore highlighting are shown; blinking is not.
 *
 * ALARM
 *   When the host sets the alarm flag in a write command, the board either plays a short alternating 1200/800 Hz bell warble (30 ms per tone, 240 ms total)
 *   on the audio jack or flashes the screen briefly, depending on the Alarm menu setting.
 *
 * TERMINAL TYPE AND PROTOCOL
 *   - Announces IBM-3278-3-E (32 rows, the default), IBM-3278-2 (24 rows) or IBM-3278-4-E (43 rows).
 *   - TN3270 over telnet: TERMINAL-TYPE, BINARY and END-OF-RECORD. TN3270E is not supported, and
 *     neither is TLS.
 *   - Write, Erase/Write, Erase/Write Alternate, Erase All Unprotected, Read Buffer, Read Modified and
 *     Read Modified All, plus Write Structured Field (Query reply with screen size, Erase/Reset and
 *     Outbound 3270DS). Extended attributes (SFE, SA, MF) are handled for colour and highlighting.
 *   - Not supported: APL / graphic-escape character sets (shown as plain characters), light pen,
 *     printing, partitions and graphics.
 *   - Some servers (e.g. a plain Hercules console) always run 24 rows, whatever the client announces.
 *
 * TUNING (near the top of the sketch)
 *   VGA_CTRL      display driver (VGA8Controller uses less framebuffer memory than VGA16Controller)
 *   FabGL memory  keep the default FABGLIB_MINFREELARGESTBLOCK = 40000.
 *   No modifications to fabglconf.h or other FabGL library files are required.
 *   The sketch uses a 128-entry drawing queue and initializes VGA before WiFi.
 *   VGA_VIEW_H    frame buffer height requested from FabGL (480 = full screen)
 *   USABLE_LINES  picture lines used for text; lower it if the bottom or top of the picture is cut off
 *   TERM_FONT_H   0 = automatic; 14 or 9 limits the biggest font used
 *   KEY_BRACKET_L / KEY_BRACKET_R   EBCDIC codes sent for [ and ]  (0xAD/0xBD, or 0xBA/0xBB for CP037)
 *
 * Credit: ESP3270 by Centar
 */

#include <WiFi.h>
#include <Preferences.h>
#include <esp_wifi.h>
#include <esp_timer.h>
#include "esp_heap_caps.h"  // DMA-capable/internal RAM diagnostics
#include "fabgl.h"

using namespace fabgl;

// VirtualKeyItem has LALT/RALT (no combined ALT flag)
#define KALT(k) ((k).LALT || (k).RALT)

// ============================ USER CONFIG ===================================
// WiFi/host DEFAULTS. Anything you save from the on-device setup menu (Alt+F12)
// is stored in flash and takes priority over these.
static const char*    WIFI_SSID = "your-ssid";
static const char*    WIFI_PASS = "your-password";
static const char*    HOST_ADDR = "192.168.1.50";   // machine running Hercules
static const uint16_t HOST_PORT = 3270;             // Hercules CNSLPORT

// EBCDIC code points used when TYPING '[' and ']' (CP1047/Hercules style).
// Use 0xBA / 0xBB for strict CP037.
#define KEY_BRACKET_L 0xAD
#define KEY_BRACKET_R 0xBD

// Display. 16 colours @ 640x400 needs ~128 KB RAM. If WiFi + video run out of
// memory on a board without PSRAM, use the lower-memory VGA8 controller.
// FabGL 1.0.9 keeps its RGB-to-palette lookup table separate from the displayed
// palette. Expose the protected rebuild method so our custom palette and colour
// selection stay synchronized without modifying the installed FabGL library.
class TN3270VGA8Controller : public fabgl::VGA8Controller {
public:
  void rebuildColorLookup() { updateRGB2PaletteLUT(); }
};
#define VGA_CTRL TN3270VGA8Controller
// Video timing: standard 640x480@60 Hz (what a 4:3 monitor is calibrated for). The frame
// buffer is only VGA_VIEW_W x VGA_VIEW_H, so RAM use is the same as before; the rest of
// the 480 lines is black. (Old mode, which 4:3 monitors may crop: VGA_640x400_70Hz.)
#define VGA_MODE   VGA_640x480_60Hz
#define VGA_VIEW_W 640
#define VGA_VIEW_H 480   // requested frame buffer height (full screen); setup() reads back what FabGL really gave us
#define VGA_Y0     vgaY0 // top margin (computed in setup so the screen is centred in the real viewport)
#define USABLE_LINES 472 // picture lines we draw in (480 minus a small margin); lower it if the bottom/top is cut off
#define TERM_FONT_H 0    // 0 = automatic (largest font that fits); 14 or 9 caps the biggest row height used
// ============================================================================

constexpr int COLS = 80, MAXROWS = 43, MAXN = MAXROWS * COLS;
static int ROWS = 24, N = ROWS * COLS;   // current screen: 24x80 (3278-2) or 43x80 (3278-4)
static const char* termType() { return ROWS >= 43 ? "IBM-3278-4-E" : ROWS >= 32 ? "IBM-3278-3-E" : "IBM-3278-2"; }
constexpr int CELL_W = 8;
static int CELL_H = 16;   // row height in pixels: chosen in setup() to fit the real viewport
static int vgaY0 = 0;     // top margin in pixels, also set in setup()

// Telnet
constexpr uint8_t T_IAC = 255, T_DONT = 254, T_DO = 253, T_WONT = 252, T_WILL = 251,
                  T_SB = 250, T_SE = 240, T_EOR = 239;
constexpr uint8_t O_BINARY = 0, O_TTYPE = 24, O_EOR = 25;

// AID codes
constexpr uint8_t AID_NONE = 0x60, AID_ENTER = 0x7D, AID_CLEAR = 0x6D,
                  AID_PA1 = 0x6C, AID_PA2 = 0x6E, AID_PA3 = 0x6B;
static const uint8_t AID_PF[24] = {
  0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0x7A, 0x7B, 0x7C,
  0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0x4A, 0x4B, 0x4C
};

// 12-bit buffer address code table
static const uint8_t ADDR12[64] = {
  0x40, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
  0x50, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
  0x60, 0x61, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F,
  0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F
};


// Key-click channel with sample-synchronous amplitude shaping.
// Unlike timer-driven volume changes, the envelope is applied to each audio
// sample. It starts and ends at zero amplitude, preventing switching transients.
class KeyClickWaveformGenerator : public WaveformGenerator {
public:
  KeyClickWaveformGenerator()
    : phaseAcc(0), phaseInc(0), samplePos(0), totalSamples(0), rampSamples(0), warbleSamples(0), highInc(0), lowInc(0) {}

  void setFrequency(int hz) override {
    if (hz < 1) hz = 1;
    uint32_t sr = sampleRate() ? sampleRate() : 16384;
    phaseInc = (((uint32_t)hz * 256U) << 11) / sr;
  }

  void beginPulse(int hz, uint32_t durationMs, int level) {
    beginSound(hz, durationMs, level, false);
  }

  void beginWarble(int level) { beginSound(800, 240, level, true); }

  void beginSound(int hz, uint32_t durationMs, int level, bool warble) {
    enable(false);
    phaseAcc = 0;
    samplePos = 0;
    uint32_t sr = sampleRate() ? sampleRate() : 16384;
    totalSamples = (sr * durationMs + 500U) / 1000U;
    if (totalSamples < 2) totalSamples = 2;

    // A quarter of the pulse, capped at about 1.5 ms, gives short clicks
    // enough shaping while leaving a clear steady-tone section on longer clicks.
    rampSamples = totalSamples / 4U;
    uint32_t maxRamp = (sr * 15U) / 10000U; // 1.5 ms
    if (rampSamples > maxRamp) rampSamples = maxRamp;
    if (rampSamples < 2) rampSamples = 2;
    if (rampSamples * 2U >= totalSamples) rampSamples = totalSamples / 2U;

    warbleSamples = warble ? (sr * 30U + 500U) / 1000U : 0;
    setFrequency(1200);
    highInc = phaseInc;
    setFrequency(hz);
    lowInc = phaseInc;
    setVolume(level);
    setDuration(totalSamples);
    enable(true);
  }

  int getSample() override {
    if (!enabled() || duration() == 0 || samplePos >= totalSamples) return 0;

    uint32_t idx = phaseAcc >> 11;
    int sample = sineTable[idx & 0xFFU];

    // Raised-cosine-like smoothstep envelope, evaluated per output sample.
    uint32_t env = 255;
    if (samplePos < rampSamples) {
      uint32_t x = (samplePos * 255U) / rampSamples;
      env = (x * x * (765U - 2U * x)) / 65025U;
    } else if (samplePos >= totalSamples - rampSamples) {
      uint32_t remaining = totalSamples - 1U - samplePos;
      uint32_t x = (remaining * 255U) / rampSamples;
      env = (x * x * (765U - 2U * x)) / 65025U;
    }

    sample = sample * volume() / 127;
    sample = sample * (int)env / 255;

    uint32_t inc = warbleSamples ? (((samplePos / warbleSamples) & 1U) ? lowInc : highInc) : phaseInc;
    phaseAcc = (phaseAcc + inc) & 0x7FFFFU;
    ++samplePos;
    decDuration(); // FabGL disables this channel exactly after the final sample
    return sample;
  }

private:
  static const int8_t sineTable[256];
  uint32_t phaseAcc;
  uint32_t phaseInc;
  uint32_t samplePos;
  uint32_t totalSamples;
  uint32_t rampSamples;
  uint32_t warbleSamples, highInc, lowInc;
};

const int8_t KeyClickWaveformGenerator::sineTable[256] = {
  0, 3, 6, 9, 12, 16, 19, 22, 25, 28, 31, 34, 37, 40, 43, 46,
  49, 51, 54, 57, 60, 63, 65, 68, 71, 73, 76, 78, 81, 83, 85, 88,
  90, 92, 94, 96, 98, 100, 102, 104, 106, 107, 109, 111, 112, 113, 115, 116,
  117, 118, 120, 121, 122, 122, 123, 124, 125, 125, 126, 126, 126, 127, 127, 127,
  127, 127, 127, 127, 126, 126, 126, 125, 125, 124, 123, 122, 122, 121, 120, 118,
  117, 116, 115, 113, 112, 111, 109, 107, 106, 104, 102, 100, 98, 96, 94, 92,
  90, 88, 85, 83, 81, 78, 76, 73, 71, 68, 65, 63, 60, 57, 54, 51,
  49, 46, 43, 40, 37, 34, 31, 28, 25, 22, 19, 16, 12, 9, 6, 3,
  0, -3, -6, -9, -12, -16, -19, -22, -25, -28, -31, -34, -37, -40, -43, -46,
  -49, -51, -54, -57, -60, -63, -65, -68, -71, -73, -76, -78, -81, -83, -85, -88,
  -90, -92, -94, -96, -98, -100, -102, -104, -106, -107, -109, -111, -112, -113, -115, -116,
  -117, -118, -120, -121, -122, -122, -123, -124, -125, -125, -126, -126, -126, -127, -127, -127,
  -127, -127, -127, -127, -126, -126, -126, -125, -125, -124, -123, -122, -122, -121, -120, -118,
  -117, -116, -115, -113, -112, -111, -109, -107, -106, -104, -102, -100, -98, -96, -94, -92,
  -90, -88, -85, -83, -81, -78, -76, -73, -71, -68, -65, -63, -60, -57, -54, -51,
  -49, -46, -43, -40, -37, -34, -31, -28, -25, -22, -19, -16, -12, -9, -6, -3
};

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
VGA_CTRL        display;
Canvas          canvas(&display);
PS2Controller   ps2;
SoundGenerator  soundGenerator;          // audio jack (DAC, GPIO 25)
KeyClickWaveformGenerator sineWave;   // sample-timed bell channel
KeyClickWaveformGenerator keyClickWave; // sample-shaped key-click channel
WiFiClient      client;

// Screen buffer. fab[]: bit7 = this cell is a field attribute,
// bits0-5 = attribute (0x20 prot, 0x10 numeric, 0x0C intensity, 0x01 MDT)
static uint8_t chb[MAXN];   // EBCDIC characters
static uint8_t fab[MAXN];   // field attributes
static uint8_t xfg[MAXN];   // extended colour (3270 code, 0 = default)
static uint8_t xhl[MAXN];   // extended highlight (0 = default)
static uint32_t rowHash[MAXROWS + 1];   // hash of what each row currently shows on the monitor
static bool     rowValid[MAXROWS + 1];
static bool    dirty[MAXROWS + 1];   // [ROWS] = status line

static int  cur = 0;
static bool kbLocked = true, insertMode = false, cursorOn = true;
static char oiaMsg[24] = "";
static const char* connStatus = "OFFLINE";

// Runtime configuration (loaded from flash, editable in the setup menu)
Preferences prefs;
static char     cfgSsid[33] = "", cfgPass[65] = "", cfgHost[64] = "";
static uint16_t cfgPort = 3270;
static uint32_t netLastTry = 0;
static uint32_t netConnAt = 0, netRx = 0;
static bool     netProbed = false;
static bool     menuMode = false, menuDirty = false;
static void openMenu();
static void menuKey(const VirtualKeyItem& k);

// Translation tables
static uint8_t E2A[256], A2E[256];

// Telnet state
enum { S_DATA, S_IAC, S_OPT, S_SB, S_SB_IAC };
static uint8_t tstate = S_DATA, topt = 0;
static uint8_t sbBuf[64]; static int sbLen = 0;
static uint8_t rec[6144]; static int recLen = 0;
static bool locOn[3], remOn[3];            // BINARY, TTYPE, EOR
static uint8_t outb[7000]; static int outLen = 0;
static uint8_t curFg = 0, curHl = 0;       // current SA state while parsing a write

static inline bool isFA(int a) { return fab[a] & 0x80; }

// ---------------------------------------------------------------------------
// EBCDIC <-> ASCII
// ---------------------------------------------------------------------------
struct XPair { uint8_t e; char a; bool both; };
static void initXlat() {
  memset(E2A, ' ', sizeof E2A);
  memset(A2E, 0, sizeof A2E);
  static const XPair p[] = {
    {0x40,' ',1},{0x4A,'c',0},{0x4B,'.',1},{0x4C,'<',1},{0x4D,'(',1},{0x4E,'+',1},{0x4F,'|',1},
    {0x50,'&',1},{0x5A,'!',1},{0x5B,'$',1},{0x5C,'*',1},{0x5D,')',1},{0x5E,';',1},{0x5F,'^',0},
    {0x60,'-',1},{0x61,'/',1},{0x6A,'|',0},{0x6B,',',1},{0x6C,'%',1},{0x6D,'_',1},{0x6E,'>',1},
    {0x6F,'?',1},{0x79,'`',1},{0x7A,':',1},{0x7B,'#',1},{0x7C,'@',1},{0x7D,'\'',1},{0x7E,'=',1},
    {0x7F,'"',1},{0xA1,'~',1},{0xB0,'^',1},{0xC0,'{',1},{0xD0,'}',1},{0xE0,'\\',1},
    {0xAD,'[',0},{0xBA,'[',0},{0xBB,']',0},{0xBD,']',0}
  };
  for (auto& x : p) { E2A[x.e] = x.a; if (x.both) A2E[(uint8_t)x.a] = x.e; }
  A2E[(uint8_t)'['] = KEY_BRACKET_L;
  A2E[(uint8_t)']'] = KEY_BRACKET_R;
  for (int i = 0; i < 9; i++) {
    E2A[0x81 + i] = 'a' + i;  A2E['a' + i] = 0x81 + i;
    E2A[0x91 + i] = 'j' + i;  A2E['j' + i] = 0x91 + i;
    E2A[0xC1 + i] = 'A' + i;  A2E['A' + i] = 0xC1 + i;
    E2A[0xD1 + i] = 'J' + i;  A2E['J' + i] = 0xD1 + i;
  }
  for (int i = 0; i < 8; i++) {
    E2A[0xA2 + i] = 's' + i;  A2E['s' + i] = 0xA2 + i;
    E2A[0xE2 + i] = 'S' + i;  A2E['S' + i] = 0xE2 + i;
  }
  E2A[0xA9] = 'z'; A2E['z'] = 0xA9;
  E2A[0xE9] = 'Z'; A2E['Z'] = 0xE9;
  for (int i = 0; i < 10; i++) { E2A[0xF0 + i] = '0' + i; A2E['0' + i] = 0xF0 + i; }
  E2A[0] = ' ';
}

// ---------------------------------------------------------------------------
// Buffer helpers
// ---------------------------------------------------------------------------
static void markAll() { for (int i = 0; i <= ROWS; i++) dirty[i] = true; }
static void invalidateRows() { memset(rowValid, 0, sizeof rowValid); }   // force a full repaint
static void touch(int a) { dirty[(a % N) / COLS] = true; }
static void markOIA() { dirty[ROWS] = true; }

static void clearBuffer() {
  memset(chb, 0, sizeof chb); memset(fab, 0, sizeof fab);
  memset(xfg, 0, sizeof xfg); memset(xhl, 0, sizeof xhl);
}

// ---------------------------------------------------------------------------
// Screen size and fonts
// ---------------------------------------------------------------------------
static int vpH = 400;          // real viewport height reported by FabGL
static int usableH = 396;      // lines we actually draw in: min(vpH, USABLE_LINES)
static int cfgRows = 32;       // saved choice: 24 (3278-2), 32 (3278-3) or 43 (3278-4)
static int curFontH = 14;      // glyph height of the font in use
static int glyphOff = 0;       // vertical offset of the glyph inside its row (CELL_H)
static const FontInfo* termFont = &fabgl::FONT_8x14; static int termFontH = 14, termPitch = 15;
static const FontInfo* menuFont = &fabgl::FONT_8x14; static int menuFontH = 14, menuPitch = 15;

// Row pitch = usable height / lines. Use the largest font that fits in that pitch; if the
// pitch is a bit taller than the font, the spare lines become spacing between rows.
static void pickFont(int lines, const FontInfo** f, int* fh, int* pitch) {
  struct FH { const FontInfo* f; int h; };
  const FH c[4] = { {&fabgl::FONT_8x16, 16}, {&fabgl::FONT_8x14, 14}, {&fabgl::FONT_8x9, 9}, {&fabgl::FONT_8x8, 8} };
  int pt = usableH / lines;
  for (int i = 0; i < 4; i++) {
    if (TERM_FONT_H && c[i].h > TERM_FONT_H) continue;
    if (c[i].h <= pt) {
      *f = c[i].f; *fh = c[i].h;
      *pitch = (pt < c[i].h + 4) ? pt : c[i].h + 4;   // never more than 4 lines of spacing
      return;
    }
  }
  *f = &fabgl::FONT_8x8; *fh = 8; *pitch = 8;
}

static void layoutFonts() {
  pickFont(25, &menuFont, &menuFontH, &menuPitch);          // menus: 24 lines + 1
  pickFont(ROWS + 1, &termFont, &termFontH, &termPitch);    // terminal: screen rows + status line
}

// menu = true: font for the setup menus; false: font for the 3270 screen
static void applyFont(bool menu) {
  CELL_H = menu ? menuPitch : termPitch;
  curFontH = menu ? menuFontH : termFontH;
  glyphOff = (CELL_H - curFontH) / 2;
  int lines = menu ? 25 : ROWS + 1;
  vgaY0 = (usableH - lines * CELL_H) / 2;
  if (vgaY0 < 0) vgaY0 = 0;
  canvas.selectFont(menu ? menuFont : termFont);
  invalidateRows();
}

static void setScreenRows(int rows) {
  ROWS = rows; N = rows * COLS;
  clearBuffer(); cur = 0;
  layoutFonts();
  invalidateRows();
  markAll();
}

// ---------------------------------------------------------------------------
// Alarm: bell-like chime on the audio jack, or a brief screen flash
// ---------------------------------------------------------------------------
static int cfgAlarm = 0;                 // 0 = bell, 1 = flash screen (saved)
static bool cfgKeyClick = true;          // key click enabled by default; saved
static uint16_t cfgKeyClickHz = 450;     // adjustable 100-2000 Hz; saved
static uint8_t cfgKeyClickMs = 6;        // adjustable 2-20 ms; saved
static uint8_t cfgKeyClickVolume = 100;  // 0-100 percent; saved
static uint8_t cfgBellVolume = 100;      // 0-100 percent; saved
static uint32_t flashUntil = 0;
static volatile bool chimeActive = false;
static bool flashOn = false;

static int volumePercentToFabGL(uint8_t percent) {
  if (percent > 100) percent = 100;
  return ((int)percent * 127 + 50) / 100;
}

static void adjustVolumePercent(uint8_t &volume, int direction) {
  int next = (int)volume + (direction > 0 ? 5 : -5);
  if (next < 0) next = 0;
  if (next > 100) next = 100;
  volume = (uint8_t)next;
}

static void startChime() {
  keyClickWave.enable(false);
  chimeActive = true;
  sineWave.beginWarble(volumePercentToFabGL(cfgBellVolume));
}

static void ringAlarm() {
  if (cfgAlarm == 0) startChime();
  else { flashOn = true; flashUntil = millis() + 120; markAll(); }
}

static void alarmService() {
  uint32_t now = millis();
  if (chimeActive && (!sineWave.enabled() || sineWave.duration() == 0))
    chimeActive = false;
  if (flashOn && (int32_t)(now - flashUntil) >= 0) { flashOn = false; markAll(); }
}

// The key-click waveform shapes its own amplitude at the audio sample rate.
// No periodic ESP timer or asynchronous setVolume calls are used.
static void startKeyClickPulse(bool preview) {
  if ((!preview && !cfgKeyClick) || (chimeActive && sineWave.enabled() && sineWave.duration() != 0)) return;
  keyClickWave.beginPulse(
    cfgKeyClickHz,
    (uint32_t)cfgKeyClickMs,
    volumePercentToFabGL(cfgKeyClickVolume)
  );
}

static void startKeyClick() { startKeyClickPulse(false); }

// Preview is allowed even if normal Key Click is switched OFF.
static void previewKeyClick() { startKeyClickPulse(true); }

static void setCursor(int a) {
  touch(cur);
  cur = ((a % N) + N) % N;
  touch(cur); markOIA();
}

static void setStatus(const char* s) { connStatus = s; markOIA(); }
static void inhibit(const char* m) { strlcpy(oiaMsg, m, sizeof oiaMsg); markOIA(); }

static int decodeAddr(uint8_t b1, uint8_t b2) {
  int a;
  if ((b1 & 0xC0) == 0) a = ((b1 & 0x3F) << 8) | b2;    // 14-bit
  else                  a = ((b1 & 0x3F) << 6) | (b2 & 0x3F);   // 12-bit
  return a % N;
}

static uint8_t lastFAattr() {
  for (int a = N - 1; a >= 0; a--) if (isFA(a)) return fab[a] & 0x3F;
  return 0;
}

// index of FA governing cell a, or -1 for unformatted
static int fieldStart(int a) {
  for (int k = 0; k < N; k++) {
    int p = (a - k + N) % N;
    if (isFA(p)) return p;
  }
  return -1;
}

// start of next unprotected field at/after 'from' (cell after its FA)
static int nextUnprot(int from) {
  for (int k = 0; k < N; k++) {
    int p = (from + k) % N;
    if (isFA(p) && !(fab[p] & 0x20)) {
      int s = (p + 1) % N;
      if (!isFA(s)) return s;
    }
  }
  return 0;
}

static int prevUnprot() {
  for (int k = 1; k < N; k++) {
    int p = (cur - k + N) % N;
    if (isFA(p) && !(fab[p] & 0x20)) {
      int s = (p + 1) % N;
      if (!isFA(s) && s != cur) return s;
    }
  }
  return cur;
}

// distance from 'a' to last cell of its field
static int fieldTail(int a) {
  int d = 0;
  while (d < N - 1 && !isFA((a + d + 1) % N)) d++;
  return d;
}

static void putText(int row, int col, const char* s) {
  for (int a = row * COLS + col; *s && a < N; s++, a++) { chb[a] = A2E[(uint8_t)*s]; fab[a] = 0; }
}

// ---------------------------------------------------------------------------
// Telnet output
// ---------------------------------------------------------------------------
static void tx(const uint8_t* d, size_t n) { if (client.connected()) client.write(d, n); }
static void txIAC(uint8_t cmd, uint8_t opt) { uint8_t b[3] = {T_IAC, cmd, opt}; tx(b, 3); }

static void oAdd(uint8_t b) { if (outLen < (int)sizeof outb - 4) outb[outLen++] = b; }
static void oData(uint8_t b) { oAdd(b); if (b == 0xFF) oAdd(0xFF); }
static void oAddr(int a) { oData(ADDR12[(a >> 6) & 0x3F]); oData(ADDR12[a & 0x3F]); }

// mode: 0 = AID + cursor only, 1 = modified fields, 2 = whole buffer (Read Buffer)
static void sendScreen(uint8_t aid, int mode) {
  outLen = 0;
  oData(aid); oAddr(cur);
  if (mode == 1) {
    bool anyFA = false;
    for (int a = 0; a < N; a++) if (isFA(a)) { anyFA = true; break; }
    if (!anyFA) {
      for (int a = 0; a < N; a++) if (chb[a]) oData(chb[a]);
    } else {
      for (int a = 0; a < N; a++) {
        if (isFA(a) && (fab[a] & 1)) {
          int s = (a + 1) % N;
          oData(0x11); oAddr(s);
          for (int q = s, k = 0; !isFA(q) && k < N; q = (q + 1) % N, k++)
            if (chb[q]) oData(chb[q]);
        }
      }
    }
  } else if (mode == 2) {
    for (int a = 0; a < N; a++) {
      if (isFA(a)) { oData(0x1D); oData(ADDR12[fab[a] & 0x3F]); }
      else oData(chb[a]);
    }
  }
  oAdd(T_IAC); oAdd(T_EOR);
  tx(outb, outLen);
}

static bool sendAID(uint8_t aid) {
  if (!client.connected()) { inhibit("X NOT CONNECTED"); return false; }
  bool shortRead = (aid == AID_CLEAR || aid == AID_PA1 || aid == AID_PA2 || aid == AID_PA3);
  if (aid == AID_CLEAR) { clearBuffer(); setCursor(0); markAll(); }
  sendScreen(aid, shortRead ? 0 : 1);
  kbLocked = true; markOIA();
  return true;
}

// ---------------------------------------------------------------------------
// 3270 data stream (host -> terminal)
// ---------------------------------------------------------------------------
static inline void putCh(int a, uint8_t e) {
  fab[a] = 0; chb[a] = e; xfg[a] = curFg; xhl[a] = curHl;
}

static void setFA(int a, uint8_t attr, uint8_t fg, uint8_t hl) {
  fab[a] = 0x80 | (attr & 0x3F); chb[a] = 0; xfg[a] = fg; xhl[a] = hl;
}

static void hostWrite(const uint8_t* d, int dn, bool erase) {
  if (dn < 2) return;
  uint8_t wcc = d[1];
  if (erase) { clearBuffer(); cur = 0; }
  if (wcc & 0x01) for (int a = 0; a < N; a++) if (isFA(a)) fab[a] &= ~1;
  curFg = curHl = 0;
  oiaMsg[0] = 0;

  int ba = cur;
  int i = 2;
  while (i < dn) {
    uint8_t b = d[i++];
    switch (b) {
      case 0x11:  // SBA
        if (i + 1 < dn + 0) { ba = decodeAddr(d[i], d[i + 1]); } i += 2; break;
      case 0x1D:  // SF
        if (i < dn) setFA(ba, d[i], 0, 0);
        i++; ba = (ba + 1) % N; break;
      case 0x29: { // SFE
        int cnt = (i < dn) ? d[i] : 0; i++;
        uint8_t basic = 0, fg = 0, hl = 0;
        for (int k = 0; k < cnt && i + 1 < dn + 1; k++, i += 2) {
          uint8_t t = d[i], v = d[i + 1];
          if (t == 0xC0) basic = v; else if (t == 0x41) hl = v; else if (t == 0x42) fg = v;
        }
        setFA(ba, basic, fg, hl); ba = (ba + 1) % N; break;
      }
      case 0x28: { // SA
        uint8_t t = d[i], v = d[i + 1]; i += 2;
        if (t == 0x00) { curFg = curHl = 0; }
        else if (t == 0x41) curHl = (v == 0) ? 0 : v;
        else if (t == 0x42) curFg = (v == 0) ? 0 : v;
        break;
      }
      case 0x2C: { // MF
        int cnt = (i < dn) ? d[i] : 0; i++;
        if (isFA(ba)) {
          for (int k = 0; k < cnt; k++, i += 2) {
            uint8_t t = d[i], v = d[i + 1];
            if (t == 0xC0) fab[ba] = 0x80 | (v & 0x3F);
            else if (t == 0x41) xhl[ba] = v; else if (t == 0x42) xfg[ba] = v;
          }
        } else i += cnt * 2;
        ba = (ba + 1) % N; break;
      }
      case 0x13:  // IC
        cur = ba; break;
      case 0x05: { // PT
        int pos = ba;
        for (int k = 0; k < N; k++) {
          if (isFA(pos) && !(fab[pos] & 0x20)) { ba = (pos + 1) % N; break; }
          pos = (pos + 1) % N;
        }
        break;
      }
      case 0x3C: { // RA
        int stop = decodeAddr(d[i], d[i + 1]); i += 2;
        uint8_t ch = d[i++];
        if (ch == 0x08) ch = d[i++];
        int cnt = (stop - ba + N) % N; if (cnt == 0) cnt = N;
        for (int k = 0; k < cnt; k++) { putCh(ba, ch); ba = (ba + 1) % N; }
        break;
      }
      case 0x12: { // EUA
        int stop = decodeAddr(d[i], d[i + 1]); i += 2;
        int cnt = (stop - ba + N) % N; if (cnt == 0) cnt = N;
        int f = fieldStart(ba); uint8_t at = (f >= 0) ? (fab[f] & 0x3F) : 0;
        for (int k = 0; k < cnt; k++) {
          if (isFA(ba)) at = fab[ba] & 0x3F;
          else if (!(at & 0x20)) chb[ba] = 0;
          ba = (ba + 1) % N;
        }
        break;
      }
      case 0x08:  // GE - graphic escape, shown as a plain char
        if (i < dn) { putCh(ba, d[i] ? d[i] : 0x40); i++; ba = (ba + 1) % N; }
        break;
      default:
        putCh(ba, (b < 0x40) ? 0 : b);
        ba = (ba + 1) % N;
        break;
    }
  }
  if (wcc & 0x02) kbLocked = false;
  if (wcc & 0x04) ringAlarm();
  markAll();
}

static void eraseAllUnprotected() {
  uint8_t at = lastFAattr();
  for (int a = 0; a < N; a++) {
    if (isFA(a)) { at = fab[a] & 0x3F; if (!(at & 0x20)) fab[a] &= ~1; }
    else if (!(at & 0x20)) chb[a] = 0;
  }
  setCursor(nextUnprot(0));
  kbLocked = false; markAll();
}

// ---- structured fields: Query reply ----
static void oSF(const uint8_t* b, int n) {
  oData((n + 2) >> 8); oData((n + 2) & 0xFF);
  for (int i = 0; i < n; i++) oData(b[i]);
}

// Reply to a Read Partition Query: tell the host our screen size.
static void sendQueryReply() {
  outLen = 0;
  oData(0x88);                                              // AID: structured field
  const uint8_t summary[] = {0x81, 0x80, 0x80, 0x81, 0x84, 0xA6};      // replies that follow
  oSF(summary, sizeof summary);
  const uint8_t usable[] = {0x81, 0x81, 0x01, 0x00,                    // usable area
                            (uint8_t)(COLS >> 8), (uint8_t)(COLS & 0xFF),
                            (uint8_t)(ROWS >> 8), (uint8_t)(ROWS & 0xFF),
                            0x01, 0x00, 0x0A, 0x02, 0xE5, 0x00, 0x02, 0x00, 0x6F, 0x09, 0x0C,
                            (uint8_t)(N >> 8), (uint8_t)(N & 0xFF)};
  oSF(usable, sizeof usable);
  const uint8_t alnum[] = {0x81, 0x84, 0x00, (uint8_t)(N >> 8), (uint8_t)(N & 0xFF), 0x00};   // alphanumeric partitions
  oSF(alnum, sizeof alnum);
  const uint8_t implicitp[] = {0x81, 0xA6, 0x00, 0x00, 0x0B, 0x01, 0x00,                       // implicit partition:
                               0x00, 0x50, 0x00, 0x18,                                          //   default 80x24
                               0x00, 0x50, (uint8_t)(ROWS >> 8), (uint8_t)(ROWS & 0xFF)};       //   alternate 80xROWS
  oSF(implicitp, sizeof implicitp);
  oAdd(T_IAC); oAdd(T_EOR);
  tx(outb, outLen);
  Serial.printf("WSF: sent query reply (%d x %d)\n", COLS, ROWS);
}

static void processCommand(const uint8_t* d, int n);

// Write Structured Field: Read Partition (query), Erase/Reset, and Outbound 3270DS (a normal command inside)
static void handleWSF(const uint8_t* d, int n) {
  int i = 1;
  while (i + 3 <= n) {
    int len = (d[i] << 8) | d[i + 1];
    if (len == 0) len = n - i;
    if (len < 3 || i + len > n) break;
    uint8_t id = d[i + 2];
    if (id == 0x01 && len >= 5 && d[i + 4] >= 0x02) sendQueryReply();            // Read Partition: Query / Query List
    else if (id == 0x03) { clearBuffer(); setCursor(0); markAll(); }               // Erase/Reset
    else if (id == 0x40 && len >= 5) processCommand(d + i + 4, len - 4);           // Outbound 3270DS
    i += len;
  }
}

static void processCommand(const uint8_t* d, int n) {
  if (n < 1) return;
  Serial.printf("cmd 0x%02X len %d\n", d[0], n);
  switch (d[0]) {
    case 0x01: case 0xF1: hostWrite(d, n, false); break;                          // Write
    case 0x05: case 0xF5: case 0x0D: case 0x7E: hostWrite(d, n, true); break;    // Erase/Write (Alt)
    case 0x0F: case 0x6F: eraseAllUnprotected(); break;                           // Erase All Unprotected
    case 0x02: case 0xF2: sendScreen(AID_NONE, 2); break;                         // Read Buffer
    case 0x06: case 0xF6: case 0x0E: case 0x6E: sendScreen(AID_NONE, 1); break;  // Read Modified
    case 0x11: case 0xF3: handleWSF(d, n); break;                                 // Write Structured Field
    default: break;
  }
}

static void processRecord() { processCommand(rec, recLen); }

// ---------------------------------------------------------------------------
// Telnet input
// ---------------------------------------------------------------------------
static int optIdx(uint8_t o) { return o == O_BINARY ? 0 : o == O_TTYPE ? 1 : o == O_EOR ? 2 : -1; }

static void handleOption(uint8_t cmd, uint8_t opt) {
  Serial.printf("telnet in: cmd %u opt %u\n", (unsigned)cmd, (unsigned)opt);
  int i = optIdx(opt);
  switch (cmd) {
    case T_DO:
      if (i >= 0) { if (!locOn[i]) { locOn[i] = true; txIAC(T_WILL, opt); } }
      else txIAC(T_WONT, opt);
      break;
    case T_WILL:
      if (i == 0 || i == 2) { if (!remOn[i]) { remOn[i] = true; txIAC(T_DO, opt); } }
      else txIAC(T_DONT, opt);
      break;
    case T_DONT:
      if (i >= 0 && locOn[i]) { locOn[i] = false; txIAC(T_WONT, opt); }
      break;
    case T_WONT:
      if (i >= 0 && remOn[i]) { remOn[i] = false; txIAC(T_DONT, opt); }
      break;
  }
}

static void handleSB() {
  if (sbLen >= 2 && sbBuf[0] == O_TTYPE && sbBuf[1] == 1) {   // SEND
    uint8_t r[64]; int n = 0;
    r[n++] = T_IAC; r[n++] = T_SB; r[n++] = O_TTYPE; r[n++] = 0;
    for (const char* t = termType(); *t; t++) r[n++] = *t;
    r[n++] = T_IAC; r[n++] = T_SE;
    tx(r, n);
    Serial.printf("telnet: sent terminal type %s\n", termType());
  }
}

static void telnetByte(uint8_t b) {
  switch (tstate) {
    case S_DATA:
      if (b == T_IAC) tstate = S_IAC;
      else if (recLen < (int)sizeof rec) rec[recLen++] = b;
      break;
    case S_IAC:
      if (b == T_IAC) { if (recLen < (int)sizeof rec) rec[recLen++] = 0xFF; tstate = S_DATA; }
      else if (b == T_EOR) { processRecord(); recLen = 0; tstate = S_DATA; }
      else if (b >= T_WILL && b <= T_DONT) { topt = b; tstate = S_OPT; }
      else if (b == T_SB) { sbLen = 0; tstate = S_SB; }
      else tstate = S_DATA;
      break;
    case S_OPT: handleOption(topt, b); tstate = S_DATA; break;
    case S_SB:
      if (b == T_IAC) tstate = S_SB_IAC;
      else if (sbLen < (int)sizeof sbBuf) sbBuf[sbLen++] = b;
      break;
    case S_SB_IAC:
      if (b == T_SE) { handleSB(); tstate = S_DATA; }
      else if (b == T_IAC) { if (sbLen < (int)sizeof sbBuf) sbBuf[sbLen++] = 0xFF; tstate = S_SB; }
      else tstate = S_DATA;
      break;
  }
}

// ---------------------------------------------------------------------------
// Keyboard editing
// ---------------------------------------------------------------------------
static bool typeChar(uint8_t asc) {
  int f = fieldStart(cur);
  if (isFA(cur) || (f >= 0 && (fab[f] & 0x20))) { inhibit("X PROTECTED"); return false; }
  if (f >= 0 && (fab[f] & 0x10)) {
    if (!((asc >= '0' && asc <= '9') || asc == '.' || asc == '-')) { inhibit("X NUMERIC"); return false; }
  }
  uint8_t e = A2E[asc];
  if (!e) return false;
  if (insertMode) {
    int d = fieldTail(cur);
    int last = (cur + d) % N;
    if (chb[last] != 0 && d > 0) { inhibit("X FIELD FULL"); return false; }
    for (int i = d; i > 0; i--) chb[(cur + i) % N] = chb[(cur + i - 1) % N];
    for (int i = 0; i <= d; i++) touch(cur + i);
  }
  chb[cur] = e; xfg[cur] = 0; xhl[cur] = 0;
  if (f >= 0) fab[f] |= 1;
  touch(cur);
  int nx = (cur + 1) % N;
  if (isFA(nx)) nx = nextUnprot(nx);
  setCursor(nx);
  return true;
}

static bool deleteChar() {
  int f = fieldStart(cur);
  if (isFA(cur) || (f >= 0 && (fab[f] & 0x20))) { inhibit("X PROTECTED"); return false; }
  int d = fieldTail(cur);
  for (int i = 0; i < d; i++) chb[(cur + i) % N] = chb[(cur + i + 1) % N];
  chb[(cur + d) % N] = 0;
  if (f >= 0) fab[f] |= 1;
  for (int i = 0; i <= d; i++) touch(cur + i);
  return true;
}

static bool eraseEOF() {
  int f = fieldStart(cur);
  if (isFA(cur) || (f >= 0 && (fab[f] & 0x20))) { inhibit("X PROTECTED"); return false; }
  int d = fieldTail(cur);
  for (int i = 0; i <= d; i++) { chb[(cur + i) % N] = 0; touch(cur + i); }
  if (f >= 0) fab[f] |= 1;
  return true;
}

static void handleKey(const VirtualKeyItem& k) {
  if (!k.down) return;
  if (menuMode) { menuKey(k); return; }
  if ((KALT(k) && k.vk == VK_F12) || (k.CTRL && KALT(k) && k.vk == VK_W)) { openMenu(); return; }
  cursorOn = true;
  if (k.vk == VK_LCTRL) { kbLocked = false; insertMode = false; oiaMsg[0] = 0; markOIA(); startKeyClick(); return; }
  if (kbLocked) { inhibit("X SYSTEM"); return; }
  oiaMsg[0] = 0; markOIA();

  bool accepted = false;
  if (k.vk >= VK_F1 && k.vk <= VK_F12) {
    int n = (int)k.vk - (int)VK_F1;
    accepted = sendAID(AID_PF[n + (k.SHIFT ? 12 : 0)]);
  } else if (KALT(k) && (k.vk == VK_1 || k.vk == VK_2 || k.vk == VK_3)) {
    accepted = sendAID(k.vk == VK_1 ? AID_PA1 : k.vk == VK_2 ? AID_PA2 : AID_PA3);
  } else {
    switch (k.vk) {
      case VK_RETURN: case VK_KP_ENTER: case VK_RCTRL: accepted = sendAID(AID_ENTER); break;
      case VK_ESCAPE:   accepted = sendAID(AID_CLEAR); break;
      case VK_PAGEUP:   accepted = sendAID(AID_PF[k.SHIFT ? 18 : 6]); break;
      case VK_PAGEDOWN: accepted = sendAID(AID_PF[k.SHIFT ? 19 : 7]); break;
      case VK_LEFT:     setCursor(cur - 1); accepted = true; break;
      case VK_RIGHT:    setCursor(cur + 1); accepted = true; break;
      case VK_UP:       setCursor(cur - COLS); accepted = true; break;
      case VK_DOWN:     setCursor(cur + COLS); accepted = true; break;
      case VK_TAB:      setCursor(k.SHIFT ? prevUnprot() : nextUnprot((cur + 1) % N)); accepted = true; break;
      case VK_HOME:     setCursor(nextUnprot(0)); accepted = true; break;
      case VK_END:      accepted = eraseEOF(); break;
      case VK_INSERT:   insertMode = !insertMode; markOIA(); accepted = true; break;
      case VK_DELETE:   accepted = deleteChar(); break;
      case VK_BACKSPACE: setCursor(cur - 1); accepted = deleteChar(); break;
      default:
        if (!k.CTRL && !KALT(k) && k.ASCII >= 0x20 && k.ASCII < 0x7F)
          accepted = typeChar(k.ASCII);
        break;
    }
  }
  if (accepted) startKeyClick();
}

// ---------------------------------------------------------------------------
// Rendering
// ---------------------------------------------------------------------------
static Color mapColor(uint8_t c) {
  switch (c) {
    case 0xF1: return Color::BrightBlue;
    case 0xF2: return Color::BrightRed;
    case 0xF3: return Color::BrightMagenta;
    case 0xF4: return Color::BrightGreen;
    case 0xF5: return Color::BrightCyan;
    case 0xF6: return Color::BrightYellow;
    case 0xF7: return Color::BrightWhite;
    case 0xF8: return Color::BrightBlack;
    case 0xF9: return Color::Blue;
    case 0xFA: return Color::Yellow;
    case 0xFB: return Color::Magenta;
    case 0xFC: return Color::Green;
    case 0xFD: return Color::Cyan;
    case 0xFE: return Color::White;
    case 0xFF: return Color::BrightWhite;
    default:   return Color::BrightGreen;
  }
}

static Color defaultColor(uint8_t attr) {
  bool prot = attr & 0x20;
  bool intens = ((attr >> 2) & 3) == 2;
  if (prot) return intens ? Color::BrightWhite : Color::BrightBlue;
  return intens ? Color::BrightRed : Color::BrightGreen;
}

static bool g_trace = false;   // debug: trace the first render() call over Serial

// Paint the spacing lines above/below the glyphs when the row is taller than the font.
static void fillGaps(int x, int y, int w) {
  int bot = CELL_H - glyphOff - curFontH;
  if (glyphOff > 0) canvas.fillRectangle(x, y, x + w - 1, y + glyphOff - 1);
  if (bot > 0) canvas.fillRectangle(x, y + glyphOff + curFontH, x + w - 1, y + CELL_H - 1);
}

static void flushRun(int x, int y, char* s, int n, Color fg, Color bg, bool ul) {
  if (n <= 0) return;
  s[n] = 0;
  canvas.setPenColor(fg);
  canvas.setBrushColor(bg);
  canvas.drawText(x, y + glyphOff, s);       // glyph cells paint their own background, so the row never goes blank
  fillGaps(x, y, n * CELL_W);
  if (ul) canvas.drawLine(x, y + glyphOff + curFontH - 1, x + n * CELL_W - 1, y + glyphOff + curFontH - 1);
}

static void render() {
  bool any = false;
  for (int i = 0; i <= ROWS; i++) if (dirty[i]) { any = true; break; }
  if (!any) return;

  uint8_t fattr = 0, ffg = 0, fhl = 0;
  for (int a = N - 1; a >= 0; a--)
    if (isFA(a)) { fattr = fab[a] & 0x3F; ffg = xfg[a]; fhl = xhl[a]; break; }

  char line[COLS + 1];
  char cch[COLS]; Color cfg[COLS], cbg[COLS]; bool cul[COLS];
  for (int r = 0; r < ROWS; r++) {
    bool dr = dirty[r];
    uint32_t h = 2166136261u;
    for (int c = 0; c < COLS; c++) {
      int a = r * COLS + c;
      bool fa = isFA(a);
      if (fa) { fattr = fab[a] & 0x3F; ffg = xfg[a]; fhl = xhl[a]; }
      if (!dr) continue;

      bool hidden = fa || (((fattr >> 2) & 3) == 3);
      uint8_t cc = (!fa && xfg[a]) ? xfg[a] : ffg;
      uint8_t hl = (!fa && xhl[a]) ? xhl[a] : fhl;
      Color fg = cc ? mapColor(cc) : defaultColor(fattr);
      Color bg = Color::Black;
      char ch = hidden ? ' ' : (chb[a] ? (char)E2A[chb[a]] : ' ');
      bool ul = (hl == 0xF4);
      bool inv = (hl == 0xF2) ^ (a == cur && cursorOn) ^ flashOn;
      if (inv) { Color t = fg; fg = (bg == Color::Black && fg == Color::Black) ? Color::White : bg; bg = t; }

      cch[c] = ch; cfg[c] = fg; cbg[c] = bg; cul[c] = ul;
      h = (h ^ (uint8_t)ch) * 16777619u;
      h = (h ^ (uint8_t)fg) * 16777619u;
      h = (h ^ (uint8_t)bg) * 16777619u;
      h = (h ^ (ul ? 1u : 0u)) * 16777619u;
    }
    if (!dr) continue;
    dirty[r] = false;
    if (rowValid[r] && rowHash[r] == h) continue;      // this row looks exactly as it did: don't redraw it
    rowHash[r] = h; rowValid[r] = true;

    int runLen = 0, runX = 0;
    Color runFg = Color::White, runBg = Color::Black; bool runUl = false;
    for (int c = 0; c < COLS; c++) {
      if (runLen > 0 && (cfg[c] != runFg || cbg[c] != runBg || cul[c] != runUl)) {
        flushRun(runX, VGA_Y0 + r * CELL_H, line, runLen, runFg, runBg, runUl);
        runLen = 0;
      }
      if (runLen == 0) { runX = c * CELL_W; runFg = cfg[c]; runBg = cbg[c]; runUl = cul[c]; }
      line[runLen++] = cch[c];
    }
    flushRun(runX, VGA_Y0 + r * CELL_H, line, runLen, runFg, runBg, runUl);
  }

  if (dirty[ROWS]) {
    char s[COLS + 1];
    memset(s, ' ', COLS); s[COLS] = 0;
    auto put = [&](int col, const char* t) { for (; *t && col < COLS; t++, col++) s[col] = *t; };
    put(0, termType());                                   // terminal type, left side
    if (kbLocked) put(13, "X SYSTEM");
    if (oiaMsg[0]) put(22, oiaMsg); else put(38, "Alt+F12=Setup");
    if (insertMode) put(54, "INS");
    put(58, connStatus);
    char pos[12];
    snprintf(pos, sizeof pos, "%03d/%03d", cur / COLS + 1, cur % COLS + 1);
    put(72, pos);
    canvas.setPenColor(Color::BrightWhite);
    canvas.setBrushColor(Color::Blue);
    int oy = VGA_Y0 + ROWS * CELL_H;
    canvas.drawText(0, oy + glyphOff, s);
    fillGaps(0, oy, COLS * CELL_W);
    dirty[ROWS] = false;
  }
  if (g_trace) Serial.println("render: done");
  g_trace = false;
}

// ---------------------------------------------------------------------------
// Network service
// ---------------------------------------------------------------------------
static void onConnected() {
  Serial.println("net: host connected");
  netConnAt = millis(); netRx = 0; netProbed = false;
  memset(locOn, 0, sizeof locOn); memset(remOn, 0, sizeof remOn);
  tstate = S_DATA; recLen = 0;
  clearBuffer(); cur = 0; kbLocked = true; insertMode = false;
  putText(0, 0, "TN3270 connected - waiting for host...");
  setStatus("ONLINE"); markAll();
}

// ---------------------------------------------------------------------------
// Session state
// ---------------------------------------------------------------------------
static bool sessionWanted = false;   // the user picked a connection
static bool sessionUp = false;       // TCP session to the host is established
static char curConnName[24] = "";

// ---------------------------------------------------------------------------
// Saved configuration: WiFi + list of host connections
// ---------------------------------------------------------------------------
constexpr int MAXCONN = 8;
struct SavedConn { char name[24]; char host[64]; uint16_t port; };
static SavedConn saved[MAXCONN];
static int connCount = 0;
static int lastConn = -1;   // index of the connection used last (-1 = none yet)

static void saveConns() {
  prefs.putUChar("cn", (uint8_t)connCount);
  char k[8];
  for (int i = 0; i < connCount; i++) {
    snprintf(k, sizeof k, "n%d", i); prefs.putString(k, saved[i].name);
    snprintf(k, sizeof k, "h%d", i); prefs.putString(k, saved[i].host);
    snprintf(k, sizeof k, "p%d", i); prefs.putUShort(k, saved[i].port);
  }
}

static void loadConfig() {
  String s1 = prefs.getString("ssid", "");
  String p1 = prefs.getString("pass", "");
  if (!s1.length() && strcmp(WIFI_SSID, "your-ssid") != 0) { s1 = WIFI_SSID; p1 = WIFI_PASS; }
  strlcpy(cfgSsid, s1.c_str(), sizeof cfgSsid);
  strlcpy(cfgPass, p1.c_str(), sizeof cfgPass);

  connCount = prefs.getUChar("cn", 0);
  if (connCount > MAXCONN) connCount = MAXCONN;
  lastConn = prefs.getChar("last", -1);
  { int r = prefs.getUChar("rows", 32); cfgRows = (r == 24 || r == 32 || r == 43) ? r : 32; }   // default: 32 rows (IBM-3278-3-E)
  cfgAlarm = (prefs.getUChar("alarm", 0) == 1) ? 1 : 0;
  cfgKeyClick = prefs.getBool("keyclick", true);  // older configurations default to ON
  { uint16_t hz = prefs.getUShort("kcfreq", 450); cfgKeyClickHz = (hz >= 100 && hz <= 2000) ? hz : 450; }
  { uint8_t ms = prefs.getUChar("kcdur", 6); cfgKeyClickMs = (ms >= 2 && ms <= 20) ? ms : 6; }
  { uint8_t v = prefs.getUChar("kcv", 100); cfgKeyClickVolume = (v <= 100) ? v : 100; }
  { uint8_t v = prefs.getUChar("bellv", 100); cfgBellVolume = (v <= 100) ? v : 100; }
  // Migrate the previous factory defaults to the new defaults; preserve other saved choices.
  if (cfgKeyClickHz == 150 && cfgKeyClickMs == 4) {
    cfgKeyClickHz = 450; cfgKeyClickMs = 6;
    prefs.putUShort("kcfreq", cfgKeyClickHz);
    prefs.putUChar("kcdur", cfgKeyClickMs);
  }
  char k[8];
  for (int i = 0; i < connCount; i++) {
    snprintf(k, sizeof k, "n%d", i); String n = prefs.getString(k, "");
    snprintf(k, sizeof k, "h%d", i); String h = prefs.getString(k, "");
    snprintf(k, sizeof k, "p%d", i);
    strlcpy(saved[i].name, n.c_str(), sizeof saved[i].name);
    strlcpy(saved[i].host, h.c_str(), sizeof saved[i].host);
    saved[i].port = prefs.getUShort(k, 3270);
  }
  bool renamed = false;                // built-in entry used to be called "Moshix" / "Moshix BBS"
  for (int i = 0; i < connCount; i++)
    if ((!strcmp(saved[i].name, "Moshix") || !strcmp(saved[i].name, "Moshix BBS")) &&
        !strcmp(saved[i].host, "www.moshix.tech") && saved[i].port == 2300) {
      strlcpy(saved[i].name, "Forum3270", sizeof saved[i].name);
      renamed = true;
    }
  if (renamed) saveConns();
  if (connCount == 0) {            // migrate the single host saved by older builds
    String h = prefs.getString("host", "");
    if (h.length()) {
      strlcpy(saved[0].name, "Default", sizeof saved[0].name);
      strlcpy(saved[0].host, h.c_str(), sizeof saved[0].host);
      saved[0].port = prefs.getUShort("port", HOST_PORT);
      connCount = 1; saveConns();
    } else if (strcmp(HOST_ADDR, "192.168.1.50") != 0) {   // compile-time default, if you changed it
      strlcpy(saved[0].name, "Default", sizeof saved[0].name);
      strlcpy(saved[0].host, HOST_ADDR, sizeof saved[0].host);
      saved[0].port = HOST_PORT;
      connCount = 1; saveConns();
    }
  }

  // One-time built-in entry: www.moshix.tech:2300. Added once; if you delete it, it stays deleted.
  if (!prefs.getBool("seed_moshix", false)) {
    bool have = false;
    for (int i = 0; i < connCount; i++)
      if (!strcmp(saved[i].host, "www.moshix.tech") && saved[i].port == 2300) have = true;
    if (!have && connCount < MAXCONN) {
      strlcpy(saved[connCount].name, "Forum3270", sizeof saved[0].name);
      strlcpy(saved[connCount].host, "www.moshix.tech", sizeof saved[0].host);
      saved[connCount].port = 2300;
      connCount++;
      saveConns();
    }
    prefs.putBool("seed_moshix", true);
  }
}

static void saveWifiConfig() {
  prefs.putString("ssid", cfgSsid);
  prefs.putString("pass", cfgPass);
}

// ---------------------------------------------------------------------------
// Menu
// ---------------------------------------------------------------------------
enum { M_CONN, M_WIFI, M_SCAN, M_TEXT, M_CONNECTING, M_SCANNING, M_DELCONF };
enum { TG_PASS, TG_SSID, TG_CNAME, TG_CHOST, TG_CPORT };
constexpr int MAXSCAN = 24, SHOWSCAN = 16;

static uint8_t  mstate = M_CONN;
static bool     delMode = false;   // picking a connection to delete
static int      csel = 0, msel = 0, lsel = 0, editIdx = -1, delIdx = -1;
static char     mmsg[72] = "";
static char     scanSsid[MAXSCAN][33];
static int      scanRssi[MAXSCAN];
static bool     scanOpen[MAXSCAN];
static int      scanCount = 0;
static char     tbuf[72];
static int      tlen = 0, tmaxLen = 63;
static uint8_t  ttarget = TG_PASS;
static bool     tpass = false, tshow = false;
static const char* tprompt = "";
static char     pendSsid[33] = "", pendPass[65] = "";
static char     pendName[24] = "", pendHost[64] = "";
static uint16_t pendPort = 3270;
static uint32_t connStart = 0, lastMenuDraw = 0;
static uint32_t scanStart = 0;
static uint16_t scanDwell = 150;
static int      scanStage = 0;      // 0 = first scan, 1 = slower retry, 2 = after restarting the WiFi driver
static int      scanRaw = 0;

static void mline(int row, const char* s, Color fg = Color::White, Color bg = Color::Black) {
  char b[COLS + 1];
  snprintf(b, sizeof b, " %-*s", COLS - 1, s);
  canvas.setPenColor(fg);
  canvas.setBrushColor(bg);
  int y = VGA_Y0 + row * CELL_H;
  if (CELL_H > curFontH) canvas.fillRectangle(0, y, COLS * CELL_W - 1, y + CELL_H - 1);
  canvas.drawText(0, y + glyphOff, b);
}

// ---- WiFi scan (non-blocking) ----
static void scanFailed(const char* why) {
  Serial.printf("WiFi scan failed: %s (heap %u, largest block %u)\n", why,
                (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
  snprintf(mmsg, sizeof mmsg, "Scan failed: %s (free heap %uK)", why, (unsigned)(ESP.getFreeHeap() / 1024));
  WiFi.scanDelete();
  mstate = M_WIFI; menuDirty = true;
}

// Stop the radio completely and start it again: the same clean state the board has right after boot.
static void restartWifiDriver() {
  Serial.println("WiFi: restarting driver");
  WiFi.disconnect(true);
  delay(150);
  WiFi.mode(WIFI_OFF);
  delay(300);
  WiFi.mode(WIFI_STA);
  delay(400);
}

static void beginScan() {
  WiFi.mode(WIFI_STA);
  if (WiFi.status() != WL_CONNECTED && scanStage == 0) restartWifiDriver();   // start from a clean radio: a half-finished connect attempt aborts scans
  WiFi.scanDelete();
  Serial.printf("WiFi scan: starting (mode %d, status %d, dwell %u ms, free heap %u)\n",
                (int)WiFi.getMode(), (int)WiFi.status(), (unsigned)scanDwell, (unsigned)ESP.getFreeHeap());
  int r = WiFi.scanNetworks(true /*async*/, true /*show hidden*/, false /*active*/, scanDwell);
  if (r == WIFI_SCAN_FAILED) { scanFailed("could not start"); return; }
  scanStart = millis();
  mstate = M_SCANNING; menuDirty = true;
}

static void startScan() {
  scanStage = 0; scanDwell = 150;
  beginScan();
}

static void addScanEntry(const char* ssid, int rssi, bool open) {
  if (!ssid[0] || strlen(ssid) > 32) return;
  for (int j = 0; j < scanCount; j++)
    if (!strcmp(ssid, scanSsid[j])) {                  // same SSID on several APs: keep the strongest
      if (rssi > scanRssi[j]) { scanRssi[j] = rssi; scanOpen[j] = open; }
      return;
    }
  if (scanCount < MAXSCAN) {
    strlcpy(scanSsid[scanCount], ssid, sizeof scanSsid[0]);
    scanRssi[scanCount] = rssi; scanOpen[scanCount] = open; scanCount++;
  }
}

static void sortScan() {
  for (int i = 0; i < scanCount; i++)
    for (int j = i + 1; j < scanCount; j++)
      if (scanRssi[j] > scanRssi[i]) {
        char t[33]; strlcpy(t, scanSsid[i], sizeof t);
        strlcpy(scanSsid[i], scanSsid[j], sizeof scanSsid[0]); strlcpy(scanSsid[j], t, sizeof scanSsid[0]);
        int r = scanRssi[i]; scanRssi[i] = scanRssi[j]; scanRssi[j] = r;
        bool o = scanOpen[i]; scanOpen[i] = scanOpen[j]; scanOpen[j] = o;
      }
}

// The Arduino scan wrapper reported a failure: read the results straight from the ESP-IDF driver
// instead (and log the driver's own error codes, which tell us what really went wrong).
static bool rescueScan() {
  uint16_t cnt = 0;
  esp_err_t e1 = esp_wifi_scan_get_ap_num(&cnt);
  Serial.printf("rescue: esp_wifi_scan_get_ap_num -> %s, %u networks\n", esp_err_to_name(e1), (unsigned)cnt);
  if (e1 != ESP_OK || cnt == 0) return false;
  if (cnt > 40) cnt = 40;
  wifi_ap_record_t* r = (wifi_ap_record_t*)malloc(cnt * sizeof(wifi_ap_record_t));
  if (!r) { Serial.println("rescue: out of memory"); return false; }
  uint16_t m = cnt;
  esp_err_t e2 = esp_wifi_scan_get_ap_records(&m, r);
  Serial.printf("rescue: esp_wifi_scan_get_ap_records -> %s, %u records\n", esp_err_to_name(e2), (unsigned)m);
  if (e2 != ESP_OK) { free(r); return false; }
  scanCount = 0; scanRaw = m;
  for (int i = 0; i < (int)m; i++) {
    Serial.printf("  [%d] \"%s\" rssi %d ch %d\n", i, (const char*)r[i].ssid, (int)r[i].rssi, (int)r[i].primary);
    addScanEntry((const char*)r[i].ssid, r[i].rssi, r[i].authmode == WIFI_AUTH_OPEN);
  }
  free(r);
  sortScan();
  lsel = 0;
  mstate = M_SCAN; menuDirty = true;
  return scanCount > 0;
}

static void collectScan(int n) {
  Serial.printf("WiFi scan: %d networks\n", n);
  scanRaw = n;
  scanCount = 0;
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i);
    if (!s.length() || s.length() > 32) continue;
    int rssi = WiFi.RSSI(i);
    bool open = (WiFi.encryptionType(i) == WIFI_AUTH_OPEN);
    int dup = -1;
    for (int j = 0; j < scanCount; j++) if (s == scanSsid[j]) { dup = j; break; }
    if (dup >= 0) {
      if (rssi > scanRssi[dup]) { scanRssi[dup] = rssi; scanOpen[dup] = open; }
      continue;
    }
    if (scanCount < MAXSCAN) {
      strlcpy(scanSsid[scanCount], s.c_str(), sizeof scanSsid[0]);
      scanRssi[scanCount] = rssi; scanOpen[scanCount] = open; scanCount++;
    }
  }
  WiFi.scanDelete();
  for (int i = 0; i < scanCount; i++)
    for (int j = i + 1; j < scanCount; j++)
      if (scanRssi[j] > scanRssi[i]) {
        char t[33]; strlcpy(t, scanSsid[i], sizeof t);
        strlcpy(scanSsid[i], scanSsid[j], sizeof scanSsid[0]); strlcpy(scanSsid[j], t, sizeof scanSsid[0]);
        int r = scanRssi[i]; scanRssi[i] = scanRssi[j]; scanRssi[j] = r;
        bool o = scanOpen[i]; scanOpen[i] = scanOpen[j]; scanOpen[j] = o;
      }
  lsel = 0;
  mstate = M_SCAN; menuDirty = true;
}

// ---- text entry ----
static void startText(uint8_t target, const char* prompt, const char* initial, int maxLen, bool password) {
  ttarget = target; tprompt = prompt; tmaxLen = maxLen; tpass = password; tshow = false;
  strlcpy(tbuf, initial, sizeof tbuf);
  tlen = strlen(tbuf);
  mstate = M_TEXT;
}

static void beginEdit(int idx) {
  if (idx < 0 && connCount >= MAXCONN) {
    snprintf(mmsg, sizeof mmsg, "Connection list is full (max %d) - delete one first", MAXCONN);
    return;
  }
  editIdx = idx;
  if (idx >= 0) {
    strlcpy(pendName, saved[idx].name, sizeof pendName);
    strlcpy(pendHost, saved[idx].host, sizeof pendHost);
    pendPort = saved[idx].port;
  } else { pendName[0] = 0; pendHost[0] = 0; pendPort = 3270; }
  startText(TG_CNAME, "Connection name:", pendName, 20, false);
}

// ---- WiFi connect from the menu ----
static void startConnect() {
  client.stop(); sessionUp = false; sessionWanted = false;
  WiFi.disconnect();
  delay(100);
  WiFi.begin(pendSsid, pendPass[0] ? pendPass : nullptr);
  connStart = millis();
  mstate = M_CONNECTING;
}

// ---- open / close ----
static void openMenu() {
  menuMode = true; menuDirty = true;
  applyFont(true);
  mstate = M_CONN;
  int total = connCount + 8 + (sessionUp ? 2 : 0);
  if (csel >= total) csel = total - 1;
  if (csel < 0) csel = 0;
}

static void openWifiMenu() {
  menuMode = true; menuDirty = true;
  applyFont(true);
  mstate = M_WIFI; msel = 0;
}

static void closeMenu() {
  menuMode = false;
  mmsg[0] = 0;
  applyFont(false);
  canvas.setBrushColor(Color::Black); canvas.clear();
  invalidateRows();
  cursorOn = true;
  markAll();
}

static void connectTo(int idx) {
  if (!cfgSsid[0]) {
    snprintf(mmsg, sizeof mmsg, "Set up WiFi first");
    mstate = M_WIFI; msel = 0;
    return;
  }
  client.stop(); sessionUp = false;
  strlcpy(cfgHost, saved[idx].host, sizeof cfgHost);
  cfgPort = saved[idx].port;
  strlcpy(curConnName, saved[idx].name, sizeof curConnName);
  lastConn = idx;
  prefs.putChar("last", (int8_t)idx);
  sessionWanted = true;
  netLastTry = 0;
  char msg[120];
  snprintf(msg, sizeof msg, "Connecting to %s (%s:%u)...", curConnName, cfgHost, (unsigned)cfgPort);
  if (cfgRows != ROWS) setScreenRows(cfgRows);
  clearBuffer(); cur = 0; kbLocked = true; insertMode = false;
  putText(0, 0, msg);
  closeMenu();
}

// Connect to the last-used connection, or the first one in the list if none was used yet.
static bool autoConnect() {
  if (connCount <= 0 || !cfgSsid[0]) return false;
  int idx = (lastConn >= 0 && lastConn < connCount) ? lastConn : 0;
  connectTo(idx);
  return true;
}

static void disconnectSession() {
  client.stop();
  sessionUp = false; sessionWanted = false;
  snprintf(mmsg, sizeof mmsg, "Disconnected");
}

// ---- drawing ----
static void itemLabel(int i, char* out, size_t n) {
  if (i < connCount) { snprintf(out, n, "%-22s %s:%u", saved[i].name, saved[i].host, (unsigned)saved[i].port); return; }
  switch (i - connCount) {
    case 0:  snprintf(out, n, "[ Add connection ]"); break;
    case 1:  snprintf(out, n, "[ Delete connection ]"); break;
    case 2:  snprintf(out, n, "[ WiFi settings ]"); break;
    case 3:  snprintf(out, n, "[ Screen size: %d rows x 80 (%s) - Enter to change ]", cfgRows, cfgRows == 43 ? "3278-4" : cfgRows == 32 ? "3278-3" : "3278-2"); break;
    case 4:  snprintf(out, n, "[ Alarm: %s - Bell volume: %u%% - Enter/Left/Right ]", cfgAlarm ? "flash screen" : "bell", (unsigned)cfgBellVolume); break;
    case 5:  snprintf(out, n, "[ Key click: %s - Volume: %u%% - Enter/Left/Right ]", cfgKeyClick ? "on" : "off", (unsigned)cfgKeyClickVolume); break;
    case 6:  snprintf(out, n, "[ Click frequency: %u Hz - Enter/Left/Right ]", (unsigned)cfgKeyClickHz); break;
    case 7:  snprintf(out, n, "[ Click duration: %u ms - Enter/Left/Right ]", (unsigned)cfgKeyClickMs); break;
    case 8:  snprintf(out, n, "[ Resume session ]"); break;
    default: snprintf(out, n, "[ Disconnect session ]"); break;
  }
}

static void drawMenu() {
  menuDirty = false;
  const Color selFg = Color::Black, selBg = Color::BrightGreen;
  char b[110];
  canvas.setBrushColor(Color::Black); canvas.clear();
  mline(0, mstate == M_CONN || mstate == M_DELCONF ? "TN3270 - Connections" : "TN3270 - Setup",
        Color::BrightWhite, Color::Blue);

  bool wup = (WiFi.status() == WL_CONNECTED);

  switch (mstate) {
    case M_CONN: {
      if (delMode) {
        mline(2, "Select the connection to delete", Color::BrightYellow);
        for (int i = 0; i < connCount; i++) {
          itemLabel(i, b, sizeof b);
          bool sel = (i == csel);
          mline(6 + i, b, sel ? selFg : Color::White, sel ? selBg : Color::Black);
        }
        mline(22, "Up/Down: select   Enter: delete this one   Esc: cancel");
        break;
      }
      if (cfgSsid[0]) {
        snprintf(b, sizeof b, "WiFi    : %s  [%s]", cfgSsid, wup ? "connected" : "not connected");
        if (wup) { String ip = WiFi.localIP().toString(); size_t l = strlen(b); snprintf(b + l, sizeof b - l, "  IP %s", ip.c_str()); }
      } else snprintf(b, sizeof b, "WiFi    : not set up (choose WiFi settings)");
      mline(2, b, Color::BrightCyan);
      if (sessionUp) snprintf(b, sizeof b, "Session : %s (%s:%u)", curConnName, cfgHost, (unsigned)cfgPort);
      else           snprintf(b, sizeof b, "Session : none");
      mline(3, b, Color::BrightCyan);
      int total = connCount + 8 + (sessionUp ? 2 : 0);
      for (int i = 0; i < total; i++) {
        itemLabel(i, b, sizeof b);
        bool sel = (i == csel);
        Color fg = i < connCount ? Color::White : Color::BrightYellow;
        mline(4 + i, b, sel ? selFg : fg, sel ? selBg : Color::Black);
      }
      mline(22, "Up/Down select  Enter/Left/Right adjust  A:add E:edit D:delete W:WiFi Esc:resume");
      break;
    }
    case M_WIFI: {
      if (cfgSsid[0]) {
        snprintf(b, sizeof b, "WiFi : %s  [%s]", cfgSsid, wup ? "connected" : "not connected");
        mline(2, b, Color::BrightCyan);
      } else mline(2, "WiFi : not set up", Color::BrightCyan);
      if (wup) {
        String ip = WiFi.localIP().toString();
        snprintf(b, sizeof b, "IP   : %s   signal %d dBm", ip.c_str(), WiFi.RSSI());
        mline(3, b, Color::BrightCyan);
      }
      const char* it[3] = {"Scan for WiFi networks", "Forget saved WiFi network", "Back to connections"};
      for (int i = 0; i < 3; i++)
        mline(6 + i, it[i], i == msel ? selFg : Color::White, i == msel ? selBg : Color::Black);
      mline(22, "Up/Down: select   Enter: choose   Esc: back");
      break;
    }
    case M_SCAN: {
      int shown = min(scanCount, SHOWSCAN);
      mline(2, "Select a network   (R = rescan, Esc = back)", Color::BrightCyan);
      for (int i = 0; i < shown; i++) {
        snprintf(b, sizeof b, "%-34s %4d dBm  %s", scanSsid[i], scanRssi[i], scanOpen[i] ? "open" : "secured");
        mline(4 + i, b, i == lsel ? selFg : Color::White, i == lsel ? selBg : Color::Black);
      }
      mline(4 + shown, "<enter SSID manually (hidden network)>",
            lsel == shown ? selFg : Color::BrightYellow, lsel == shown ? selBg : Color::Black);
      if (!scanCount) {
        snprintf(b, sizeof b, "No networks found (driver reported %d, free heap %uK). Router on 2.4 GHz?", scanRaw, (unsigned)(ESP.getFreeHeap() / 1024));
        mline(3, b, Color::BrightRed);
      }
      mline(22, "Up/Down: select   Enter: choose   R: rescan   Esc: back");
      break;
    }
    case M_TEXT: {
      mline(2, tprompt, Color::BrightCyan);
      if (ttarget == TG_PASS) { snprintf(b, sizeof b, "Network: %s", pendSsid); mline(3, b, Color::BrightCyan); }
      if (ttarget == TG_CHOST || ttarget == TG_CPORT) { snprintf(b, sizeof b, "Name: %s", pendName); mline(3, b, Color::BrightCyan); }
      char disp[80]; int n = 0;
      for (int i = 0; i < tlen && n < 74; i++) disp[n++] = (tpass && !tshow) ? '*' : tbuf[i];
      disp[n++] = '_'; disp[n] = 0;
      snprintf(b, sizeof b, "> %s", disp);
      mline(5, b, Color::BrightGreen);
      mline(22, tpass ? "Enter: OK   Esc: back   F2: show/hide password" : "Enter: OK   Esc: cancel");
      break;
    }
    case M_SCANNING:
      snprintf(b, sizeof b, "Scanning for networks ... %us", (unsigned)((millis() - scanStart) / 1000));
      mline(3, b, Color::BrightYellow);
      mline(22, "Esc: cancel");
      break;
    case M_CONNECTING:
      snprintf(b, sizeof b, "Connecting to %s ... %us", pendSsid, (unsigned)((millis() - connStart) / 1000));
      mline(3, b, Color::BrightYellow);
      mline(22, "Esc: cancel");
      break;
    case M_DELCONF:
      if (delIdx >= 0 && delIdx < connCount) {
        snprintf(b, sizeof b, "Delete '%s' (%s:%u)?", saved[delIdx].name, saved[delIdx].host, (unsigned)saved[delIdx].port);
        mline(3, b, Color::BrightYellow);
      }
      mline(5, "Press Y to delete, any other key to cancel.");
      break;
  }
  if (mmsg[0]) mline(23, mmsg, Color::BrightYellow);
  snprintf(b, sizeof b, "%*s", 56, "ESP3270 by Centar - Version 1.12"); // centred credit and version
  mline(24, b, Color::Cyan);
}

// ---- text entry finished ----
static void finishText() {
  switch (ttarget) {
    case TG_PASS:
      strlcpy(pendPass, tbuf, sizeof pendPass);
      startConnect();
      break;
    case TG_SSID:
      if (!tlen) return;
      strlcpy(pendSsid, tbuf, sizeof pendSsid);
      startText(TG_PASS, "Password (leave empty for an open network):", "", 63, true);
      break;
    case TG_CNAME:
      if (!tlen) return;
      strlcpy(pendName, tbuf, sizeof pendName);
      startText(TG_CHOST, "Host (hostname or IP address):", pendHost, 63, false);
      break;
    case TG_CHOST: {
      if (!tlen) return;
      strlcpy(pendHost, tbuf, sizeof pendHost);
      char pb[8]; snprintf(pb, sizeof pb, "%u", (unsigned)pendPort);
      startText(TG_CPORT, "Port (1-65535, usually 3270):", pb, 5, false);
      break;
    }
    case TG_CPORT: {
      int v = atoi(tbuf);
      if (v < 1 || v > 65535) { snprintf(mmsg, sizeof mmsg, "Invalid port number"); return; }
      SavedConn* c;
      if (editIdx >= 0) c = &saved[editIdx];
      else { c = &saved[connCount++]; csel = connCount - 1; }
      strlcpy(c->name, pendName, sizeof c->name);
      strlcpy(c->host, pendHost, sizeof c->host);
      c->port = v;
      saveConns();
      snprintf(mmsg, sizeof mmsg, "Saved %s", c->name);
      mstate = M_CONN;
      break;
    }
  }
}

// ---- keys ----
static void menuKey(const VirtualKeyItem& k) {
  menuDirty = true;
  if (mstate != M_CONNECTING) mmsg[0] = 0;
  bool enter = (k.vk == VK_RETURN || k.vk == VK_KP_ENTER);
  bool hot = (KALT(k) && k.vk == VK_F12);

  switch (mstate) {
    case M_CONN: {
      if (delMode) {
        if (k.vk == VK_ESCAPE || hot) delMode = false;
        else if (k.vk == VK_UP) csel = (csel + connCount - 1) % connCount;
        else if (k.vk == VK_DOWN) csel = (csel + 1) % connCount;
        else if (enter) { delIdx = csel; delMode = false; mstate = M_DELCONF; }
        break;
      }
      int total = connCount + 8 + (sessionUp ? 2 : 0);
      if (csel >= total) csel = total - 1;
      if (k.vk == VK_ESCAPE || hot) { if (sessionUp) closeMenu(); return; }
      if (csel == connCount + 4 && (k.vk == VK_LEFT || k.vk == VK_RIGHT)) {
        adjustVolumePercent(cfgBellVolume, k.vk == VK_RIGHT ? 1 : -1);
        prefs.putUChar("bellv", cfgBellVolume);
        startChime();  // audition the new bell level immediately
        snprintf(mmsg, sizeof mmsg, "Bell volume: %u%%", (unsigned)cfgBellVolume);
      }
      else if (csel == connCount + 5 && (k.vk == VK_LEFT || k.vk == VK_RIGHT)) {
        adjustVolumePercent(cfgKeyClickVolume, k.vk == VK_RIGHT ? 1 : -1);
        prefs.putUChar("kcv", cfgKeyClickVolume);
        previewKeyClick();
        snprintf(mmsg, sizeof mmsg, "Key click volume: %u%%", (unsigned)cfgKeyClickVolume);
      }
      else if (csel == connCount + 6 && (k.vk == VK_LEFT || k.vk == VK_RIGHT)) {
        if (k.vk == VK_LEFT) cfgKeyClickHz = (cfgKeyClickHz <= 100) ? 2000 : (uint16_t)(cfgKeyClickHz - 50);
        else cfgKeyClickHz = (cfgKeyClickHz >= 2000) ? 100 : (uint16_t)(cfgKeyClickHz + 50);
        prefs.putUShort("kcfreq", cfgKeyClickHz);
        previewKeyClick();
        snprintf(mmsg, sizeof mmsg, "Key click frequency: %u Hz", (unsigned)cfgKeyClickHz);
      }
      else if (csel == connCount + 7 && (k.vk == VK_LEFT || k.vk == VK_RIGHT)) {
        if (k.vk == VK_LEFT) cfgKeyClickMs = (cfgKeyClickMs <= 2) ? 20 : (uint8_t)(cfgKeyClickMs - 1);
        else cfgKeyClickMs = (cfgKeyClickMs >= 20) ? 2 : (uint8_t)(cfgKeyClickMs + 1);
        prefs.putUChar("kcdur", cfgKeyClickMs);
        previewKeyClick();
        snprintf(mmsg, sizeof mmsg, "Key click duration: %u ms", (unsigned)cfgKeyClickMs);
      }
      else if (k.vk == VK_UP) csel = (csel + total - 1) % total;
      else if (k.vk == VK_DOWN) csel = (csel + 1) % total;
      else if (k.ASCII == 'a' || k.ASCII == 'A') beginEdit(-1);
      else if ((k.ASCII == 'e' || k.ASCII == 'E') && csel < connCount) beginEdit(csel);
      else if ((k.vk == VK_DELETE || k.ASCII == 'd' || k.ASCII == 'D') && csel < connCount) { delIdx = csel; mstate = M_DELCONF; }
      else if (k.ASCII == 'w' || k.ASCII == 'W') { mstate = M_WIFI; msel = 0; }
      else if (enter) {
        if (csel < connCount) { connectTo(csel); return; }
        switch (csel - connCount) {
          case 0: beginEdit(-1); break;
          case 1:
            if (connCount == 0) snprintf(mmsg, sizeof mmsg, "No connections to delete");
            else { delMode = true; csel = 0; }
            break;
          case 2: mstate = M_WIFI; msel = 0; break;
          case 3:
            cfgRows = (cfgRows == 24) ? 32 : (cfgRows == 32) ? 43 : 24;
            prefs.putUChar("rows", (uint8_t)cfgRows);
            snprintf(mmsg, sizeof mmsg, "Screen size takes effect with the next connection");
            break;
          case 4:
            cfgAlarm = cfgAlarm ? 0 : 1;
            prefs.putUChar("alarm", (uint8_t)cfgAlarm);
            if (cfgAlarm == 0) startChime();                 // let the user hear the bell
            snprintf(mmsg, sizeof mmsg, cfgAlarm ? "Alarm: the screen will flash" : "Alarm: bell on");
            break;
          case 5:
            cfgKeyClick = !cfgKeyClick;
            prefs.putBool("keyclick", cfgKeyClick);
            snprintf(mmsg, sizeof mmsg, "Key click %s", cfgKeyClick ? "on" : "off");
            break;
          case 6:
            cfgKeyClickHz = (cfgKeyClickHz >= 2000) ? 100 : (uint16_t)(cfgKeyClickHz + 50);
            prefs.putUShort("kcfreq", cfgKeyClickHz);
            snprintf(mmsg, sizeof mmsg, "Key click frequency: %u Hz", (unsigned)cfgKeyClickHz);
            break;
          case 7:
            cfgKeyClickMs = (cfgKeyClickMs >= 20) ? 2 : (uint8_t)(cfgKeyClickMs + 1);
            prefs.putUChar("kcdur", cfgKeyClickMs);
            snprintf(mmsg, sizeof mmsg, "Key click duration: %u ms", (unsigned)cfgKeyClickMs);
            break;
          case 8: closeMenu(); return;
          case 9: disconnectSession(); break;
        }
      }
      break;
    }

    case M_WIFI:
      if (k.vk == VK_ESCAPE || hot) mstate = M_CONN;
      else if (k.vk == VK_UP) msel = (msel + 2) % 3;
      else if (k.vk == VK_DOWN) msel = (msel + 1) % 3;
      else if (enter) {
        switch (msel) {
          case 0: startScan(); break;
          case 1:
            cfgSsid[0] = 0; cfgPass[0] = 0;
            prefs.remove("ssid"); prefs.remove("pass");
            client.stop(); sessionUp = false; sessionWanted = false;
            WiFi.disconnect();
            snprintf(mmsg, sizeof mmsg, "Saved WiFi network forgotten");
            break;
          case 2: mstate = M_CONN; break;
        }
      }
      break;

    case M_SCAN: {
      int shown = min(scanCount, SHOWSCAN), total = shown + 1;
      if (k.vk == VK_ESCAPE) mstate = M_WIFI;
      else if (k.vk == VK_UP) lsel = (lsel + total - 1) % total;
      else if (k.vk == VK_DOWN) lsel = (lsel + 1) % total;
      else if (k.ASCII == 'r' || k.ASCII == 'R') startScan();
      else if (enter) {
        if (lsel >= shown) startText(TG_SSID, "Network name (SSID):", "", 32, false);
        else {
          strlcpy(pendSsid, scanSsid[lsel], sizeof pendSsid);
          if (scanOpen[lsel]) { pendPass[0] = 0; startConnect(); }
          else startText(TG_PASS, "Password:", "", 63, true);
        }
      }
      break;
    }

    case M_TEXT:
      if (k.vk == VK_ESCAPE) mstate = (ttarget == TG_PASS || ttarget == TG_SSID) ? M_SCAN : M_CONN;
      else if (enter) finishText();
      else if (k.vk == VK_BACKSPACE) { if (tlen) tbuf[--tlen] = 0; }
      else if (k.vk == VK_F2 && tpass) tshow = !tshow;
      else if (!k.CTRL && !KALT(k) && k.ASCII >= 0x20 && k.ASCII < 0x7F && tlen < tmaxLen) {
        if (ttarget == TG_CPORT && (k.ASCII < '0' || k.ASCII > '9')) break;
        tbuf[tlen++] = k.ASCII; tbuf[tlen] = 0;
      }
      break;

    case M_SCANNING:
      if (k.vk == VK_ESCAPE) { WiFi.scanDelete(); mstate = M_WIFI; }
      break;

    case M_CONNECTING:
      if (k.vk == VK_ESCAPE) {
        WiFi.disconnect(); netLastTry = 0;
        mstate = M_WIFI; snprintf(mmsg, sizeof mmsg, "Cancelled");
      }
      break;

    case M_DELCONF:
      if (k.ASCII == 'y' || k.ASCII == 'Y') {
        if (delIdx >= 0 && delIdx < connCount) {
          for (int i = delIdx; i < connCount - 1; i++) saved[i] = saved[i + 1];
          connCount--;
          saveConns();
          if (lastConn == delIdx) lastConn = -1; else if (lastConn > delIdx) lastConn--;
          prefs.putChar("last", (int8_t)lastConn);
          snprintf(mmsg, sizeof mmsg, "Deleted");
        }
        mstate = M_CONN;
      } else if (k.vk == VK_ESCAPE || enter || (k.ASCII >= 0x20 && k.ASCII < 0x7F)) {
        mstate = M_CONN;
      }
      break;
  }
}

static void menuTick() {
  static uint32_t lastSig = 0;
  if (mstate == M_CONN || mstate == M_WIFI) {         // redraw when WiFi/session state changes
    uint32_t sig = (uint32_t)WiFi.status() | (sessionUp ? 0x100 : 0);
    if (sig != lastSig) { lastSig = sig; menuDirty = true; }
  }
  if (mstate == M_SCANNING) {
    int n = WiFi.scanComplete();
    bool rescued = false;
    if (n == WIFI_SCAN_FAILED) {
      Serial.printf("WiFi scan: Arduino reports failure after %lu ms, trying to read the results from the driver\n",
                    (unsigned long)(millis() - scanStart));
      rescued = rescueScan();
    }
    if (rescued) {
      // list was built straight from the driver's results
    } else if ((n == 0 || n == WIFI_SCAN_FAILED) && scanStage < 2) {   // nothing found / driver error: restart the radio and retry
      Serial.printf("WiFi scan: result %d at stage %d, restarting the WiFi driver\n", n, scanStage);
      scanStage++;
      scanDwell = 300;
      restartWifiDriver();
      beginScan();
    }
    else if (n >= 0) collectScan(n);
    else if (n == WIFI_SCAN_FAILED) scanFailed("driver error");
    else if (millis() - scanStart > 20000) scanFailed("timed out");
    else if (millis() - lastMenuDraw > 500) menuDirty = true;
  }
  if (mstate == M_CONNECTING) {
    wl_status_t st = WiFi.status();
    uint32_t el = millis() - connStart;
    if (st == WL_CONNECTED) {
      strlcpy(cfgSsid, pendSsid, sizeof cfgSsid);
      strlcpy(cfgPass, pendPass, sizeof cfgPass);
      saveWifiConfig();
      snprintf(mmsg, sizeof mmsg, "Connected to %s - add a connection (press A)", cfgSsid);
      mstate = M_CONN; menuDirty = true;
      if (connCount > 0) autoConnect();   // WiFi is set up: go straight to the last-used (or first) connection
    } else if (el > 20000 || (el > 2500 && (st == WL_CONNECT_FAILED || st == WL_NO_SSID_AVAIL))) {
      WiFi.disconnect(); netLastTry = 0;
      if (pendPass[0]) startText(TG_PASS, "Password:", pendPass, 63, true);
      else mstate = M_SCAN;
      snprintf(mmsg, sizeof mmsg, "Could not connect - check the password and signal");
      menuDirty = true;
    } else if (millis() - lastMenuDraw > 500) menuDirty = true;
  }
  if (menuMode && menuDirty) { lastMenuDraw = millis(); drawMenu(); }
}

// ---------------------------------------------------------------------------
// Network service
// ---------------------------------------------------------------------------
static void wifiService() {
  if (!cfgSsid[0] || WiFi.status() == WL_CONNECTED) return;
  if (netLastTry == 0 || millis() - netLastTry > 10000) {
    netLastTry = millis();
    WiFi.disconnect();
    WiFi.begin(cfgSsid, cfgPass[0] ? cfgPass : nullptr);
  }
}

static void hostService() {
  if (!sessionWanted) { openMenu(); return; }

  static uint32_t wifiWaitStart = 0;
  if (WiFi.status() != WL_CONNECTED) {
    if (!wifiWaitStart) wifiWaitStart = millis();
    if (millis() - wifiWaitStart > 30000) {          // WiFi didn't come up: back to the menu
      wifiWaitStart = 0;
      sessionWanted = false;
      snprintf(mmsg, sizeof mmsg, "WiFi did not connect - check WiFi settings");
      openMenu();
      return;
    }
    if (connStatus[0] != 'W') setStatus("WIFI...");
    wifiService();
    return;
  }
  wifiWaitStart = 0;

  if (!sessionUp) {
    setStatus("CONNECTING"); render();
    Serial.printf("net: connecting to %s:%u (wifi ip %s)\n", cfgHost, (unsigned)cfgPort, WiFi.localIP().toString().c_str());
    if (client.connect(cfgHost, cfgPort, 5000)) {
      client.setNoDelay(true);
      sessionUp = true;
      onConnected();
    } else {
      Serial.println("net: connect failed");
      sessionWanted = false;
      snprintf(mmsg, sizeof mmsg, "Could not connect to %s (%s:%u)", curConnName, cfgHost, (unsigned)cfgPort);
      setStatus("OFFLINE");
      openMenu();
    }
    return;
  }

  if (!client.connected()) {            // closed by the host (logoff, reset, ...)
    Serial.printf("net: connection closed by host after %lu ms (received %lu bytes)\n",
                  (unsigned long)(millis() - netConnAt), (unsigned long)netRx);
    client.stop();
    sessionUp = false; sessionWanted = false;
    snprintf(mmsg, sizeof mmsg, "Connection to %s closed by host", curConnName);
    setStatus("OFFLINE");
    kbLocked = true;
    openMenu();
    return;
  }

  uint8_t buf[512];
  int avail;
  while ((avail = client.available()) > 0) {
    int n = client.read(buf, avail > (int)sizeof buf ? sizeof buf : avail);
    if (n <= 0) break;
    netRx += n;
    for (int i = 0; i < n; i++) telnetByte(buf[i]);
  }
  // Some servers wait for the client to speak first: if the host is silent, offer TERMINAL-TYPE.
  if (!netProbed && netRx == 0 && millis() - netConnAt > 2000) {
    netProbed = true;
    Serial.println("net: host silent for 2 s, sending WILL TERMINAL-TYPE");
    locOn[1] = true;
    txIAC(T_WILL, O_TTYPE);
  }
}

// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n=== hercules_tn3270 version 1.12 build 46 ===");
  Serial.printf("reset reason: %d\n", (int)esp_reset_reason());
  initXlat();
  prefs.begin("tn3270", false);
  loadConfig();

  Serial.printf("PSRAM: %u bytes, free heap: %u\n", (unsigned)ESP.getPsramSize(), (unsigned)ESP.getFreeHeap());

  Serial.printf("before VGA: heap=%u, internal=%u, DMA free=%u, DMA largest=%u bytes\n",
                (unsigned)ESP.getFreeHeap(),
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
                (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));
  Serial.println("starting VGA...");
  // Reduce FabGL drawing-primitive queue before begin(). The default is 1024;
  // 128 entries use less internal RAM while remaining ample for this terminal,
  // which redraws changed rows rather than continuously streaming primitives.
  fabgl::BitmappedDisplayController::queueSize = 128;
  Serial.printf("FabGL drawing queue: %d entries\n", fabgl::BitmappedDisplayController::queueSize);
  display.begin();
  display.setResolution(VGA_MODE, VGA_VIEW_W, VGA_VIEW_H);
  // FabGL VGA8 uses the 3-bit VGA index order B,G,R:
  // 0 black, 1 blue, 2 green, 3 cyan, 4 red, 5 magenta, 6 yellow, 7 white.
  // Set the palette AFTER setResolution, which initializes the controller palette.
  // Normal and bright variants share each entry because VGA8 has only eight colours.
  display.setPaletteItem(0, RGB888(0,   0,   0));   // black
  display.setPaletteItem(1, RGB888(0,   0,   255)); // blue
  display.setPaletteItem(2, RGB888(0,   255, 0));   // green
  display.setPaletteItem(3, RGB888(0,   255, 255)); // cyan
  display.setPaletteItem(4, RGB888(255, 0,   0));   // red
  display.setPaletteItem(5, RGB888(255, 0,   255)); // magenta
  display.setPaletteItem(6, RGB888(255, 255, 0));   // yellow
  display.setPaletteItem(7, RGB888(255, 255, 255)); // white
  // Rebuild FabGL's RGB-to-palette lookup after changing the palette. Without
  // this, colours such as yellow can still be assigned using the old defaults.
  display.rebuildColorLookup();
  canvas.setBrushColor(Color::Black);
  canvas.clear();
  {
    int vw = display.getViewPortWidth(), vh = display.getViewPortHeight();
    Serial.printf("viewport %dx%d (requested %dx%d)\n", vw, vh, VGA_VIEW_W, VGA_VIEW_H);
    Serial.printf("after VGA: heap=%u, internal=%u, DMA free=%u, DMA largest=%u bytes\n",
                  (unsigned)ESP.getFreeHeap(),
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
                  (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));
    vpH = vh;
    usableH = (vh < USABLE_LINES) ? vh : USABLE_LINES;
    setScreenRows(cfgRows);      // picks the fonts for the saved screen size
    applyFont(true);
    Serial.printf("screen %d rows: terminal font %d px in %d px rows, menu font %d px in %d px rows, top margin %d, usable %d lines\n",
                  ROWS, termFontH, termPitch, menuFontH, menuPitch, vgaY0, usableH);
  }
  canvas.setGlyphOptions(GlyphOptions().FillBackground(true));

  soundGenerator.attach(&sineWave);          // dedicated bell channel
  soundGenerator.attach(&keyClickWave);      // dedicated key-click channel
  sineWave.enable(false);
  keyClickWave.enable(false);
  // Keep the DAC/I2S stream running. Muting is done by enabling/disabling
  // the individual waveform channels, avoiding repeated output restarts.
  soundGenerator.play(true);
  Serial.println("VGA ok, starting keyboard...");
  ps2.begin(PS2Preset::KeyboardPort0, KbdMode::CreateVirtualKeysQueue);

  // Initialize WiFi after VGA, audio and keyboard have allocated their resources.
  Serial.printf("before WiFi: heap=%u, DMA free=%u, DMA largest=%u bytes\n",
                (unsigned)ESP.getFreeHeap(),
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
                (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));
  Serial.println("starting WiFi...");
  WiFi.persistent(false);
  WiFi.setAutoReconnect(false);
  bool wifiStarted = WiFi.mode(WIFI_STA);
  Serial.printf("WiFi STA init: %s\n", wifiStarted ? "ok" : "FAILED");
  Serial.printf("after WiFi: heap=%u, DMA free=%u, DMA largest=%u bytes\n",
                (unsigned)ESP.getFreeHeap(),
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
                (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));

  clearBuffer();
  putText(0, 0, "ESP32 TN3270 terminal (IBM-3278-2)");
  markAll();

  esp_reset_reason_t rr = esp_reset_reason();
  bool crashed = (rr == ESP_RST_PANIC || rr == ESP_RST_INT_WDT || rr == ESP_RST_TASK_WDT || rr == ESP_RST_WDT);
  if (!cfgSsid[0]) {                       // first run: set up WiFi
    openWifiMenu();
    snprintf(mmsg, sizeof mmsg, "No WiFi saved - scan and pick your network");
  } else if (crashed) {                    // last run crashed: don't auto-connect
    openMenu();
    snprintf(mmsg, sizeof mmsg, "Restarted after a crash - pick a connection");
  } else if (!autoConnect()) {             // normally: straight to the last-used (or first) connection
    openMenu();
  }
  Serial.println("setup done");
}

void loop() {
  alarmService();
  VirtualKeyItem item;
  while (ps2.keyboard()->getNextVirtualKey(&item, 0)) handleKey(item);

  if (menuMode) {
    if (mstate == M_CONN || mstate == M_DELCONF) wifiService();   // retry WiFi only on the connection screens (never while scanning / typing a password)
    menuTick();
    delay(2);
    return;
  }

  hostService();

  static uint32_t lastBlink = 0;
  if (millis() - lastBlink > 530) {
    lastBlink = millis();
    cursorOn = !cursorOn;
    touch(cur);
  }
  render();
}

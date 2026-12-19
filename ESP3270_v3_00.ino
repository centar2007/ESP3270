/*
 * ESP3270 by Centar - Version 3.00 (Build 170)
 *
 * RELEASE NOTES
 *   Public release 3.00 is the hardware-confirmed development build 165
 *   (previously labelled 5.0.0). Release presentation and documentation
 *   have changed; the startup splash is removed. Protocol engines, RAM
 *   policy, saved data and backup format are unchanged. The previous source
 *   retains the detailed development
 *   history. Build 167 adds an internet-synchronized local clock, a saved
 *   time zone, terminal status-line time and a moving digital clock saver.
 *   It starts from splash-free build 165 (not the experimental build 166).
 *   Build 168 adds a saved 12/24-hour clock format for both terminal types
 *   and the digital clock screen saver, with 24-hour time as the default.
 *   Build 169 displays seconds in both terminal status lines and moves
 *   the clock saver continuously using the moving-text animation.
 *   Build 170 selects Digital clock as the default screen saver style;
 *   previously saved selections are retained.
 *   This header and the Version 3.00 User Guide cover Build 170.
 *   Earlier saved configuration records are compatible.
 *
 * OVERVIEW
 *   A stand-alone TN3270 and SSH terminal for ESP32 VGA boards using FabGL.
 *   640x480 VGA, PS/2 keyboard, optional audio, WiFi networking.
 *   TN3270 supports direct TCP and TLS; SSH provides an interactive ANSI/xterm
 *   shell. Two numbered session slots support any combination of transports,
 *   subject to actual internal RAM/PSRAM and server compatibility.
 *
 * HARDWARE AND BUILD
 *   - TTGO VGA32 v1.2 / v1.4 (both tested in earlier development releases);
 *     v1.4 with working PSRAM (4 MB recommended) is the recommended target.
 *     On v1.2 without usable PSRAM, this full-resolution release has not
 *     been validated and may reboot at WiFi startup. Encrypted and
 *     multi-session operation requires sufficient internal RAM and PSRAM.
 *     Full VGA is never reduced for TLS.
 *   - VGA monitor (640x480 at 60 Hz), PS/2 keyboard in keyboard port 0,
 *     optional speaker/headphones on the board's audio jack.
 *   - Arduino IDE: ESP32 Dev Module; ESP32 board package 2.0.17; PSRAM
 *     Enabled on boards with PSRAM. Use the proven flash/partition settings
 *     for your board. Keep Erase All Flash Before Sketch Upload disabled
 *     when updating existing configurations.
 *   - FabGL 1.0.9; keep FABGLIB_MINFREELARGESTBLOCK at its stock 40000.
 *     No manual library edits needed. Queue: 96 entries with PSRAM, otherwise 128.
 *   - LibSSH-ESP32 (Ewan Parker), tested library baseline 5.10.0:
 *     https://github.com/ewpa/LibSSH-ESP32
 *     ESP3270_ENABLE_SSH=0 makes a build without the SSH library.
 *     Non-fatal warnings in LibSSH-ESP32 libssh_esp32_compat.c (discarded
 *     const qualifiers) and scp.c (deprecated SCP APIs) may appear. If
 *     Verify succeeds, no library changes or warning suppression are needed.
 *   - Upload: if esptool reports that COMx does not exist, compilation has
 *     finished but the selected USB serial port is unavailable. Reconnect
 *     the board, check Device Manager, select the current Tools > Port,
 *     and retry. Try another USB data cable if no port appears.
 *   - Serial Monitor 115200 baud. Basic connection/error logs enabled by
 *     default; ESP3270_SERIAL_DEBUG=0 disables those logs. Optional SSH and
 *     protocol trace flags default OFF. USB backup works even without logs.
 *
 * STARTUP AND WIFI
 *   No startup splash: the screen remains blank during initialization,
 *   then opens the connection manager (WiFi settings on first run).
 *   Scan and select 2.4 GHz WiFi, or enter
 *   a hidden SSID manually; F2 toggles password visibility during entry.
 *   Saved WiFi is used on subsequent boots. Auto-connect is opt-in per
 *   profile, OFF for supplied profiles, maximum two enabled. After crash
 *   or a successful backup restore, select hosts manually on the first boot.
 *   If WiFi drops, the affected sessions close; WiFi retries at 15/30/60 s
 *   intervals. Optional WiFi recovery (default OFF) reconnects affected
 *   slots once after stable WiFi. Input cancels queued recovery; host logoff,
 *   manual disconnect, RAM guards or auth/pin failures do not cause retries.
 *   Screen saver pauses recovery. Disconnect both sessions to change WiFi.
 *
 * CONNECTION MANAGER (Alt+F12)
 *   Up/Down selects slots, profiles and menu actions. Enter on an online slot
 *   resumes it; Enter on an offline recalled slot reconnects its matching
 *   saved profile. Backspace disconnects selected slot, not its profile.
 *   Enter on a saved profile opens a fresh connection in a free slot,
 *   including the same profile twice. Alt+Tab switches live terminals;
 *   Esc in the manager resumes the last terminal. Terminal Esc is sent to
 *   the host (3270 CLEAR, SSH Escape). No Alt+Fn session shortcuts.
 *   Up to 12 TCP/TLS profiles and four SSH profiles. Slots remember their
 *   last successful endpoint across reboot. An edited/deleted profile
 *   must be selected from the saved list before it can be recalled.
 *   Built-in profiles (fresh config; both Auto-connect/Auto-login OFF):
 *     1. Forum3270, www.moshix.tech:2023, TLS
 *     2. Forum3270, www.moshix.tech:2300, TCP
 *   Saved profile shortcuts: E edit; U Auto-connect; L Auto-login;
 *   R forget SSH host key. W opens protected WiFi settings. F1 opens local
 *   Help from the manager. Settings contains Add and Delete connection.
 *   System Information: overview and per-slot status pages (Left/Right);
 *   includes WiFi, RAM, reset reason, display, endpoint and last-close reason.
 *
 * LOGIN AND TRANSPORT SECURITY
 *   Auto-connect opens the transport; Auto-login is independently configured
 *   with L on a saved profile. SSH prompts for username then masked password
 *   unless Auto-login is enabled. No public-key or keyboard-interactive/MFA
 *   login. TN3270 Auto-login supports two formatted-screen methods:
 *     1. Username TAB Password ENTER
 *     2. Username ENTER Password ENTER
 *   Select method, enter credentials, confirm Y; D disables and removes
 *   saved credentials. Login requires the expected focused input and hidden
 *   password field; user input cancels replay. Older saved learned logins
 *   remain compatible; no new learning mode. Changing the profile identity
 *   removes the previous saved login. Credentials are saved without firmware
 *   encryption in NVS; physical flash access can expose them.
 *   TCP is plaintext. TLS uses direct TLS (not STARTTLS) and SHA-256 leaf
 *   certificate pinning; SSH uses SHA-256 host-key pinning. First use accepts
 *   and stores the presented identity automatically (TOFU); no independent
 *   verification/CA validation. Later mismatch is refused; no plaintext
 *   downgrade. Verify an expected server change independently before
 *   clearing a pin: TLS E/edit, retain endpoint, select TLS, R then Y;
 *   SSH select saved profile, R then Y. Clearing a pin affects all sessions
 *   to that endpoint on subsequent connections.
 *
 * SETTINGS
 *   Screen size: 24/32/43 rows x 80; default 32; applies to next connection.
 *   Display font: IBM 3483 (default), IBM 3472, FabGL Standard.
 *   Theme: IBM color (default), green, amber-style yellow, white.
 *   Themes affect local menus and 3270, not SSH ANSI colors.
 *   Alarm: bell (default) or screen flash. Left/Right adjusts volume 0-100%.
 *   Key click ON, 450 Hz, 6 ms, 100% by default. Adjust click frequency
 *   100-2000 Hz in 50 Hz steps; duration 2-20 ms in 1 ms steps. Left/Right
 *   previews audio adjustments. Settings persist; heed SAVE FAILED warnings.
 *   Clock time zone: cycle saved presets with Enter or Left/Right. Default
 *   GMT (UTC, no daylight saving); Newfoundland is a selectable option with
 *   daylight saving. The clock synchronizes in the
 *   background with pool.ntp.org / time.nist.gov after WiFi connects.
 *   Clock format: Enter or Left/Right toggles 24-hour (default) and 12-hour
 *   (AM/PM) display. Both terminal status lines and clock saver use it.
 *   Terminal status lines show HH:MM:SS (plus AM/PM in 12-hour mode),
 *   or dashes until time is available.
 *   Once set, local time continues during a temporary network outage.
 *   If dashes persist, check WiFi and access to the internet time servers.
 *   Long hostnames may be shortened to fit seconds/AM-PM on the status
 *   line; the port remains visible.
 *   Screen saver: OFF, 10-minute timeout, Digital clock by default. Set idle
 *   hours/minutes (1 min to 23h59m); choose Blank, Moving text, Matrix rain
 *   or Digital clock (HH:MM:SS, optional AM/PM, continuously bounces).
 *   The new default style applies when no prior style is saved; existing
 *   timeout, enabled state, and chosen style remain unchanged.
 *   Moving text defaults to ESP3270, up to 32 printable ASCII characters;
 *   clear text to restore default. Preview available. A key wakes without
 *   being sent to host; optional independent password gates wake.
 *   Admin password: OFF by default; 8-64 characters, enter twice. Locks
 *   Settings, WiFi and E/U/L/R actions. Unlock Settings then Esc to manager
 *   to authorize edits. Reset Security appears only when enabled and unlocked;
 *   relocks without changing records or sessions. Reboot also relocks;
 *   saver does not change admin access. Saver password works independently.
 *   Current password required to change/disable either. Salted PBKDF2-HMAC-
 *   SHA256 (64-round fast local UI verifier; not strong offline protection).
 *   No master/reset password. If forgotten, erase all flash and reflash:
 *   deletes all local data, credentials, preferences and pins.
 *
 * CONFIGURATION BACKUP (Settings > Configuration backup)
 *   Disconnect both sessions first. Save/restore one local snapshot, or
 *   export/import via USB Serial Monitor at 115200. Save the entire single
 *   ESP3270CFG1: line; import with Newline, then press Y on VGA to confirm.
 *   Restore validates checksum and records, journals the changes and reboots.
 *   First restored boot is manual; Auto-connect resumes on subsequent boot.
 *   Local snapshot does not survive full flash erase. Includes profiles,
 *   startup preferences, recovery, screen, font, theme, audio and saver
 *   options/text. Excludes WiFi, passwords, logins, server trust records and
 *   slot history. The separately saved clock time zone and format are not in CFG1.
 *   Existing sensitive records are not overwritten. A failed
 *   restore or unavailable config storage blocks connections; Enter retries
 *   by rebooting. Preserve the portable backup before any flash erase.
 *
 * 3270 KEYBOARD
 *   Enter / Right Ctrl / KP Enter = ENTER; Left Ctrl = RESET/unlock.
 *   Esc = CLEAR; F1-F12 = PF1-PF12; Shift+F1-F12 = PF13-PF24.
 *   PgUp/PgDn = PF7/PF8; Shift+PgUp/PgDn = PF19/PF20.
 *   Alt+1/2/3 = PA1/PA2/PA3; Tab/Shift+Tab = next/previous input field.
 *   Home = first input field; End = Erase EOF; Insert = INS toggle;
 *   Backspace/Delete = delete left/at cursor; arrows move cursor.
 *
 * PROTOCOL AND DISPLAY LIMITATIONS
 *   3270 models IBM-3278-2-E (24x80), -3-E (32x80), -4-E (43x80).
 *   TN3270 Telnet TERMINAL-TYPE, BINARY and EOR, not TN3270E negotiation.
 *   Standard formatted screen commands, structured-field queries, color,
 *   reverse video and underscore; non-display fields hide text. No APL,
 *   full graphics, partitions, light pen or printing; no host blink effect.
 *   Some hosts always present 24 rows. Status shows endpoint, lock, INS,
 *   errors and cursor position. SSH requests TERM=xterm with selected rows,
 *   supports ANSI colors, scrolling, alternate screen and ordinary shell
 *   keys; eight VGA colors approximate extended SGR colors. No full Unicode,
 *   full xterm, scrollback or graphics. ECDH P-256 with ECDSA P-256 or RSA
 *   SHA-2 host key signatures; incompatible SSH servers may refuse.
 *   TLS and SSH tasks share available crypto resources; second handshakes
 *   can be refused or delayed. RAM guards may close a newer session to protect
 *   an older one. No guarantee of two encrypted sessions on all boards.
 *   Video stays 640x480; software buffers prefer PSRAM. SSH RX ring 64 KiB
 *   in PSRAM; safe Canvas renderer; HT20 WiFi and disabled modem sleep.
 *   Default clock, heap, screen geometry and task/stack settings are retained
 *   from tested build 165. Avoid changing internal RAM guards or VGA queue.
 *
 * CREDIT
 *   ESP3270 by Centar. TLS integration adapted from ESP3270alt
 *   (Centar / Moshix). IBM 3483/3472 ROM-derived glyphs fitted to 8-pixel cells.
 *   Built on FabGL and LibSSH-ESP32.
 */

#include <WiFi.h>
#include <time.h>
#include <stdlib.h>
#include <WiFiClientSecure.h>
#include <lwip/sockets.h> // bounded nonblocking extra-TCP receive
#include <errno.h>
#include "mbedtls/sha256.h"
#include "mbedtls/md.h"
#include <nvs.h>
#include <esp_system.h>
#include "mbedtls/platform.h"  // custom PSRAM allocator for mbedTLS
#include <Preferences.h>
#include <new>     // placement construction of PSRAM-backed application state
#include <strings.h>  // case-insensitive DNS host matching for saved profiles
#include <esp_wifi.h>
#include <esp_timer.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_heap_caps.h"  // DMA-capable/internal RAM diagnostics
#include <esp_attr.h> // allocation-failure counters must reside in internal DRAM
#include "fabgl.h"
struct TnSlot;

// All user-visible firmware identifiers share these release constants.
#define ESP3270_VERSION_TEXT "3.00"
#define ESP3270_BUILD_TEXT "170"

// Install LibSSH-ESP32 (Ewan Parker) from the Arduino Library Manager.
// The SSH feature is compile-time optional; TN3270 TCP/TLS is independent.
#ifndef ESP3270_ENABLE_SSH
#define ESP3270_ENABLE_SSH 1
#endif
#if ESP3270_ENABLE_SSH
#include <libssh_esp32.h>
#include <libssh/libssh.h>
#ifndef ESP3270_SSH_EVENT_RX
#define ESP3270_SSH_EVENT_RX 1
#endif
#if ESP3270_SSH_EVENT_RX
#include <libssh/callbacks.h>
#endif
#endif

// Keep the hardware-tested Canvas renderer. Raw VGA paths remain disabled.
#define ESP3270_SSH_SAFE_RENDERER 1

// General connection and error output.
#ifndef ESP3270_SERIAL_DEBUG
#define ESP3270_SERIAL_DEBUG 1
#endif
#if ESP3270_SERIAL_DEBUG
#define ESP3270_LOGF(...) Serial.printf(__VA_ARGS__)
#define ESP3270_LOGL(...) Serial.println(__VA_ARGS__)
#define ESP3270_SERIAL_BEGIN() Serial.begin(115200)
#else
#define ESP3270_LOGF(...) do {} while (0)
#define ESP3270_LOGL(...) do {} while (0)
#define ESP3270_SERIAL_BEGIN() do {} while (0)
#endif

#ifndef ESP3270_SSH_PSRAM_PREFER_BYTES
#define ESP3270_SSH_PSRAM_PREFER_BYTES 512U
#endif
// Prefer a narrower 2.4 GHz channel for marginal/noisy WiFi links.
#ifndef ESP3270_WIFI_HT20
#define ESP3270_WIFI_HT20 1
#endif


// Developer-only SSH tracing, never a user-facing menu or diagnostic mode.
#ifndef ESP3270_SSH_TRACE
#define ESP3270_SSH_TRACE 0
#endif
#if ESP3270_SSH_TRACE && ESP3270_SERIAL_DEBUG
#define SSH_TRACEF(...) ESP3270_LOGF(__VA_ARGS__)
#define SSH_TRACEL(...) ESP3270_LOGL(__VA_ARGS__)
#else
#define SSH_TRACEF(...) do {} while (0)
#define SSH_TRACEL(...) do {} while (0)
#endif

// Enable detailed 3270 traffic logging only when troubleshooting.
#ifndef ESP3270_PROTOCOL_DEBUG
#define ESP3270_PROTOCOL_DEBUG 0
#endif
#if ESP3270_PROTOCOL_DEBUG
#define PROTOCOL_LOG(...) ESP3270_LOGF(__VA_ARGS__)
#else
#define PROTOCOL_LOG(...) do {} while (0)
#endif

using namespace fabgl;
// Explicit, qualified prototypes for Arduino sketch preprocessing.
static void pickFont(int lines,const fabgl::FontInfo** f,int* fh,int* pitch);
static uint8_t sshGlyphBits(const fabgl::FontInfo* font,uint16_t cell,int line);
static uint32_t sshCellPixels(const fabgl::FontInfo* font,uint16_t cell,int line);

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
  // FabGL exposes the current VGA8 scanline pointers. Detect this API
  // at compile time so older variants still use the ordinary Canvas painter.
  template<class T> static auto scanline(T& ctrl,int y,int) -> decltype(static_cast<uint8_t*>(ctrl.sgetScanline(y))) {
    return ctrl.sgetScanline(y);
  }
  template<class T> static uint8_t* scanline(T&,int,long) { return nullptr; }
  uint8_t* sshScanline(int y) { return scanline(*this,y,0); }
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
// Each session owns all persistent TN3270 protocol and presentation state.
// The legacy parser aliases below refer to the context selected by the main
// loop only. TLS/SSH worker tasks never access these aliases or switch context.
constexpr int SESSION_SLOTS=2;
struct TnSlot;
static TnSlot* firstOccupiedTn();
static TnSlot* occupiedTls();
enum : uint8_t { TN_CLOSE_NONE, TN_CLOSE_USER, TN_CLOSE_RAM, TN_CLOSE_WIFI,
  TN_CLOSE_NETWORK, TN_CLOSE_TX, TN_CLOSE_RX, TN_CLOSE_CONNECT, TN_CLOSE_SSH_ENDED };
static const char* tnCloseReason(uint8_t reason){
  switch(reason){
    case TN_CLOSE_USER:return "user disconnect";
    case TN_CLOSE_RAM:return "low internal RAM";
    case TN_CLOSE_WIFI:return "WiFi lost";
    case TN_CLOSE_NETWORK:return "peer/network closed";
    case TN_CLOSE_TX:return "send failed";
    case TN_CLOSE_RX:return "receive memory exhausted";
    case TN_CLOSE_CONNECT:return "connection failed";
    case TN_CLOSE_SSH_ENDED:return "SSH session ended";
    default:return "";
  }
}
struct TnSlot {
  WiFiClient tcp;
  WiFiClient* transport=&tcp;
  int rows=24,cells=24*COLS;
  bool secure=false,up=false,wanted=false;
  // Main-loop cached transport state; the crypto worker owns all TLS sockets.
  bool tlsAlive=false,tlsIdle=false;
  uint32_t tlsIdleAt=0;
  bool addedWithSsh=false; // only extra TCP started while SSH is online
  uint8_t lastCloseCause=TN_CLOSE_NONE;
  uint32_t lastBackgroundPoll=0; // micros(), main-loop only
  uint8_t loginPhase=0; // 0 idle, 1 username / combined, 2 password, 3 learned replay
  uint8_t learnReplayStep=0; // replay-only compatibility for older LOG2/LOG3 records
  uint32_t loginAt=0,loginWriteAt=0,loginReadyAt=0;
  bool loginScreenReady=false;
  uint8_t loginWaitReason=0; // last reported rejection, per stage
  char cert[65]={},err[72]={},host[64]={},name[24]={};
  uint16_t port=3270;
  uint8_t *chars=nullptr,*fields=nullptr,*colors=nullptr,*highlights=nullptr;
  bool externalScreen=false;
  uint32_t hashes[MAXROWS+1]={};
  bool validRows[MAXROWS+1]={},changedRows[MAXROWS+1]={};
  uint8_t* glyphs=nullptr;
  uint16_t* styles=nullptr;
  int cursor=0;
  bool locked=true,inserting=false,cursorVisible=true;
  char oia[24]={};
  const char* status="OFFLINE";
  uint32_t connectedAt=0,received=0;
  bool probed=false;
  uint8_t telState=0,telOpt=0,subbuf[64]={};
  int subLen=0;
  uint8_t* record=nullptr;
  int capacity=0,recordLen=0;
  bool allocFailed=false,overflow=false;
  bool localOpts[3]={},remoteOpts[3]={};
  uint8_t currentFg=0,currentHl=0;
  bool flash=false;
  uint32_t flashEnd=0,lastBlink=0,lastFrame=0;
};
// Initialized once at boot, before configuration and display initialization.
// Keeping the entire session table in PSRAM saves scarce internal BSS.
static TnSlot* tnSlots=nullptr;
static TnSlot* tn=nullptr; // parser context (main loop only)
static TnSlot* tnView=nullptr; // last selected TN3270 view
static TnSlot* tlsOwner=nullptr; // only the single TLS slot lent to SSH
static int sshSlot=-1; // last selected SSH terminal, not transport ownership
struct TnContextScope {
  TnSlot* previous;
  explicit TnContextScope(TnSlot* next):previous(tn){if(next)tn=next;}
  ~TnContextScope(){tn=previous;}
};
static bool tnOccupied(int i){return i>=0&&i<SESSION_SLOTS&&(tnSlots[i].up||tnSlots[i].wanted);}
static int tnActiveCount(){int n=0;for(int i=0;i<SESSION_SLOTS;i++)if(tnOccupied(i))n++;return n;}
static int tnIndex(){return int(tn-tnSlots);}
static TnSlot* firstOccupiedTn(){for(int i=0;i<SESSION_SLOTS;i++)if(tnOccupied(i))return &tnSlots[i];return nullptr;}
static TnSlot* occupiedTls(){for(int i=0;i<SESSION_SLOTS;i++)if(tnOccupied(i)&&tnSlots[i].secure)return &tnSlots[i];return nullptr;}
#define ROWS (tn->rows)
#define N (tn->cells)
#define plainClient (tn->tcp)
#define client (tn->transport)
#define cfgTls (tn->secure)
#define sessionUp (tn->up)
#define sessionWanted (tn->wanted)
#define tlsFp (tn->cert)
#define tlsErr (tn->err)
#define cfgHost (tn->host)
#define cfgPort (tn->port)
#define curConnName (tn->name)
#define chb (tn->chars)
#define fab (tn->fields)
#define xfg (tn->colors)
#define xhl (tn->highlights)
#define screenInPsram (tn->externalScreen)
#define rowHash (tn->hashes)
#define rowValid (tn->validRows)
#define dirty (tn->changedRows)
#define paintedGlyph (tn->glyphs)
#define paintedStyle (tn->styles)
#define cur (tn->cursor)
#define kbLocked (tn->locked)
#define insertMode (tn->inserting)
#define cursorOn (tn->cursorVisible)
#define oiaMsg (tn->oia)
#define connStatus (tn->status)
#define netConnAt (tn->connectedAt)
#define netRx (tn->received)
#define netProbed (tn->probed)
#define tstate (tn->telState)
#define topt (tn->telOpt)
#define sbBuf (tn->subbuf)
#define sbLen (tn->subLen)
#define rec (tn->record)
#define recCapacity (tn->capacity)
#define recLen (tn->recordLen)
#define recAllocationFailed (tn->allocFailed)
#define recOverflow (tn->overflow)
#define locOn (tn->localOpts)
#define remOn (tn->remoteOpts)
#define curFg (tn->currentFg)
#define curHl (tn->currentHl)
#define flashOn (tn->flash)
#define flashUntil (tn->flashEnd)
static const char* termType() { return ROWS >= 43 ? "IBM-3278-4-E" : ROWS >= 32 ? "IBM-3278-3-E" : "IBM-3278-2-E"; }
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
// Both TLS client objects are now created lazily: even an idle client
// owns an SDK SSL context. Avoid reserving it when running SSH or TCP.
// Only the current crypto owner may allocate, use or destroy these clients.
static WiFiClientSecure* tlsSockets[SESSION_SLOTS]={};
static bool havePsram = false;       // verified allocatable external memory
static bool tlsPsramAllocator = false;
#define tlsSocketAlive (tn->tlsAlive)
#define tlsPollingIdle (tn->tlsIdle)
#define tlsEmptyPollAt (tn->tlsIdleAt)
constexpr unsigned DUAL_TLS_ENTRY_FREE=10000U;
constexpr unsigned DUAL_TLS_ENTRY_BLOCK=4096U;
constexpr unsigned DUAL_TLS_KEEP_FREE=4096U;
constexpr unsigned DUAL_TLS_KEEP_BLOCK=2048U;
static bool validTlsSlot(int slot){return slot>=0&&slot<SESSION_SLOTS;}
static bool anyTlsAlive(){
  for(int i=0;i<SESSION_SLOTS;i++)if(tnSlots[i].tlsAlive)return true;
  return false;
}
static bool otherTlsAlive(int slot){
  for(int i=0;i<SESSION_SLOTS;i++)if(i!=slot&&tnSlots[i].tlsAlive)return true;
  return false;
}

// All access to WiFiClientSecure, including available()/connected() (which
// may decrypt data), is owned by this worker. Plain TCP retains its old path.
enum TlsJobOp : uint8_t { TJOB_CONNECT, TJOB_POLL, TJOB_WRITE, TJOB_STOP, TJOB_EXIT, TJOB_PARK };
struct TlsJob {
  TlsJobOp op;
  int slot=-1; // destination for socket operations; PARK/EXIT use -1
  const char* host = nullptr;
  uint16_t port = 0;
  uint8_t* rx = nullptr;
  const uint8_t* tx = nullptr;
  size_t len = 0;
  int result = 0, error = 0;
  bool alive = false;
  // Shared SSH worker only: preserve a deferred connect request across
  // service rounds. Stage 2 already owns a connected, unapproved TLS socket.
  uint8_t sharedRamStage=0;
  uint32_t sharedRamAt=0;
  char detail[100] = "";
  char fingerprint[65] = "";
  explicit TlsJob(TlsJobOp o,int which=-1) : op(o),slot(which) {}
};
static TaskHandle_t tlsWorkerHandle = nullptr;
static SemaphoreHandle_t tlsRequestReady = nullptr, tlsRequestDone = nullptr;
static TlsJob* tlsPending = nullptr;
// A single persistent request (allocated in PSRAM only) allows background
// TLS receive to complete without blocking the keyboard/display loop.
// The request is tagged with its owning slot, so the completion cannot
// change another terminal's state, even if the foreground slot has changed.
// Only the main loop reads/writes bookkeeping; the worker sees job/data.
struct TlsAsyncPoll {
  TlsJob job{TJOB_POLL};
  uint8_t data[1024];
  size_t offset=0,count=0;
  bool inFlight=false;
  uint32_t started=0;
};
static TlsAsyncPoll* tlsAsync=nullptr;
// Main-loop-only ownership flags: the SSH worker can own the TLS queue
// even with no TLS socket yet. Do not dispatch until authentication finishes
// or the worker has entered its TLS-only cleanup loop.
static bool tlsLentToSsh = false, tlsSharedReady = false;
constexpr unsigned SSH_FIRST_TLS_ENTRY_FREE=8192U;
constexpr unsigned SSH_FIRST_TLS_ENTRY_BLOCK=3072U;
constexpr unsigned SSH_FIRST_TLS_KEEP_FREE=4096U;
constexpr unsigned SSH_FIRST_TLS_KEEP_BLOCK=2048U;
constexpr unsigned SSH_TLS_PREFLIGHT_WAIT_MS=1000U;
constexpr unsigned SSH_TLS_WORKER_WAIT_MS=750U;
constexpr unsigned SSH_TLS_SETTLE_MS=350U;
constexpr unsigned SSH_TLS_CRITICAL_FREE=2048U;
constexpr unsigned SSH_TLS_CRITICAL_BLOCK=1024U;
// A disconnected TLS slot is reusable while SSH retains an idle queue.
static bool tlsOwnerHeld(int i){
  if(!validTlsSlot(i))return false;
  return tnSlots[i].tlsAlive||
    (tlsLentToSsh&&tlsOwner==&tnSlots[i]&&!tlsSharedReady);
}

// The Arduino .ino preprocessor may emit prototypes before TlsJob is defined.
// Use opaque pointer parameters at these two internal dispatch boundaries;
// their payload is always a valid TlsJob, constructed by the caller.
static void executeTlsJob(void* request);
static bool submitTlsJob(void* request);

// Screen buffer. fab[]: bit7 = this cell is a field attribute,
// bits0-5 = attribute (0x20 prot, 0x10 numeric, 0x0C intensity, 0x01 MDT)
// One contiguous software screen allocation, preferably in PSRAM. Never
// handed to a DMA engine; the VGA framebuffer itself remains internal.
static_assert(static_cast<unsigned>(Color::BrightWhite) <= 15 && static_cast<unsigned>(Color::White) <= 15, "Expected FabGL 16-color enum");
// Runtime configuration (loaded from flash, editable in the setup menu)
Preferences prefs;
static char     cfgSsid[33] = "", cfgPass[65] = "";
static uint32_t netLastTry = 0;
static uint32_t wifiRetryMs = 15000;
static bool     menuMode = false, menuDirty = false;
// Only ordinary read-only/public menu frames use this tiny row cache.
// Credential/editor dialogs retain the original full clear on every draw.
static bool menuSurfaceValid=false;
static uint8_t menuSurfaceState=0,menuSurfaceTheme=0;
static uint32_t menuRowsValid=0,menuRowsSeen=0,menuRowHash[25]={};
static bool     foregroundSsh = false; // only meaningful when !menuMode
// Display ownership only: never stop the terminal sockets or parsers.
static bool     saverActive = false;
static uint32_t saverLastInputAt = 0;
static int      saverBlockedKey = -1; // swallow preview/wake/admin Enter key repeats until release
static uint32_t saverBlockedAt = 0;  // fail-safe for a missing PS/2 break event
static bool     lastForegroundSsh = false;
static bool     routeSessionKey(const VirtualKeyItem& k);
static bool     sshSessionUsable();
static bool     sshSlotUsable(int slot);
static bool     sshSlotReserved(int slot);
static int      sshOnlineCount();
static void     show3270Session();
static void     showSshSession();
static void openMenu();
static void menuKey(const VirtualKeyItem& k);

// Translation tables
// Backed by boot-time AppStateMemory, not internal BSS. Keep array types so
// sizeof and the existing translation indexing have exactly the old meaning.
static uint8_t (*ebcdicToAscii)[256]=nullptr;
static uint8_t (*asciiToEbcdic)[256]=nullptr;
#define E2A (*ebcdicToAscii)
#define A2E (*asciiToEbcdic)

// Telnet state
enum { S_DATA, S_IAC, S_OPT, S_SB, S_SB_IAC };
constexpr int REC_MAX = 16384;
constexpr int TX_CHUNK=1024;
static uint8_t* outb=nullptr; static int outLen = 0;
static bool outFailed = false;

static inline bool isFA(int a) { return fab[a] & 0x80; }

// Worker-only socket lookup/allocation. No access to tn or its macros.
static int workerTlsCount(){
  int count=0;for(int i=0;i<SESSION_SLOTS;i++)if(tlsSockets[i])count++;
  return count;
}
static void closeWorkerTlsSlot(int slot){
  if(!validTlsSlot(slot)||!tlsSockets[slot])return;
  WiFiClientSecure* socket=tlsSockets[slot];
  tlsSockets[slot]=nullptr;
  socket->stop();
  delete socket;
}
static WiFiClientSecure* allocateWorkerTlsSlot(int slot){
  if(!validTlsSlot(slot)||tlsSockets[slot])return nullptr;
  WiFiClientSecure* socket=new(std::nothrow) WiFiClientSecure();
  if(socket)tlsSockets[slot]=socket;
  return socket;
}
static void executeTlsJob(void* request) {
  TlsJob& j = *static_cast<TlsJob*>(request);
  j.result=0;j.alive=false;
  if(j.op==TJOB_PARK){j.result=1;return;} // handoff preserves every socket
  if(j.op==TJOB_EXIT){
    for(int i=0;i<SESSION_SLOTS;i++)closeWorkerTlsSlot(i);
    j.result=1;return;
  }
  if(!validTlsSlot(j.slot)){j.result=-2;strlcpy(j.detail,"Invalid TLS slot",sizeof j.detail);return;}
  WiFiClientSecure* socket=tlsSockets[j.slot];
  switch (j.op) {
    case TJOB_CONNECT: {
      if(socket){j.result=-2;j.alive=true;strlcpy(j.detail,"TLS slot must be closed first",sizeof j.detail);break;}
      const bool second=workerTlsCount()!=0;
      if(second){
        unsigned f=heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
        unsigned b=heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
        if(!havePsram||!tlsPsramAllocator||f<DUAL_TLS_ENTRY_FREE||b<DUAL_TLS_ENTRY_BLOCK){
          j.result=-2;snprintf(j.detail,sizeof j.detail,"Second TLS RAM/PSRAM low: free %u block %u",f,b);break;
        }
      }
      socket=allocateWorkerTlsSlot(j.slot);
      if(!socket){j.result=-2;strlcpy(j.detail,"Unable to allocate TLS client",sizeof j.detail);break;}
      socket->setInsecure(); // caller MUST verify leaf pin before 3270 data
      socket->setHandshakeTimeout(15);
      if (!socket->connect(j.host, j.port, 8000)) {
        j.error = socket->lastError(j.detail, sizeof j.detail);
        closeWorkerTlsSlot(j.slot);
        j.result = 0;
        break;
      }
      // Keep certificate access and hashing on the worker as well.
      const mbedtls_x509_crt* crt = socket->getPeerCertificate();
      uint8_t hash[32];
      if (!crt || !crt->raw.p || !crt->raw.len || mbedtls_sha256_ret(crt->raw.p, crt->raw.len, hash, 0)) {
        closeWorkerTlsSlot(j.slot); j.result = -1;break;
      }
      for (int i=0;i<32;i++)snprintf(j.fingerprint+2*i,3,"%02x",hash[i]);
      if(second){
        unsigned f=heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
        unsigned b=heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
        if(f<DUAL_TLS_KEEP_FREE||b<DUAL_TLS_KEEP_BLOCK){
          closeWorkerTlsSlot(j.slot);j.result=-2;
          snprintf(j.detail,sizeof j.detail,"Second TLS RAM low after handshake: free %u block %u",f,b);break;
        }
      }
      j.alive=true;j.result=1;break;
    }
    case TJOB_POLL: {
      if(!socket){j.result=-1;break;}
      int a=socket->available();
      if(a>0&&j.len){
        size_t n=min((size_t)a,j.len);
        int got=socket->read(j.rx,n);
        if(got>0){j.alive=true;j.result=got;break;}
      }
      j.alive=socket->connected()!=0;
      j.result=j.alive?0:-1;
      if(!j.alive)closeWorkerTlsSlot(j.slot);
      break;
    }
    case TJOB_WRITE: {
      if(!socket)break;
      size_t n=socket->write(j.tx,j.len);
      if(n>j.len)n=0;
      j.result=(int)n;j.alive=n>0||socket->connected()!=0;
      if(!j.alive)closeWorkerTlsSlot(j.slot);
      break;
    }
    case TJOB_STOP:
      closeWorkerTlsSlot(j.slot);j.result=1;break;
    case TJOB_EXIT:case TJOB_PARK:break; // handled above
  }
}

static void tlsWorkerMain(void*) {
  for (;;) {
    xSemaphoreTake(tlsRequestReady, portMAX_DELAY);
    TlsJob* j = tlsPending;
    // Read the exit flag BEFORE publishing completion: the main loop owns j.
    const bool exiting = j && (j->op == TJOB_EXIT || j->op == TJOB_PARK);
    if (j) executeTlsJob(j);
    // Semaphore synchronization protects the request and its caller-owned
    // buffers. The worker never modifies the terminal screen directly.
    xSemaphoreGive(tlsRequestDone);
    if (exiting) {
      // Self-delete only after STOP/EXIT or PARK and signalling completion.
      // The two semaphores remain valid for a later recreated TLS worker.
      vTaskDelete(nullptr);
      return;
    }
  }
}

static bool ensureTlsQueue() {
  if (!tlsRequestReady) tlsRequestReady = xSemaphoreCreateBinary();
  if (!tlsRequestDone) tlsRequestDone = xSemaphoreCreateBinary();
  if (!tlsRequestReady || !tlsRequestDone) {
    if (tlsRequestReady) vSemaphoreDelete(tlsRequestReady);
    if (tlsRequestDone) vSemaphoreDelete(tlsRequestDone);
    tlsRequestReady = tlsRequestDone = nullptr;
    return false;
  }
  return true;
}
static bool ensureTlsWorker() {
  if(tlsWorkerHandle)return true;
  if(!ensureTlsQueue())return false;
  // FabGL pins its palette scanline interrupt to this configured core.
  // Use the actual library setting when available, not merely the loop core.
#if defined(FABGLIB_VIDEO_CPUINTENSIVE_TASKS_CORE)
  const int displayCore = FABGLIB_VIDEO_CPUINTENSIVE_TASKS_CORE;
#else
  const int displayCore = xPortGetCoreID();
#endif
#if CONFIG_FREERTOS_UNICORE
  const int workerCore = displayCore;
#else
  const int workerCore = displayCore == 0 ? 1 : 0;
#endif
  // ESP-IDF's pinned-task stack size is expressed in bytes. Use a stack
  // comparable to the Arduino loop's, since TLS handshakes need room.
  if (xTaskCreatePinnedToCore(tlsWorkerMain, "3270tls", 8192, nullptr, 2,
                              &tlsWorkerHandle, workerCore) != pdPASS) {
    vSemaphoreDelete(tlsRequestReady); vSemaphoreDelete(tlsRequestDone);
    tlsRequestReady = tlsRequestDone = nullptr; tlsWorkerHandle = nullptr;
    return false;
  }
  ESP3270_LOGF("TLS worker: display core=%d, crypto/socket core=%d, stack=8192\n",
    displayCore, workerCore);
  return true;
}

static bool allocateTlsAsyncPoll(){
  if(tlsAsync)return true;
  if(!havePsram)return false;
  void* p=heap_caps_malloc(sizeof(TlsAsyncPoll),MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
  if(!p)return false;
  tlsAsync=new(p) TlsAsyncPoll();
  return true;
}
static bool reapTlsAsyncPoll(TickType_t wait){
  if(!tlsAsync||!tlsAsync->inFlight)return true;
  if(!tlsRequestDone||xSemaphoreTake(tlsRequestDone,wait)!=pdTRUE)return false;
  // The worker has finished touching job/data. Publish socket state before
  // any subsequent request. Keep returned bytes until the parser takes them.
  tlsPending=nullptr;tlsAsync->inFlight=false;
  const int slot=tlsAsync->job.slot;
  if(!validTlsSlot(slot)){tlsAsync->count=tlsAsync->offset=0;return false;}
  TnSlot& q=tnSlots[slot];
  q.tlsAlive=tlsAsync->job.alive;
  const int n=tlsAsync->job.result;
  tlsAsync->offset=0;
  tlsAsync->count=n>0&&size_t(n)<=sizeof tlsAsync->data?size_t(n):0;
  q.tlsIdle=tlsAsync->count==0;
  if(q.tlsIdle)q.tlsIdleAt=micros();
#if ESP3270_SSH_TRACE && ESP3270_SERIAL_DEBUG
  static uint32_t lastLog=0;
  const uint32_t elapsed=micros()-tlsAsync->started;
  if(elapsed>=30000U&&(uint32_t)(millis()-lastLog)>=2000U){
    lastLog=millis();
    SSH_TRACEF("SSH pacing: TLS async poll completion %u us, result=%d\n",(unsigned)elapsed,n);
  }
#endif
  return true;
}
static size_t takeTlsAsyncBytes(int slot,uint8_t* dst,size_t len){
  if(!tlsAsync||tlsAsync->inFlight||!tlsAsync->count||tlsAsync->job.slot!=slot)return 0;
  size_t n=min(len,tlsAsync->count);
  if(n){memcpy(dst,tlsAsync->data+tlsAsync->offset,n);tlsAsync->offset+=n;tlsAsync->count-=n;}
  return n;
}
static void discardTlsAsyncBytes(int slot){
  // -1 discards all completed data on an idle-worker shutdown only.
  if(tlsAsync&&!tlsAsync->inFlight&&(slot<0||tlsAsync->job.slot==slot)){
    tlsAsync->offset=0;tlsAsync->count=0;
  }
}
static bool startTlsAsyncPoll(){
  if(!tlsAsync||tlsAsync->inFlight||tlsAsync->count||tlsPending||
     !tlsWorkerHandle||!tlsRequestReady||!tlsRequestDone||!tlsSocketAlive||
     (tlsLentToSsh&&!tlsSharedReady))return false;
  tlsAsync->job.slot=tnIndex();
  tlsAsync->job.rx=tlsAsync->data;tlsAsync->job.len=sizeof tlsAsync->data;
  tlsAsync->job.result=0;tlsAsync->job.alive=false;
#if ESP3270_SSH_TRACE && ESP3270_SERIAL_DEBUG
  tlsAsync->started=micros();
#endif
  tlsAsync->inFlight=true;
  // In-flight work is not idle. A subsequent foreground poll or synchronous
  // write will first reap this exact request; there can never be two jobs.
  tlsPollingIdle=false;tlsPending=&tlsAsync->job;
  xSemaphoreGive(tlsRequestReady);
  return true;
}
static bool submitTlsJob(void* request) {
  if(!tlsWorkerHandle||!request||(tlsLentToSsh&&!tlsSharedReady))return false;
  if(!reapTlsAsyncPoll(portMAX_DELAY))return false;
  TlsJob& j=*static_cast<TlsJob*>(request);
  const bool socketJob=j.op!=TJOB_EXIT&&j.op!=TJOB_PARK;
  if(socketJob&&!validTlsSlot(j.slot))return false;
  // On foreground switch, only take prefetched bytes if they belong to
  // this slot. A job for another slot must leave them untouched.
  if(socketJob){
    TnSlot& q=tnSlots[j.slot];
    if(j.op==TJOB_POLL){
      size_t n=takeTlsAsyncBytes(j.slot,j.rx,j.len);
      if(n){j.alive=q.tlsAlive;j.result=int(n);return true;}
      if(!q.tlsAlive){j.alive=false;j.result=-1;return true;}
    }
    if(j.op==TJOB_WRITE&&!q.tlsAlive){j.alive=false;j.result=0;return true;}
    if(j.op==TJOB_CONNECT&&q.tlsAlive)return false;
    if(j.op==TJOB_CONNECT||j.op==TJOB_STOP)discardTlsAsyncBytes(j.slot);
  }else if(j.op==TJOB_EXIT){
    if(tlsLentToSsh||anyTlsAlive())return false;
    discardTlsAsyncBytes(-1);
  }
  // Only the main loop submits jobs. Do not let stack-owned request memory
  // expire before the worker signals completion.
  tlsPending=&j;
  xSemaphoreGive(tlsRequestReady);
  xSemaphoreTake(tlsRequestDone,portMAX_DELAY);
  tlsPending=nullptr;
  if(socketJob)tnSlots[j.slot].tlsAlive=j.alive;
  return true;
}
// Main owns the queue; the old task relinquishes ownership only after its
// last request completes. PARK leaves the socket and certificate pin intact.
static bool parkTlsWorker(){
  if(!tlsWorkerHandle||!reapTlsAsyncPoll(portMAX_DELAY)||tlsPending)return false;
  TlsJob park(TJOB_PARK);
  if(!submitTlsJob(&park)||park.result!=1)return false;
  tlsWorkerHandle=nullptr;
  delay(150); // allow FreeRTOS idle task to reclaim task stack
  return true;
}
static bool netConnected() {
  if(cfgTls)return tlsSocketAlive;
  // Extra TCP does not use Arduino's buffered read/peek. A zero receive or
  // fatal receive error is handled by its receive service; fd<0 means
  // WiFiClient already closed the transport. Never close a raw fd ourselves.
  if(tn->addedWithSsh&&client==&plainClient)return plainClient.fd()>=0;
  return plainClient.connected()!=0;
}
static void cancelTnLogin();
static void netStop() {
  cancelTnLogin();
  if(!cfgTls){plainClient.stop();return;}
  const int slot=tnIndex();
  // PARK may temporarily leave a live socket with no task handle. Keep
  // the slot reserved until the shared worker or restoration can close it.
  if(tlsLentToSsh&&!tlsSharedReady)return;
  if(tlsWorkerHandle){
    TlsJob job(TJOB_STOP,slot);
    // If the shared owner is parked, retain its reservation rather than
    // claiming that a still-owned socket has been closed.
    if(!submitTlsJob(&job))return;
  }
  discardTlsAsyncBytes(slot);
  tlsSocketAlive=false;tlsPollingIdle=false;tlsEmptyPollAt=0;
}
static size_t netWrite(const uint8_t* data, size_t len) {
  if (!cfgTls) return plainClient.write(data, len);
  if (!tlsSocketAlive) return 0;
  TlsJob job(TJOB_WRITE,tnIndex()); job.tx = data; job.len = len;
  if (!submitTlsJob(&job)) return 0;
  return job.result > 0 ? (size_t)job.result : 0;
}
static int tlsPoll(uint8_t* buf, size_t len) {
  if (!tlsSocketAlive) return -1;
  if(tlsLentToSsh&&!tlsSharedReady)return 0; // deliberately paused, not closed
  TlsJob job(TJOB_POLL,tnIndex()); job.rx = buf; job.len = len;
  if (!submitTlsJob(&job)) return 0; // no result yet; retain ownership
  return job.result;
}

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

// mbedTLS allocator based on the supplied ESP3270alt sketch. The caps allocator
// and heap_caps_free support both internal allocations and external PSRAM.
static void* tlsCalloc(size_t n, size_t size) {
  if (n && size > SIZE_MAX / n) return nullptr;
  void* p = heap_caps_calloc(n, size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  return p ? p : heap_caps_calloc(n, size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
}
static void tlsFree(void* p) { heap_caps_free(p); }

static void detectPsram() {
  // Don't rely on a reported chip size alone; the external heap must actually
  // be registered and usable in this Arduino build.
  void* probe = heap_caps_malloc(64, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  havePsram = (probe != nullptr);
  if (probe) heap_caps_free(probe);
}
static void installTlsAllocator() {
  // Install once, before WiFi and any TLS sessions. Avoid changing the
  // allocator while an encrypted connection is running.
  tlsPsramAllocator = false;
  if (!havePsram) {
    ESP3270_LOGL("TLS PSRAM allocator: no allocatable PSRAM; using SDK defaults");
    return;
  }
#if defined(MBEDTLS_PLATFORM_MEMORY) && !defined(MBEDTLS_PLATFORM_CALLOC_MACRO) && !defined(MBEDTLS_PLATFORM_FREE_MACRO)
  int rc = mbedtls_platform_set_calloc_free(tlsCalloc, tlsFree);
  tlsPsramAllocator = (rc == 0);
  ESP3270_LOGF("TLS PSRAM allocator: %s (rc=%d), PSRAM free=%u\n",
    tlsPsramAllocator ? "ACTIVE" : "FAILED", rc,
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
#else
  ESP3270_LOGL("TLS PSRAM allocator: SDK does not expose custom allocation hook");
#endif
}
static void* appAlloc(size_t bytes) {
  void* p = havePsram ? heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) : nullptr;
  return p ? p : heap_caps_malloc(bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
}
static bool allocateScreenBuffers() {
  uint8_t* p = havePsram ? (uint8_t*)heap_caps_calloc(1, MAXN * 4, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) : nullptr;
  screenInPsram = (p != nullptr);
  if (!p) p = (uint8_t*)heap_caps_calloc(1, MAXN * 4, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!p) return false;
  chb = p; fab = p + MAXN; xfg = p + MAXN * 2; xhl = p + MAXN * 3;
  return true;
}
static void releasePaintCache() {
  heap_caps_free(paintedGlyph); heap_caps_free(paintedStyle);
  paintedGlyph = nullptr; paintedStyle = nullptr;
  invalidateRows();
}
static void ensurePaintCache() {
  if (paintedGlyph && paintedStyle) return;
  paintedGlyph = (uint8_t*)appAlloc(MAXN * sizeof *paintedGlyph);
  paintedStyle = (uint16_t*)appAlloc(MAXN * sizeof *paintedStyle);
  if (!paintedGlyph || !paintedStyle) releasePaintCache();
  invalidateRows();
}
// During dual operation do not allow the optional exact paint cache to
// fall back to scarce internal heap. Row hashing remains a safe fallback.
static void ensureDualPaintCache() {
  if(paintedGlyph&&paintedStyle)return;
  if(!havePsram)return;
  paintedGlyph=(uint8_t*)heap_caps_malloc(MAXN*sizeof *paintedGlyph,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
  paintedStyle=(uint16_t*)heap_caps_malloc(MAXN*sizeof *paintedStyle,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
  if(!paintedGlyph||!paintedStyle)releasePaintCache();
  invalidateRows();
}
static bool reserveRecord(int bytes) {
  if (bytes <= recCapacity) return true;
  if (bytes > REC_MAX) return false;
  // heap_caps_realloc preserves the original allocation on failure and can
  // migrate it between heaps when the requested capabilities change.
  uint8_t* p = havePsram ? (uint8_t*)heap_caps_realloc(rec, bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) : nullptr;
  if (!p) p = (uint8_t*)heap_caps_realloc(rec, bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!p) return false; // original allocation remains valid
  rec = p; recCapacity = bytes;
  return true;
}
static void releaseRecord() {
  heap_caps_free(rec);
  rec = nullptr; recCapacity = 0; recLen = 0;
  recOverflow = false; recAllocationFailed = false;
}
static void touch(int a) { dirty[(a % N) / COLS] = true; }
static void markOIA() { dirty[ROWS] = true; }
static void markAllSlotOia(){
  for(int i=0;i<SESSION_SLOTS;i++)if(tnOccupied(i))tnSlots[i].changedRows[tnSlots[i].rows]=true;
}

static void releaseInactiveTnSlots(){
  TnContextScope restore(tn);
  for(int i=0;i<SESSION_SLOTS;i++){
    if(tnOccupied(i)||tlsOwnerHeld(i))continue;
    tn=&tnSlots[i];
    if(tn->loginPhase)cancelTnLogin();
    // Retain primary internal allocation for non-PSRAM boards so single
    // session operation retains its original boot behavior.
    if(chb&&!screenInPsram&&i==0)continue;
    if(!chb&&!rec&&!paintedGlyph&&!paintedStyle)continue;
    releaseRecord();releasePaintCache();heap_caps_free(chb);
    chb=fab=xfg=xhl=nullptr;screenInPsram=false;
  }
}
static bool ensureSlotScreen(bool multi){
  if(chb)return !multi||screenInPsram;
  if(!multi)return allocateScreenBuffers();
  uint8_t* p=(uint8_t*)heap_caps_calloc(1,MAXN*4,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
  if(!p)return false;
  chb=p;fab=p+MAXN;xfg=p+MAXN*2;xhl=p+MAXN*3;screenInPsram=true;
  return true;
}
static void clearBuffer() {
  // The four arrays occupy MAXN bytes each, not sizeof(pointer).
  memset(chb, 0, MAXN); memset(fab, 0, MAXN);
  memset(xfg, 0, MAXN); memset(xhl, 0, MAXN);
}

// ---------------------------------------------------------------------------
// Screen size and fonts
// ---------------------------------------------------------------------------
static int vpH = 400;          // real viewport height reported by FabGL
static int usableH = 396;      // lines we actually draw in: min(vpH, USABLE_LINES)
static int cfgRows = 32;       // saved choice: 24 (3278-2), 32 (3278-3) or 43 (3278-4)
static int curFontH = 14;      // glyph height of the font in use
static int glyphOff = 0;       // vertical offset of the glyph inside its row (CELL_H)
static const fabgl::FontInfo* termFont = &fabgl::FONT_8x14; static int termFontH = 14, termPitch = 15;
static const fabgl::FontInfo* menuFont = &fabgl::FONT_8x14; static int menuFontH = 14, menuPitch = 15;

// Row pitch = usable height / lines. Use the largest font that fits in that pitch; if the
// pitch is a bit taller than the font, the spare lines become spacing between rows.
static void pickFont(int lines, const fabgl::FontInfo** f, int* fh, int* pitch) {
  struct FH { const fabgl::FontInfo* f; int h; };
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

// IBM glyphs recovered from the supplied IBM3483 repository ROM listings.
// ASCII mapping and 8-pixel cell adaptation; no firmware included.
static const uint8_t ibm3483_8[256 * 8] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x08, 0x08, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x24, 0x24, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x22, 0x7F, 0x7F, 0x22, 0x00, 0x00,
  0x00, 0x00, 0x3E, 0x49, 0x3E, 0x49, 0x3E, 0x00,
  0x00, 0x30, 0x4B, 0x36, 0x08, 0x36, 0x69, 0x06,
  0x00, 0x00, 0x78, 0x48, 0x71, 0x4E, 0x7E, 0x01,
  0x00, 0x00, 0x08, 0x08, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x06, 0x08, 0x08, 0x08, 0x06, 0x00,
  0x00, 0x00, 0x30, 0x08, 0x08, 0x08, 0x30, 0x00,
  0x00, 0x00, 0x08, 0x6B, 0x3E, 0x49, 0x00, 0x00,
  0x00, 0x00, 0x08, 0x08, 0x7F, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x38,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18,
  0x00, 0x00, 0x03, 0x06, 0x08, 0x30, 0x60, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x49, 0x41, 0x3E, 0x00,
  0x00, 0x00, 0x18, 0x28, 0x08, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x3F, 0x41, 0x06, 0x18, 0x7F, 0x00,
  0x00, 0x00, 0x7F, 0x0C, 0x1E, 0x01, 0x7E, 0x00,
  0x00, 0x00, 0x0E, 0x32, 0x42, 0x7F, 0x02, 0x00,
  0x00, 0x00, 0x7F, 0x7C, 0x03, 0x01, 0x7E, 0x00,
  0x00, 0x00, 0x30, 0x40, 0x7E, 0x41, 0x3E, 0x00,
  0x00, 0x00, 0x7F, 0x06, 0x18, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x7F, 0x63, 0x3E, 0x41, 0x7F, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x3F, 0x01, 0x06, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x18, 0x00,
  0x00, 0x00, 0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x38,
  0x00, 0x00, 0x06, 0x18, 0x20, 0x18, 0x06, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x00, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x30, 0x0C, 0x02, 0x0C, 0x30, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x4D, 0x55, 0x5E, 0x7F, 0x00,
  0x00, 0x00, 0x1C, 0x63, 0x41, 0x7F, 0x41, 0x00,
  0x00, 0x00, 0x7E, 0x23, 0x3E, 0x21, 0x7E, 0x00,
  0x00, 0x00, 0x3F, 0x40, 0x40, 0x40, 0x3F, 0x00,
  0x00, 0x00, 0x7E, 0x21, 0x21, 0x21, 0x7E, 0x00,
  0x00, 0x00, 0x7F, 0x40, 0x7C, 0x40, 0x7F, 0x00,
  0x00, 0x00, 0x7F, 0x40, 0x7E, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x3F, 0x40, 0x4F, 0x41, 0x3F, 0x00,
  0x00, 0x00, 0x41, 0x41, 0x7F, 0x41, 0x41, 0x00,
  0x00, 0x00, 0x1C, 0x08, 0x08, 0x08, 0x1C, 0x00,
  0x00, 0x00, 0x07, 0x02, 0x02, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x43, 0x4C, 0x70, 0x4C, 0x43, 0x00,
  0x00, 0x00, 0x40, 0x40, 0x40, 0x40, 0x7F, 0x00,
  0x00, 0x00, 0x63, 0x55, 0x49, 0x41, 0x41, 0x00,
  0x00, 0x00, 0x61, 0x71, 0x49, 0x47, 0x43, 0x00,
  0x00, 0x00, 0x7F, 0x41, 0x41, 0x41, 0x7F, 0x00,
  0x00, 0x00, 0x7E, 0x41, 0x7E, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x41, 0x49, 0x3E, 0x03,
  0x00, 0x00, 0x7F, 0x41, 0x7E, 0x4C, 0x43, 0x00,
  0x00, 0x00, 0x7F, 0x70, 0x0E, 0x01, 0x7F, 0x00,
  0x00, 0x00, 0x7F, 0x08, 0x08, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x41, 0x41, 0x41, 0x41, 0x7F, 0x00,
  0x00, 0x00, 0x41, 0x63, 0x22, 0x14, 0x08, 0x00,
  0x00, 0x00, 0x41, 0x41, 0x49, 0x5D, 0x77, 0x00,
  0x00, 0x00, 0x63, 0x36, 0x08, 0x36, 0x63, 0x00,
  0x00, 0x00, 0x41, 0x36, 0x08, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x04, 0x08, 0x10, 0x7F, 0x00,
  0x00, 0x0E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0E,
  0x00, 0x00, 0x60, 0x30, 0x08, 0x06, 0x03, 0x00,
  0x00, 0x38, 0x08, 0x08, 0x08, 0x08, 0x08, 0x38,
  0x00, 0x1C, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F,
  0x00, 0x18, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x02, 0x7E, 0x7F, 0x00,
  0x00, 0x00, 0x40, 0x78, 0x46, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x1E, 0x60, 0x40, 0x3E, 0x00,
  0x00, 0x00, 0x02, 0x1E, 0x62, 0x42, 0x3E, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x7E, 0x7E, 0x00,
  0x00, 0x00, 0x1E, 0x7C, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x62, 0x42, 0x3E, 0x22,
  0x00, 0x00, 0x40, 0x5C, 0x62, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x22,
  0x00, 0x00, 0x40, 0x42, 0x4C, 0x78, 0x46, 0x00,
  0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x0C, 0x00,
  0x00, 0x00, 0x00, 0x76, 0x49, 0x49, 0x49, 0x00,
  0x00, 0x00, 0x00, 0x5E, 0x21, 0x21, 0x21, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x78, 0x46, 0x42, 0x7C, 0x40,
  0x00, 0x00, 0x00, 0x1E, 0x62, 0x42, 0x3E, 0x02,
  0x00, 0x00, 0x00, 0x5E, 0x21, 0x20, 0x20, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x62, 0x1C, 0x7E, 0x00,
  0x00, 0x00, 0x08, 0x3E, 0x08, 0x08, 0x0E, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x7F, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x63, 0x36, 0x1C, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x41, 0x49, 0x77, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x36, 0x1C, 0x63, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x62, 0x1C, 0x30,
  0x00, 0x00, 0x00, 0x7F, 0x06, 0x18, 0x7F, 0x00,
  0x00, 0x06, 0x08, 0x08, 0x10, 0x08, 0x08, 0x06,
  0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
  0x00, 0x30, 0x08, 0x08, 0x04, 0x08, 0x08, 0x30,
  0x00, 0x79, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x43, 0x0C, 0x08, 0x08, 0x00,
};
static const uint8_t ibm3483_9[256 * 9] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x24, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x22, 0x7F, 0x22, 0x7F, 0x22, 0x00, 0x00,
  0x00, 0x00, 0x08, 0x7F, 0x78, 0x0F, 0x49, 0x3E, 0x00,
  0x00, 0x30, 0x49, 0x7A, 0x0C, 0x18, 0x26, 0x69, 0x06,
  0x00, 0x00, 0x30, 0x48, 0x78, 0x5B, 0x44, 0x7E, 0x01,
  0x00, 0x00, 0x08, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x02, 0x0C, 0x08, 0x08, 0x08, 0x06, 0x00,
  0x00, 0x00, 0x20, 0x18, 0x08, 0x08, 0x08, 0x30, 0x00,
  0x00, 0x00, 0x00, 0x49, 0x3E, 0x6B, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x08, 0x7F, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x38,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18,
  0x00, 0x00, 0x01, 0x02, 0x0C, 0x18, 0x20, 0x60, 0x00,
  0x00, 0x00, 0x1C, 0x63, 0x49, 0x49, 0x41, 0x3E, 0x00,
  0x00, 0x00, 0x08, 0x38, 0x08, 0x08, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x1E, 0x61, 0x03, 0x0C, 0x10, 0x7F, 0x00,
  0x00, 0x00, 0x7F, 0x06, 0x1C, 0x03, 0x01, 0x7E, 0x00,
  0x00, 0x00, 0x06, 0x1A, 0x62, 0x7F, 0x02, 0x02, 0x00,
  0x00, 0x00, 0x7F, 0x40, 0x7E, 0x01, 0x01, 0x7E, 0x00,
  0x00, 0x00, 0x10, 0x60, 0x5C, 0x63, 0x41, 0x3E, 0x00,
  0x00, 0x00, 0x7F, 0x03, 0x0C, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x3E, 0x63, 0x41, 0x7F, 0x00,
  0x00, 0x00, 0x1C, 0x63, 0x63, 0x1D, 0x01, 0x06, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x0C, 0x38,
  0x00, 0x00, 0x02, 0x0C, 0x30, 0x30, 0x08, 0x06, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x7F, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x20, 0x18, 0x06, 0x06, 0x08, 0x30, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x5D, 0x5F, 0x40, 0x7F, 0x00,
  0x00, 0x00, 0x08, 0x36, 0x41, 0x7F, 0x41, 0x41, 0x00,
  0x00, 0x00, 0x7C, 0x23, 0x3E, 0x23, 0x21, 0x7E, 0x00,
  0x00, 0x00, 0x1E, 0x61, 0x40, 0x40, 0x40, 0x3F, 0x00,
  0x00, 0x00, 0x7C, 0x23, 0x21, 0x21, 0x21, 0x7E, 0x00,
  0x00, 0x00, 0x7F, 0x40, 0x7C, 0x40, 0x40, 0x7F, 0x00,
  0x00, 0x00, 0x7F, 0x40, 0x7E, 0x40, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x1E, 0x61, 0x40, 0x4F, 0x41, 0x3F, 0x00,
  0x00, 0x00, 0x41, 0x41, 0x7F, 0x41, 0x41, 0x41, 0x00,
  0x00, 0x00, 0x1C, 0x08, 0x08, 0x08, 0x08, 0x1C, 0x00,
  0x00, 0x00, 0x07, 0x02, 0x02, 0x02, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x41, 0x46, 0x58, 0x78, 0x44, 0x43, 0x00,
  0x00, 0x00, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7F, 0x00,
  0x00, 0x00, 0x41, 0x77, 0x5D, 0x49, 0x41, 0x41, 0x00,
  0x00, 0x00, 0x41, 0x61, 0x59, 0x4D, 0x43, 0x43, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x41, 0x41, 0x41, 0x7F, 0x00,
  0x00, 0x00, 0x7C, 0x43, 0x43, 0x7C, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x1C, 0x63, 0x41, 0x49, 0x49, 0x3E, 0x03,
  0x00, 0x00, 0x7E, 0x41, 0x7F, 0x58, 0x44, 0x43, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x38, 0x07, 0x01, 0x7F, 0x00,
  0x00, 0x00, 0x7F, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x41, 0x41, 0x41, 0x41, 0x41, 0x7F, 0x00,
  0x00, 0x00, 0x41, 0x41, 0x22, 0x36, 0x14, 0x08, 0x00,
  0x00, 0x00, 0x41, 0x41, 0x49, 0x49, 0x55, 0x77, 0x00,
  0x00, 0x00, 0x41, 0x22, 0x1C, 0x1C, 0x22, 0x63, 0x00,
  0x00, 0x00, 0x41, 0x63, 0x1C, 0x08, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x7F, 0x06, 0x0C, 0x18, 0x10, 0x7F, 0x00,
  0x00, 0x0E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0E,
  0x00, 0x00, 0x40, 0x20, 0x18, 0x0C, 0x02, 0x03, 0x00,
  0x00, 0x38, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x38,
  0x00, 0x1C, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F,
  0x00, 0x18, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x3E, 0x42, 0x7F, 0x00,
  0x00, 0x00, 0x40, 0x40, 0x7C, 0x42, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0x40, 0x3E, 0x00,
  0x00, 0x00, 0x02, 0x02, 0x3E, 0x42, 0x42, 0x3E, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7E, 0x7E, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x0E, 0x10, 0x7C, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x42, 0x42, 0x3E, 0x22,
  0x00, 0x00, 0x40, 0x40, 0x7E, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x22,
  0x00, 0x00, 0x40, 0x40, 0x46, 0x58, 0x68, 0x46, 0x00,
  0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0C, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x49, 0x49, 0x49, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x21, 0x21, 0x21, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7E, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x7C, 0x40,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x42, 0x42, 0x3E, 0x02,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x20, 0x20, 0x20, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7E, 0x38, 0x04, 0x7E, 0x00,
  0x00, 0x00, 0x08, 0x08, 0x3E, 0x08, 0x08, 0x0E, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x7F, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x22, 0x14, 0x1C, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x49, 0x49, 0x77, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x63, 0x1C, 0x14, 0x63, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x22, 0x1C, 0x30,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x0C, 0x10, 0x7F, 0x00,
  0x00, 0x06, 0x08, 0x08, 0x18, 0x18, 0x08, 0x08, 0x06,
  0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
  0x00, 0x30, 0x08, 0x08, 0x0C, 0x0C, 0x08, 0x08, 0x30,
  0x00, 0x79, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
  0x00, 0x00, 0x3E, 0x41, 0x06, 0x08, 0x00, 0x08, 0x00,
};
static const uint8_t ibm3483_14[256 * 14] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x24, 0x24, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x22, 0x22, 0x7F, 0x22, 0x22, 0x7F, 0x22, 0x22, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x3E, 0x49, 0x48, 0x38, 0x0E, 0x09, 0x7F, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x79, 0x4A, 0x32, 0x04, 0x08, 0x08, 0x10, 0x2F, 0x49, 0x06, 0x00,
  0x00, 0x00, 0x00, 0x30, 0x48, 0x48, 0x48, 0x30, 0x51, 0x4A, 0x44, 0x3A, 0x01, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0C, 0x02, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x20, 0x10, 0x08, 0x08, 0x08, 0x08, 0x08, 0x18, 0x20, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x49, 0x2A, 0x14, 0x2A, 0x49, 0x08, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x7F, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C, 0x18, 0x30,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00,
  0x00, 0x00, 0x00, 0x01, 0x02, 0x02, 0x04, 0x08, 0x08, 0x10, 0x20, 0x40, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x41, 0x41, 0x49, 0x49, 0x41, 0x63, 0x1C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x18, 0x28, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1E, 0x21, 0x41, 0x01, 0x02, 0x04, 0x08, 0x30, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x02, 0x04, 0x08, 0x1C, 0x02, 0x01, 0x43, 0x3C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x06, 0x0A, 0x12, 0x22, 0x42, 0x42, 0x7F, 0x02, 0x02, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x40, 0x40, 0x7C, 0x02, 0x01, 0x01, 0x03, 0x7C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x20, 0x40, 0x40, 0x5C, 0x62, 0x41, 0x63, 0x1C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x22, 0x1C, 0x22, 0x41, 0x41, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x41, 0x41, 0x23, 0x1D, 0x01, 0x03, 0x04, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C, 0x00, 0x00, 0x0C, 0x0C, 0x18, 0x30,
  0x00, 0x00, 0x00, 0x02, 0x04, 0x08, 0x10, 0x20, 0x20, 0x10, 0x0C, 0x02, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x20, 0x10, 0x08, 0x04, 0x02, 0x02, 0x04, 0x18, 0x20, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x4D, 0x55, 0x55, 0x5E, 0x40, 0x3F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x14, 0x22, 0x41, 0x41, 0x41, 0x7F, 0x41, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x22, 0x21, 0x22, 0x3C, 0x22, 0x21, 0x23, 0x7C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1E, 0x21, 0x40, 0x40, 0x40, 0x40, 0x40, 0x61, 0x1E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x22, 0x21, 0x21, 0x21, 0x21, 0x21, 0x23, 0x7C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x40, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x40, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x40, 0x40, 0x40, 0x7E, 0x40, 0x40, 0x40, 0x40, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1E, 0x21, 0x40, 0x40, 0x40, 0x4F, 0x41, 0x63, 0x1D, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x41, 0x7F, 0x41, 0x41, 0x41, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x1C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x42, 0x3C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x42, 0x44, 0x48, 0x50, 0x70, 0x48, 0x46, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x63, 0x55, 0x55, 0x49, 0x49, 0x41, 0x41, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x61, 0x61, 0x51, 0x49, 0x49, 0x45, 0x43, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x41, 0x41, 0x42, 0x7C, 0x40, 0x40, 0x40, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x41, 0x41, 0x41, 0x41, 0x49, 0x6F, 0x1C, 0x02, 0x01,
  0x00, 0x00, 0x00, 0x7E, 0x41, 0x41, 0x41, 0x7E, 0x50, 0x48, 0x46, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x40, 0x30, 0x08, 0x06, 0x01, 0x41, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x22, 0x22, 0x22, 0x14, 0x1C, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x41, 0x49, 0x49, 0x49, 0x55, 0x22, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x22, 0x22, 0x14, 0x08, 0x08, 0x14, 0x22, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x41, 0x41, 0x22, 0x14, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x02, 0x04, 0x04, 0x08, 0x08, 0x10, 0x30, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x0E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0E, 0x00,
  0x00, 0x00, 0x00, 0x40, 0x20, 0x20, 0x10, 0x08, 0x08, 0x04, 0x02, 0x01, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x38, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x38, 0x00,
  0x00, 0x00, 0x08, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00,
  0x00, 0x00, 0x10, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x02, 0x02, 0x3E, 0x42, 0x3F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x78, 0x44, 0x42, 0x42, 0x46, 0x78, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1E, 0x20, 0x40, 0x40, 0x60, 0x1E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x02, 0x02, 0x02, 0x1E, 0x22, 0x42, 0x42, 0x62, 0x1E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x7E, 0x40, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x0E, 0x10, 0x10, 0x7C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x66, 0x1A, 0x02, 0x22,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x5C, 0x62, 0x42, 0x42, 0x42, 0x42, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x08, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x02, 0x02, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x22,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x42, 0x44, 0x48, 0x50, 0x6C, 0x42, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x76, 0x49, 0x49, 0x49, 0x49, 0x49, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x21, 0x21, 0x21, 0x21, 0x21, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78, 0x44, 0x42, 0x42, 0x46, 0x78, 0x40, 0x40,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1E, 0x22, 0x42, 0x42, 0x62, 0x1E, 0x02, 0x02,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x21, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x42, 0x20, 0x18, 0x46, 0x3C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x3E, 0x08, 0x08, 0x08, 0x08, 0x06, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3D, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x41, 0x22, 0x22, 0x14, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x49, 0x5D, 0x22, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x22, 0x14, 0x08, 0x36, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x36, 0x08, 0x10, 0x20,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x02, 0x04, 0x08, 0x30, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x0E, 0x08, 0x08, 0x08, 0x10, 0x10, 0x08, 0x08, 0x08, 0x06, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
  0x00, 0x00, 0x00, 0x38, 0x08, 0x08, 0x08, 0x04, 0x04, 0x08, 0x08, 0x08, 0x30, 0x00,
  0x00, 0x00, 0x30, 0x4F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
};
static const uint8_t ibm3483_16[256 * 16] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x24, 0x24, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x22, 0x22, 0x7F, 0x22, 0x22, 0x7F, 0x22, 0x22, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x3E, 0x49, 0x48, 0x38, 0x0E, 0x09, 0x49, 0x3E, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x30, 0x49, 0x4A, 0x32, 0x04, 0x08, 0x08, 0x10, 0x26, 0x29, 0x49, 0x06, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x30, 0x48, 0x48, 0x48, 0x30, 0x51, 0x4A, 0x44, 0x44, 0x3A, 0x01, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x02, 0x04, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x04, 0x02, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x20, 0x10, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x10, 0x20, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x49, 0x2A, 0x14, 0x2A, 0x49, 0x08, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x7F, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C, 0x18, 0x30,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x02, 0x04, 0x08, 0x08, 0x10, 0x20, 0x20, 0x40, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1C, 0x22, 0x41, 0x41, 0x49, 0x49, 0x41, 0x41, 0x22, 0x1C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x18, 0x28, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1E, 0x21, 0x41, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x02, 0x04, 0x08, 0x1C, 0x02, 0x01, 0x01, 0x42, 0x3C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x06, 0x0A, 0x12, 0x22, 0x42, 0x42, 0x7F, 0x02, 0x02, 0x02, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x40, 0x40, 0x7C, 0x02, 0x01, 0x01, 0x01, 0x02, 0x7C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x10, 0x20, 0x40, 0x40, 0x5C, 0x62, 0x41, 0x41, 0x22, 0x1C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x22, 0x1C, 0x22, 0x41, 0x41, 0x41, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1C, 0x22, 0x41, 0x41, 0x23, 0x1D, 0x01, 0x01, 0x02, 0x04, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C, 0x00, 0x00, 0x00, 0x0C, 0x0C, 0x18, 0x30,
  0x00, 0x00, 0x00, 0x00, 0x02, 0x04, 0x08, 0x10, 0x20, 0x20, 0x10, 0x08, 0x04, 0x02, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x20, 0x10, 0x08, 0x04, 0x02, 0x02, 0x04, 0x08, 0x10, 0x20, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x4D, 0x55, 0x55, 0x5E, 0x40, 0x40, 0x3F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x14, 0x22, 0x41, 0x41, 0x41, 0x7F, 0x41, 0x41, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7C, 0x22, 0x21, 0x22, 0x3C, 0x22, 0x21, 0x21, 0x22, 0x7C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1E, 0x21, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x21, 0x1E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7C, 0x22, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x22, 0x7C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x40, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x40, 0x40, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x40, 0x40, 0x40, 0x7E, 0x40, 0x40, 0x40, 0x40, 0x40, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1E, 0x21, 0x40, 0x40, 0x40, 0x4F, 0x41, 0x41, 0x23, 0x1D, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x41, 0x7F, 0x41, 0x41, 0x41, 0x41, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1C, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x1C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x42, 0x42, 0x3C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x42, 0x44, 0x48, 0x50, 0x70, 0x48, 0x44, 0x42, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x63, 0x55, 0x55, 0x49, 0x49, 0x41, 0x41, 0x41, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x61, 0x61, 0x51, 0x49, 0x49, 0x45, 0x43, 0x43, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7C, 0x42, 0x41, 0x41, 0x42, 0x7C, 0x40, 0x40, 0x40, 0x40, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1C, 0x22, 0x41, 0x41, 0x41, 0x41, 0x49, 0x49, 0x26, 0x1C, 0x02, 0x01,
  0x00, 0x00, 0x00, 0x00, 0x7E, 0x41, 0x41, 0x41, 0x7E, 0x50, 0x48, 0x44, 0x42, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x40, 0x30, 0x08, 0x06, 0x01, 0x01, 0x41, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x22, 0x22, 0x22, 0x14, 0x14, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x41, 0x49, 0x49, 0x49, 0x55, 0x55, 0x22, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x22, 0x22, 0x14, 0x08, 0x08, 0x14, 0x22, 0x22, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x41, 0x41, 0x22, 0x14, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x02, 0x04, 0x04, 0x08, 0x08, 0x10, 0x10, 0x20, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x0E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0E, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x40, 0x20, 0x20, 0x10, 0x08, 0x08, 0x04, 0x02, 0x02, 0x01, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x38, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x38, 0x00,
  0x00, 0x00, 0x08, 0x14, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00,
  0x00, 0x00, 0x10, 0x08, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x02, 0x02, 0x3E, 0x42, 0x42, 0x3F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x78, 0x44, 0x42, 0x42, 0x42, 0x44, 0x78, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1E, 0x20, 0x40, 0x40, 0x40, 0x20, 0x1E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x02, 0x1E, 0x22, 0x42, 0x42, 0x42, 0x22, 0x1E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x7E, 0x40, 0x40, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0E, 0x10, 0x10, 0x7C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x42, 0x26, 0x1A, 0x02, 0x22,
  0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x5C, 0x62, 0x42, 0x42, 0x42, 0x42, 0x42, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x08, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x22,
  0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x42, 0x44, 0x48, 0x50, 0x68, 0x44, 0x42, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x76, 0x49, 0x49, 0x49, 0x49, 0x49, 0x49, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78, 0x44, 0x42, 0x42, 0x42, 0x44, 0x78, 0x40, 0x40,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1E, 0x22, 0x42, 0x42, 0x42, 0x22, 0x1E, 0x02, 0x02,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x21, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x42, 0x20, 0x18, 0x04, 0x42, 0x3C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x3E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x06, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3D, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x41, 0x22, 0x22, 0x14, 0x14, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x41, 0x41, 0x49, 0x49, 0x55, 0x22, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x22, 0x14, 0x08, 0x14, 0x22, 0x41, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x22, 0x14, 0x08, 0x10, 0x20,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x02, 0x04, 0x08, 0x10, 0x20, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x06, 0x08, 0x08, 0x08, 0x08, 0x10, 0x10, 0x08, 0x08, 0x08, 0x08, 0x06, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
  0x00, 0x00, 0x00, 0x30, 0x08, 0x08, 0x08, 0x08, 0x04, 0x04, 0x08, 0x08, 0x08, 0x08, 0x30, 0x00,
  0x00, 0x00, 0x30, 0x49, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x41, 0x41, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00, 0x00,
};
static const uint8_t ibm3472_8[256 * 8] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x10, 0x10, 0x10, 0x00, 0x00, 0x00,
  0x00, 0x44, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x20, 0x22, 0x7F, 0x22, 0x7F, 0x22, 0x20,
  0x00, 0x00, 0x7E, 0x50, 0x3E, 0x12, 0x7E, 0x00,
  0x00, 0x20, 0x51, 0x24, 0x08, 0x22, 0x45, 0x02,
  0x00, 0x20, 0x50, 0x50, 0x70, 0x4A, 0x4C, 0x30,
  0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x08, 0x10, 0x20, 0x20, 0x20, 0x10, 0x08,
  0x00, 0x00, 0x08, 0x0C, 0x04, 0x0C, 0x08, 0x00,
  0x00, 0x00, 0x10, 0x34, 0x18, 0x34, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x7E, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x18,
  0x00, 0x00, 0x00, 0x00, 0x3C, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10,
  0x00, 0x00, 0x01, 0x04, 0x08, 0x20, 0x40, 0x00,
  0x00, 0x3C, 0x42, 0x42, 0x52, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x30, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x3C, 0x42, 0x02, 0x0C, 0x10, 0x20, 0x7E,
  0x00, 0x3E, 0x04, 0x08, 0x1C, 0x02, 0x42, 0x3C,
  0x00, 0x04, 0x0A, 0x22, 0x42, 0x7E, 0x02, 0x00,
  0x00, 0x7E, 0x40, 0x40, 0x7C, 0x02, 0x02, 0x7C,
  0x00, 0x3C, 0x40, 0x40, 0x7C, 0x42, 0x42, 0x3C,
  0x00, 0x7E, 0x02, 0x0C, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x3C, 0x42, 0x42, 0x3C, 0x42, 0x42, 0x3C,
  0x00, 0x3C, 0x42, 0x42, 0x3E, 0x04, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x10, 0x10,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x08, 0x18,
  0x00, 0x04, 0x08, 0x20, 0x40, 0x20, 0x08, 0x04,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x7E, 0x00, 0x00,
  0x00, 0x20, 0x10, 0x0C, 0x02, 0x0C, 0x10, 0x20,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x3C, 0x42, 0x4E, 0x52, 0x4E, 0x40, 0x3E,
  0x00, 0x00, 0x2C, 0x42, 0x42, 0x7E, 0x42, 0x00,
  0x00, 0x7C, 0x42, 0x42, 0x7C, 0x42, 0x42, 0x7C,
  0x00, 0x1C, 0x20, 0x40, 0x40, 0x40, 0x20, 0x1C,
  0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7C,
  0x00, 0x7E, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x7E,
  0x00, 0x7E, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x00,
  0x00, 0x3C, 0x40, 0x40, 0x4E, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x00,
  0x00, 0x3C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x3C,
  0x00, 0x1C, 0x08, 0x08, 0x08, 0x08, 0x48, 0x30,
  0x00, 0x00, 0x4C, 0x50, 0x60, 0x50, 0x4C, 0x00,
  0x00, 0x00, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7E,
  0x00, 0x00, 0x66, 0x5A, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x62, 0x62, 0x52, 0x4E, 0x46, 0x00,
  0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x7C, 0x42, 0x42, 0x7C, 0x40, 0x40, 0x00,
  0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x4A, 0x3C,
  0x00, 0x7C, 0x42, 0x42, 0x7C, 0x48, 0x44, 0x00,
  0x00, 0x3C, 0x42, 0x40, 0x3C, 0x02, 0x42, 0x3C,
  0x00, 0x7E, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x42, 0x42, 0x24, 0x2C, 0x18, 0x00,
  0x00, 0x00, 0x42, 0x42, 0x52, 0x52, 0x5A, 0x24,
  0x00, 0x00, 0x42, 0x2C, 0x10, 0x2C, 0x42, 0x00,
  0x00, 0x00, 0x42, 0x2C, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x7E, 0x02, 0x04, 0x08, 0x20, 0x40, 0x7E,
  0x00, 0x1C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1C,
  0x00, 0x00, 0x40, 0x20, 0x08, 0x04, 0x01, 0x00,
  0x00, 0x38, 0x08, 0x08, 0x08, 0x08, 0x08, 0x38,
  0x00, 0x18, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E,
  0x00, 0x10, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x02, 0x7E, 0x42, 0x3E,
  0x00, 0x00, 0x40, 0x7C, 0x42, 0x42, 0x44, 0x78,
  0x00, 0x00, 0x00, 0x3C, 0x40, 0x40, 0x40, 0x3C,
  0x00, 0x00, 0x02, 0x3E, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x7C, 0x40, 0x3C,
  0x00, 0x0C, 0x10, 0x7C, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x46, 0x3A,
  0x00, 0x00, 0x40, 0x7C, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02,
  0x00, 0x00, 0x40, 0x4C, 0x50, 0x70, 0x4C, 0x00,
  0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x0C,
  0x00, 0x00, 0x00, 0x7E, 0x52, 0x52, 0x52, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x44, 0x78,
  0x00, 0x00, 0x00, 0x3E, 0x42, 0x42, 0x42, 0x3E,
  0x00, 0x00, 0x00, 0x5E, 0x60, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x60, 0x1C, 0x02, 0x3C,
  0x00, 0x00, 0x10, 0x3C, 0x10, 0x10, 0x10, 0x0C,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x24, 0x18, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x52, 0x5A, 0x24,
  0x00, 0x00, 0x00, 0x42, 0x2C, 0x18, 0x24, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x2C, 0x10,
  0x00, 0x00, 0x00, 0x7E, 0x0C, 0x10, 0x20, 0x7E,
  0x00, 0x0C, 0x10, 0x10, 0x30, 0x10, 0x10, 0x0C,
  0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
  0x00, 0x20, 0x10, 0x10, 0x0C, 0x10, 0x10, 0x20,
  0x00, 0x70, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x02, 0x0C, 0x08, 0x08, 0x08,
};
static const uint8_t ibm3472_9[256 * 9] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00, 0x00,
  0x00, 0x44, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x20, 0x22, 0x7F, 0x22, 0x22, 0x7F, 0x22, 0x20,
  0x00, 0x00, 0x7E, 0x50, 0x7C, 0x12, 0x12, 0x7E, 0x00,
  0x00, 0x20, 0x51, 0x62, 0x0C, 0x10, 0x22, 0x45, 0x02,
  0x00, 0x20, 0x50, 0x50, 0x70, 0x50, 0x4A, 0x4C, 0x30,
  0x00, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x08, 0x10, 0x10, 0x20, 0x20, 0x10, 0x10, 0x08,
  0x00, 0x00, 0x10, 0x08, 0x04, 0x04, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x10, 0x52, 0x3C, 0x3C, 0x52, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x7E, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x18,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10,
  0x00, 0x00, 0x01, 0x02, 0x0C, 0x10, 0x20, 0x40, 0x00,
  0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x10, 0x30, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x3C, 0x42, 0x02, 0x04, 0x08, 0x10, 0x20, 0x7E,
  0x00, 0x3E, 0x02, 0x0C, 0x1C, 0x02, 0x02, 0x42, 0x3C,
  0x00, 0x04, 0x0A, 0x12, 0x22, 0x42, 0x7E, 0x02, 0x00,
  0x00, 0x7E, 0x40, 0x40, 0x7C, 0x02, 0x02, 0x02, 0x7C,
  0x00, 0x3C, 0x40, 0x40, 0x7C, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x7E, 0x02, 0x04, 0x08, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x3C, 0x42, 0x42, 0x3C, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x3C, 0x42, 0x42, 0x3E, 0x02, 0x04, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x00, 0x00, 0x10, 0x10,
  0x00, 0x00, 0x00, 0x08, 0x08, 0x00, 0x00, 0x08, 0x18,
  0x00, 0x04, 0x08, 0x10, 0x20, 0x20, 0x10, 0x08, 0x04,
  0x00, 0x00, 0x00, 0x00, 0x7E, 0x00, 0x7E, 0x00, 0x00,
  0x00, 0x20, 0x10, 0x08, 0x04, 0x04, 0x08, 0x10, 0x20,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x3C, 0x42, 0x4E, 0x52, 0x52, 0x4E, 0x40, 0x3E,
  0x00, 0x00, 0x18, 0x24, 0x42, 0x7E, 0x42, 0x42, 0x00,
  0x00, 0x7C, 0x42, 0x42, 0x7C, 0x42, 0x42, 0x42, 0x7C,
  0x00, 0x1C, 0x22, 0x40, 0x40, 0x40, 0x40, 0x20, 0x1C,
  0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7C,
  0x00, 0x7E, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x40, 0x7E,
  0x00, 0x7E, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x40, 0x00,
  0x00, 0x3C, 0x42, 0x40, 0x40, 0x4E, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x3C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x3C,
  0x00, 0x1C, 0x08, 0x08, 0x08, 0x08, 0x08, 0x48, 0x30,
  0x00, 0x00, 0x44, 0x48, 0x60, 0x60, 0x50, 0x4C, 0x00,
  0x00, 0x00, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7E,
  0x00, 0x00, 0x42, 0x6E, 0x52, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x42, 0x62, 0x52, 0x4A, 0x46, 0x46, 0x00,
  0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x7C, 0x42, 0x42, 0x42, 0x7C, 0x40, 0x40, 0x00,
  0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x52, 0x4A, 0x3C,
  0x00, 0x7C, 0x42, 0x42, 0x42, 0x7C, 0x48, 0x44, 0x00,
  0x00, 0x3C, 0x42, 0x40, 0x30, 0x0C, 0x02, 0x42, 0x3C,
  0x00, 0x7E, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x42, 0x42, 0x42, 0x24, 0x18, 0x18, 0x00,
  0x00, 0x00, 0x42, 0x42, 0x42, 0x52, 0x52, 0x5A, 0x24,
  0x00, 0x00, 0x42, 0x24, 0x18, 0x18, 0x24, 0x42, 0x00,
  0x00, 0x00, 0x42, 0x24, 0x18, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x7E, 0x02, 0x02, 0x0C, 0x10, 0x20, 0x40, 0x7E,
  0x00, 0x1C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1C,
  0x00, 0x00, 0x40, 0x20, 0x10, 0x0C, 0x02, 0x01, 0x00,
  0x00, 0x38, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x38,
  0x00, 0x18, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E,
  0x00, 0x10, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x02, 0x3E, 0x42, 0x42, 0x3E,
  0x00, 0x00, 0x40, 0x78, 0x44, 0x42, 0x42, 0x44, 0x78,
  0x00, 0x00, 0x00, 0x3C, 0x40, 0x40, 0x40, 0x40, 0x3C,
  0x00, 0x00, 0x02, 0x3E, 0x42, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x7E, 0x40, 0x40, 0x3C,
  0x00, 0x0C, 0x10, 0x10, 0x7C, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x46, 0x3A,
  0x00, 0x00, 0x40, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02,
  0x00, 0x00, 0x40, 0x44, 0x48, 0x70, 0x50, 0x4C, 0x00,
  0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x0C,
  0x00, 0x00, 0x00, 0x6C, 0x52, 0x52, 0x52, 0x52, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x00, 0x78, 0x44, 0x42, 0x42, 0x44, 0x78,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x3E,
  0x00, 0x00, 0x00, 0x0C, 0x60, 0x40, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x40, 0x30, 0x0C, 0x02, 0x3C,
  0x00, 0x00, 0x10, 0x3C, 0x10, 0x10, 0x10, 0x10, 0x0C,
  0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x3C,
  0x00, 0x00, 0x00, 0x00, 0x42, 0x24, 0x24, 0x18, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x42, 0x52, 0x52, 0x5A, 0x24,
  0x00, 0x00, 0x00, 0x00, 0x24, 0x18, 0x18, 0x24, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x2C, 0x10,
  0x00, 0x00, 0x00, 0x7E, 0x04, 0x08, 0x10, 0x20, 0x7E,
  0x00, 0x0C, 0x10, 0x10, 0x30, 0x10, 0x10, 0x10, 0x0C,
  0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
  0x00, 0x20, 0x10, 0x10, 0x0C, 0x10, 0x10, 0x10, 0x20,
  0x00, 0x70, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
  0x00, 0x1C, 0x22, 0x42, 0x04, 0x08, 0x00, 0x08, 0x08,
};
static const uint8_t ibm3472_14[256 * 14] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x44, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x22, 0x22, 0x7F, 0x22, 0x22, 0x22, 0x22, 0x7F, 0x22, 0x22, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x52, 0x50, 0x50, 0x7E, 0x12, 0x12, 0x12, 0x7E, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x61, 0x52, 0x62, 0x04, 0x08, 0x10, 0x10, 0x27, 0x45, 0x02, 0x00,
  0x00, 0x00, 0x00, 0x70, 0x50, 0x50, 0x50, 0x70, 0x50, 0x52, 0x4C, 0x4A, 0x72, 0x00,
  0x00, 0x00, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x10, 0x10, 0x20, 0x20, 0x20, 0x20, 0x10, 0x10, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x08, 0x08, 0x04, 0x04, 0x04, 0x04, 0x08, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x52, 0x52, 0x34, 0x18, 0x18, 0x34, 0x52, 0x10, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x7E, 0x10, 0x10, 0x10, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x10,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x01, 0x02, 0x02, 0x04, 0x08, 0x10, 0x10, 0x20, 0x40, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x52, 0x52, 0x42, 0x42, 0x42, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x30, 0x50, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x02, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x04, 0x08, 0x10, 0x1C, 0x02, 0x02, 0x02, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x0E, 0x12, 0x12, 0x22, 0x42, 0x42, 0x42, 0x7E, 0x02, 0x02, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x40, 0x40, 0x40, 0x7C, 0x02, 0x02, 0x02, 0x02, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x40, 0x40, 0x40, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x02, 0x04, 0x08, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x3E, 0x02, 0x02, 0x0C, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x10,
  0x00, 0x00, 0x00, 0x0C, 0x10, 0x10, 0x20, 0x40, 0x40, 0x20, 0x10, 0x08, 0x04, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x20, 0x10, 0x08, 0x04, 0x02, 0x02, 0x04, 0x08, 0x10, 0x20, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x42, 0x4E, 0x52, 0x52, 0x52, 0x52, 0x4C, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x24, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x3E, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x22, 0x1E, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x40, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x40, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x40, 0x40, 0x40, 0x7E, 0x40, 0x40, 0x40, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x40, 0x40, 0x40, 0x40, 0x5E, 0x42, 0x42, 0x42, 0x3E, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x48, 0x70, 0x00,
  0x00, 0x00, 0x00, 0x44, 0x48, 0x50, 0x50, 0x60, 0x60, 0x50, 0x48, 0x44, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x66, 0x5A, 0x52, 0x52, 0x42, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x62, 0x62, 0x52, 0x52, 0x52, 0x4A, 0x46, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x40, 0x40, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x52, 0x4A, 0x3C, 0x02,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x50, 0x4C, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x40, 0x40, 0x30, 0x0C, 0x02, 0x02, 0x42, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x24, 0x24, 0x18, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x52, 0x52, 0x52, 0x52, 0x5A, 0x24, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x24, 0x18, 0x10, 0x10, 0x18, 0x24, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x24, 0x18, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x02, 0x02, 0x04, 0x08, 0x10, 0x10, 0x20, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x1C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1C,
  0x00, 0x00, 0x00, 0x00, 0x40, 0x20, 0x10, 0x10, 0x08, 0x04, 0x02, 0x01, 0x00, 0x00,
  0x00, 0x00, 0x38, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x38,
  0x00, 0x00, 0x10, 0x2C, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E,
  0x00, 0x00, 0x10, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7C, 0x02, 0x02, 0x02, 0x7E, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x78, 0x44, 0x42, 0x42, 0x42, 0x42, 0x44, 0x78, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x3E, 0x00,
  0x00, 0x00, 0x00, 0x02, 0x02, 0x3E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3E, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x7E, 0x40, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x10, 0x10, 0x7C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x46, 0x3A, 0x02,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x44, 0x48, 0x50, 0x50, 0x70, 0x48, 0x44, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1C, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x52, 0x52, 0x52, 0x52, 0x52, 0x52, 0x52, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x78, 0x44, 0x42, 0x42, 0x42, 0x42, 0x44, 0x78, 0x40,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3E, 0x02,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x52, 0x60, 0x40, 0x40, 0x40, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7C, 0x42, 0x40, 0x60, 0x10, 0x0C, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x7E, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1C, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x24, 0x2C, 0x18, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x52, 0x52, 0x52, 0x5A, 0x66, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x24, 0x18, 0x10, 0x2C, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x24, 0x18, 0x10, 0x10,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x06, 0x08, 0x10, 0x10, 0x10, 0x30, 0x10, 0x10, 0x10, 0x10, 0x08, 0x06,
  0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
  0x00, 0x00, 0x60, 0x10, 0x10, 0x10, 0x10, 0x0C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x60,
  0x00, 0x00, 0x70, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x08, 0x08, 0x00,
};
static const uint8_t ibm3472_16[256 * 16] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x44, 0x44, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x22, 0x22, 0x22, 0x7F, 0x22, 0x22, 0x22, 0x22, 0x7F, 0x22, 0x22, 0x22, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x7E, 0x52, 0x50, 0x50, 0x7E, 0x12, 0x12, 0x12, 0x52, 0x7E, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x60, 0x51, 0x52, 0x62, 0x04, 0x08, 0x10, 0x10, 0x22, 0x45, 0x45, 0x02, 0x00,
  0x00, 0x00, 0x00, 0x70, 0x50, 0x50, 0x50, 0x50, 0x70, 0x50, 0x52, 0x4A, 0x44, 0x4A, 0x72, 0x00,
  0x00, 0x00, 0x10, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x08, 0x10, 0x10, 0x10, 0x20, 0x20, 0x20, 0x20, 0x10, 0x10, 0x10, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x08, 0x08, 0x04, 0x04, 0x04, 0x04, 0x08, 0x08, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x10, 0x52, 0x52, 0x34, 0x18, 0x18, 0x34, 0x52, 0x52, 0x10, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x7E, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x10,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x02, 0x04, 0x08, 0x10, 0x10, 0x20, 0x40, 0x40, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x52, 0x52, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x30, 0x50, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x02, 0x02, 0x04, 0x08, 0x10, 0x10, 0x20, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x02, 0x04, 0x08, 0x10, 0x1C, 0x02, 0x02, 0x02, 0x42, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x06, 0x0A, 0x12, 0x12, 0x22, 0x42, 0x42, 0x42, 0x7E, 0x02, 0x02, 0x02, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x40, 0x40, 0x40, 0x40, 0x7C, 0x02, 0x02, 0x02, 0x02, 0x02, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x40, 0x40, 0x40, 0x40, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x02, 0x02, 0x04, 0x08, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x3E, 0x02, 0x02, 0x04, 0x08, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x10,
  0x00, 0x00, 0x00, 0x04, 0x08, 0x10, 0x10, 0x20, 0x40, 0x40, 0x20, 0x10, 0x10, 0x08, 0x04, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x20, 0x10, 0x10, 0x08, 0x04, 0x02, 0x02, 0x04, 0x08, 0x10, 0x10, 0x20, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x42, 0x42, 0x4E, 0x52, 0x52, 0x52, 0x52, 0x4E, 0x40, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x18, 0x24, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x1E, 0x22, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x22, 0x1E, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x40, 0x40, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x40, 0x40, 0x40, 0x40, 0x7E, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x40, 0x40, 0x40, 0x40, 0x5E, 0x42, 0x42, 0x42, 0x42, 0x3E, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x1E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x48, 0x48, 0x70, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x44, 0x48, 0x50, 0x50, 0x60, 0x60, 0x50, 0x50, 0x48, 0x44, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x66, 0x5A, 0x52, 0x52, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x62, 0x62, 0x52, 0x52, 0x52, 0x4A, 0x46, 0x46, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x40, 0x40, 0x40, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x52, 0x52, 0x4A, 0x3C, 0x02,
  0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x50, 0x48, 0x44, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x40, 0x40, 0x30, 0x0C, 0x02, 0x02, 0x42, 0x42, 0x3C, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x24, 0x24, 0x18, 0x18, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x52, 0x52, 0x52, 0x52, 0x52, 0x5A, 0x24, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x24, 0x18, 0x10, 0x10, 0x18, 0x24, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x24, 0x18, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x02, 0x02, 0x02, 0x04, 0x08, 0x10, 0x10, 0x20, 0x40, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x1C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1C,
  0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x20, 0x10, 0x10, 0x08, 0x04, 0x02, 0x02, 0x01, 0x00, 0x00,
  0x00, 0x00, 0x38, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x38,
  0x00, 0x00, 0x10, 0x18, 0x24, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E,
  0x00, 0x00, 0x10, 0x10, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7C, 0x02, 0x02, 0x02, 0x7E, 0x42, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x78, 0x44, 0x42, 0x42, 0x42, 0x42, 0x42, 0x44, 0x78, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x3E, 0x00,
  0x00, 0x00, 0x00, 0x02, 0x02, 0x02, 0x3E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3E, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x7E, 0x40, 0x40, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x1E, 0x10, 0x10, 0x10, 0x7C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x46, 0x3A, 0x02,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
  0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x44, 0x48, 0x50, 0x50, 0x70, 0x50, 0x48, 0x44, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1C, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x52, 0x52, 0x52, 0x52, 0x52, 0x52, 0x52, 0x52, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78, 0x44, 0x42, 0x42, 0x42, 0x42, 0x42, 0x44, 0x78, 0x40,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3E, 0x02,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x52, 0x60, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7C, 0x42, 0x40, 0x60, 0x10, 0x0C, 0x02, 0x42, 0x7C, 0x00,
  0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x7E, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1C, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x24, 0x24, 0x18, 0x18, 0x10, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x52, 0x52, 0x52, 0x52, 0x5A, 0x66, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x24, 0x18, 0x10, 0x18, 0x24, 0x42, 0x42, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x24, 0x18, 0x10, 0x10,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x02, 0x04, 0x08, 0x10, 0x10, 0x20, 0x40, 0x7E, 0x00,
  0x00, 0x00, 0x06, 0x08, 0x10, 0x10, 0x10, 0x10, 0x30, 0x10, 0x10, 0x10, 0x10, 0x10, 0x08, 0x06,
  0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
  0x00, 0x00, 0x60, 0x10, 0x10, 0x10, 0x10, 0x10, 0x0C, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x60,
  0x00, 0x00, 0x70, 0x52, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
  0x00, 0x00, 0x00, 0x1C, 0x22, 0x42, 0x42, 0x02, 0x04, 0x08, 0x08, 0x00, 0x00, 0x08, 0x08, 0x00,
};
static uint8_t cfgFont = 1; // 0 FabGL, 1 IBM 3483, 2 IBM 3472
enum { THEME_IBM=0, THEME_GREEN, THEME_AMBER, THEME_WHITE, THEME_COUNT };
static uint8_t cfgTheme=THEME_IBM;
static bool cfgAutoRecover=false; // optional, confirmed WiFi-outage recovery only
static const char* themeName(){
  switch(cfgTheme){
    case THEME_GREEN:return "Classic green";
    case THEME_AMBER:return "Amber style (VGA yellow)";
    case THEME_WHITE:return "Classic white";
    default:return "IBM color";
  }
}
static inline Color themeInk(){
  return cfgTheme==THEME_AMBER?Color::BrightYellow:cfgTheme==THEME_WHITE?Color::BrightWhite:Color::BrightGreen;
}
static inline Color themeColor(Color original){
  if(cfgTheme==THEME_IBM||original==Color::Black||original==Color::BrightBlack)return original;
  return themeInk();
}
static const char* fontName() { return cfgFont == 1 ? "IBM 3483" : cfgFont == 2 ? "IBM 3472" : "FabGL Standard"; }
static fabgl::FontInfo ibmTermFont, ibmMenuFont;
static const uint8_t* ibmFontData(int h) {
  if (cfgFont == 1) {
    switch (h) { case 16: return ibm3483_16; case 14: return ibm3483_14; case 9: return ibm3483_9; default: return ibm3483_8; }
  }
  switch (h) { case 16: return ibm3472_16; case 14: return ibm3472_14; case 9: return ibm3472_9; default: return ibm3472_8; }
}

static void layoutFonts() {
  pickFont(25, &menuFont, &menuFontH, &menuPitch);          // menus: 24 lines + 1
  pickFont(ROWS + 1, &termFont, &termFontH, &termPitch);    // terminal: screen rows + status line
  if (cfgFont) {
    ibmMenuFont = *menuFont;
    ibmMenuFont.data = ibmFontData(menuFontH);
    ibmMenuFont.chptr = nullptr;
    menuFont = &ibmMenuFont;
    ibmTermFont = *termFont;
    ibmTermFont.data = ibmFontData(termFontH);
    ibmTermFont.chptr = nullptr;
    termFont = &ibmTermFont;
  }
}

// menu = true: font for the setup menus; false: font for the 3270 screen
static void applyFont(bool menu) {
  menuSurfaceValid=false;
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
// Clock configuration: stable preset indices stored separately from CFG1
// backups. POSIX TZ rules apply daylight saving locally, without network I/O.
struct ClockZonePreset { const char* label; const char* rule; };
static const ClockZonePreset clockZones[]={
  {"GMT","GMT0"},
  {"Newfoundland","NST3:30NDT,M3.2.0/2,M11.1.0/2"},
  {"Atlantic","AST4ADT,M3.2.0/2,M11.1.0/2"},
  {"Eastern","EST5EDT,M3.2.0/2,M11.1.0/2"},
  {"Central","CST6CDT,M3.2.0/2,M11.1.0/2"},
  {"Mountain","MST7MDT,M3.2.0/2,M11.1.0/2"},
  {"Pacific","PST8PDT,M3.2.0/2,M11.1.0/2"},
  {"Alaska","AKST9AKDT,M3.2.0/2,M11.1.0/2"},
  {"Hawaii","HST10"},
  {"United Kingdom","GMT0BST,M3.5.0/1,M10.5.0/2"},
  {"Central Europe","CET-1CEST,M3.5.0/2,M10.5.0/3"},
  {"India","IST-5:30"},
  {"China / Singapore","CST-8"},
  {"Japan","JST-9"},
  {"Sydney","AEST-10AEDT,M10.1.0/2,M4.1.0/3"},
  {"New Zealand","NZST-12NZDT,M9.5.0/2,M4.1.0/3"}
};
constexpr int CLOCK_ZONE_COUNT=sizeof clockZones/sizeof clockZones[0];
static uint8_t cfgClockZone=0; // GMT; the setting is user-editable
static bool cfgClock12Hour=false; // 24-hour format by default
static bool clockNetworkOnline=false;
static uint32_t clockSampleAt=0;
static char clockTimeHms[12]="--:--:--";
static void clockApplyZone(){
  setenv("TZ",clockZones[cfgClockZone].rule,1);
  tzset();
  clockSampleAt=0;
}

// Screen saver flags/timer/style retain their original uint16 NVS layout.
// Style 1 formerly selected the moving logo, and now selects moving text.
enum { SAVER_BLANK=0, SAVER_TEXT=1, SAVER_MATRIX=2, SAVER_CLOCK=3, SAVER_STYLE_COUNT };
// Default preset: ten minutes, disabled; existing packed records stay compatible.
constexpr uint16_t SAVER_DEFAULT_PACKED=10U|(uint16_t(SAVER_CLOCK)<<11);
constexpr size_t SAVER_TEXT_MAX=32;
static const char SAVER_DEFAULT_TEXT[]="ESP3270";
static char cfgSaverText[SAVER_TEXT_MAX+1]="ESP3270";

// Bound the length, allow printable ASCII and reject an invisible all-space message.
static bool saverTextValid(const char* value) {
  if(!value)return false;
  bool visible=false;
  for(size_t i=0;i<=SAVER_TEXT_MAX;i++){
    const unsigned char c=value[i];
    if(!c)return visible;
    if(i==SAVER_TEXT_MAX||c<0x20||c>0x7e)return false;
    if(c!=' ')visible=true;
  }
  return false;
}
static bool cfgSaverOn = false;
static uint16_t cfgSaverMinutes = 10;
static uint8_t cfgSaverStyle = SAVER_CLOCK;

static uint16_t saverPackConfig() {
  return uint16_t(cfgSaverMinutes | (uint16_t(cfgSaverStyle)<<11) | (cfgSaverOn?0x2000U:0U));
}
static void saverLoadConfig(uint16_t packed) {
  const uint16_t minutes=packed&0x7ffU;
  const uint8_t style=(packed>>11)&3U;
  if((packed&0xc000U)||minutes<1||minutes>1439||style>=SAVER_STYLE_COUNT){
    cfgSaverOn=false;cfgSaverMinutes=10;cfgSaverStyle=SAVER_CLOCK;
    return;
  }
  cfgSaverMinutes=minutes;cfgSaverStyle=style;cfgSaverOn=(packed&0x2000U)!=0;
}
static const char* saverStyleName() {
  return cfgSaverStyle==SAVER_TEXT?"Moving text":cfgSaverStyle==SAVER_MATRIX?"Matrix rain":cfgSaverStyle==SAVER_CLOCK?"Digital clock":"Blank screen";
}
static void saverAdjustTime(bool hours,int direction) {
  int h=cfgSaverMinutes/60,m=cfgSaverMinutes%60;
  if(hours) h=(h+24+(direction<0?-1:1))%24;
  else m=(m+60+(direction<0?-1:1))%60;
  if(!h&&!m)m=hours?1:direction<0?59:1;
  cfgSaverMinutes=uint16_t(h*60+m);
}
static volatile bool chimeActive = false;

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

// Display input fields one cell left, including their cursor, without
// changing the actual 3270 field attribute or data buffer addresses.
static int visualCursor(int a) {
  int rowStart = a - a % COLS;
  // A field continuing from the previous row has no spare attribute cell.
  for (int p = a; p >= rowStart; --p) {
    if (fab[p] & 0x80) return (!(fab[p] & 0x20) && p < a) ? a - 1 : a;
  }
  return a;
}

static void setCursor(int a) {
  touch(cur); touch(visualCursor(cur));
  cur = ((a % N) + N) % N;
  touch(cur); touch(visualCursor(cur)); markOIA();
}

static void setStatus(const char* s) { connStatus = s; markOIA(); }
static void inhibit(const char* m) { strlcpy(oiaMsg, m, sizeof oiaMsg); markOIA(); }

static int decodeAddr(uint8_t b1, uint8_t b2) {
  int a;
  if ((b1 & 0xC0) == 0) a = ((b1 & 0x3F) << 8) | b2;    // 14-bit
  else                  a = ((b1 & 0x3F) << 6) | (b2 & 0x3F);   // 12-bit
  return a; // Host addresses are range-checked before executing a Write.
}

static uint8_t lastFAattr() {
  for (int a = N - 1; a >= 0; a--) if (isFA(a)) return fab[a] & 0x3F;
  return 0;
}

// index of FA governing cell a, or -1 for unformatted
static int fieldStart(int a) {
  // Scan contiguous spans instead of dividing for every buffer cell.
  for (int p = a; p >= 0; --p) if (isFA(p)) return p;
  for (int p = N - 1; p > a; --p) if (isFA(p)) return p;
  return -1;
}

// start of next unprotected field at/after 'from' (cell after its FA)
static int nextUnprot(int from) {
  int p = from;
  for (int k = 0; k < N; ++k) {
    if (isFA(p) && !(fab[p] & 0x20)) {
      int s = p + 1;
      if (s == N) s = 0;
      if (!isFA(s)) return s;
    }
    if (++p == N) p = 0;
  }
  return 0;
}

static int prevUnprot() {
  int p = cur;
  for (int k = 1; k < N; ++k) {
    if (--p < 0) p = N - 1;
    if (isFA(p) && !(fab[p] & 0x20)) {
      int s = p + 1;
      if (s == N) s = 0;
      if (!isFA(s) && s != cur) return s;
    }
  }
  return cur;
}

// distance from 'a' to last cell of its field
static int fieldTail(int a) {
  int p = a;
  for (int d = 0; d < N - 1; ++d) {
    if (++p == N) p = 0;
    if (isFA(p)) return d;
  }
  return N - 1;
}

static void putText(int row, int col, const char* s) {
  for (int a = row * COLS + col; *s && a < N; s++, a++) { chb[a] = A2E[(uint8_t)*s]; fab[a] = 0; }
}

// ---------------------------------------------------------------------------
// Telnet output
// ---------------------------------------------------------------------------
// Retry short TCP writes without repeating bytes already accepted.
// A failed record cannot safely be resumed on a new connection.
static bool tx(const uint8_t* d, size_t n) {
  size_t sent = 0;
  uint32_t lastProgress = millis();
  while (sent < n && netConnected()) {
    size_t count = netWrite(d + sent, n - sent);
    if (count > n - sent) break;
    if (count) {
      sent += count;
      lastProgress = millis();
    } else {
      if ((uint32_t)(millis() - lastProgress) >= 2000U) break;
      delay(1);
    }
  }
  if (sent == n) return true;
  ESP3270_LOGF("3270 TX failed: sent=%u requested=%u; closing connection\n", (unsigned)sent, (unsigned)n);
  inhibit("X TX FAILED");
  tn->lastCloseCause=TN_CLOSE_TX;
  netStop();
  return false;
}
static void txIAC(uint8_t cmd, uint8_t opt) { uint8_t b[3] = {T_IAC, cmd, opt}; tx(b, 3); }

// Stream a record in bounded chunks; only the final chunk contains EOR.
static void oBegin() { outLen = 0; outFailed = false; }
static bool oFlush() {
  if (outFailed) return false;
  if (outLen && !tx(outb, outLen)) { outFailed = true; return false; }
  outLen = 0;
  return true;
}
static void oAdd(uint8_t b) {
  if (outFailed) return;
  if (outLen == TX_CHUNK && !oFlush()) return;
  outb[outLen++] = b;
}
static bool oFinish() {
  oAdd(T_IAC);
  oAdd(T_EOR);
  return oFlush();
}
static void oData(uint8_t b) { oAdd(b); if (b == 0xFF) oAdd(0xFF); }
static void oAddr(int a) { oData(ADDR12[(a >> 6) & 0x3F]); oData(ADDR12[a & 0x3F]); }

// mode: 0 = short AID only, 1 = modified fields, 2 = whole buffer (Read Buffer)
static bool sendScreen(uint8_t aid, int mode) {
  oBegin();
  oData(aid);
  if (mode != 0) oAddr(cur);
  PROTOCOL_LOG("3270 TX: AID=%02X mode=%d cursor=%d row=%d col=%d screen=%dx%d\n", aid, mode, cur, cur / COLS + 1, cur % COLS + 1, ROWS, COLS);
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
          int count = 0, cells = 0, used = 0, blanks = 0;
          // Compatibility: omit trailing EBCDIC blank padding in modified
          // fields. Preserve embedded spaces and suppress nulls as before.
          for (int q = s; cells < N && !isFA(q); q = (q + 1) % N) {
            cells++;
            if (chb[q] == 0x40) blanks++;
            else if (chb[q] != 0) used = cells;
          }
          for (int k = 0; k < used; k++) {
            uint8_t b = chb[(s + k) % N];
            if (b) { oData(b); count++; }
          }
          PROTOCOL_LOG("3270 TX padding: blanks=%d usedCells=%d omittedTail=%d\n", blanks, used, cells - used);
          PROTOCOL_LOG("3270 TX field: FA=%d attr=%02X SBA=%d addr=%02X%02X cells=%d dataBytes=%d\n", a, fab[a] & 0x3F, s, ADDR12[(s >> 6) & 0x3F], ADDR12[s & 0x3F], cells, count);
        }
      }
    }
  } else if (mode == 2) {
    for (int a = 0; a < N; a++) {
      if (isFA(a)) { oData(0x1D); oData(ADDR12[fab[a] & 0x3F]); }
      else oData(chb[a]);
    }
  }
  if (!oFinish()) return false;
  PROTOCOL_LOG("3270 TX: record sent (including IAC EOR)\n");
  return true;
}

static void loginHostUpdated(){
  if(!tn->loginPhase)return;
  const uint32_t now=millis();
  if(!tn->loginScreenReady)tn->loginReadyAt=now;
  tn->loginWriteAt=now;tn->loginScreenReady=true;
}
static bool sendAID(uint8_t aid) {
  if (!netConnected()) { inhibit("X NOT CONNECTED"); return false; }
  bool shortRead = (aid == AID_CLEAR || aid == AID_PA1 || aid == AID_PA2 || aid == AID_PA3);
  if (aid == AID_CLEAR) { clearBuffer(); setCursor(0); markAll(); }
  const bool sent=sendScreen(aid, shortRead ? 0 : 1);
  if(sent){kbLocked = true; markOIA();}
  return sent;
}

// ---------------------------------------------------------------------------
// 3270 data stream (host -> terminal)
// ---------------------------------------------------------------------------
static inline void putCh(int a, uint8_t e) {
  if (fab[a] || chb[a] != e || xfg[a] != curFg || xhl[a] != curHl) {
    if (isFA(a)) markAll(); // Removing a field can change inherited attributes.
    else touch(a);
  }
  fab[a] = 0; chb[a] = e; xfg[a] = curFg; xhl[a] = curHl;
}

static void setFA(int a, uint8_t attr, uint8_t fg, uint8_t hl) {
  uint8_t newFA = 0x80 | (attr & 0x3F);
  if (fab[a] != newFA || xfg[a] != fg || xhl[a] != hl || chb[a]) markAll();
  fab[a] = newFA; chb[a] = 0; xfg[a] = fg; xhl[a] = hl;
}

// Validate all operands before changing any screen or keyboard state.
static bool validateHostWrite(const uint8_t* d, int dn) {
  if (dn < 2) {
    ESP3270_LOGL("3270 RX rejected: missing WCC");
    return false;
  }
  int i = 2;
  while (i < dn) {
    int offset = i;
    uint8_t order = d[i++];
    int need = 0;
    switch (order) {
      case 0x11: case 0x28: case 0x12: need = 2; break; // SBA, SA, EUA
      case 0x1D: case 0x08: need = 1; break; // SF, GE
      case 0x29: case 0x2C: // SFE, MF
        need = (i < dn) ? 1 + 2 * d[i] : 1;
        break;
      case 0x3C: // RA, optionally followed by GE and a character
        need = 3;
        if (dn - i >= 3 && d[i + 2] == 0x08) need = 4;
        break;
      default: break;
    }
    if (need > dn - i) {
      ESP3270_LOGF("3270 RX rejected: truncated order %02X at offset %d (need %d, have %d)\n",
                    order, offset, need, dn - i);
      return false;
    }
    if (order == 0x11 || order == 0x12 || order == 0x3C) { // SBA, EUA, RA
      const int address = decodeAddr(d[i], d[i + 1]);
      if (address >= N) {
        ESP3270_LOGF("3270 RX rejected: order %02X at offset %d address %02X%02X decodes to %d outside screen %d\n",
                      order, offset, d[i], d[i + 1], address, N);
        return false;
      }
    }
    i += need;
  }
  return true;
}

static void hostWrite(const uint8_t* d, int dn, bool erase) {
  if (!validateHostWrite(d, dn)) return;
  uint8_t wcc = d[1];
  PROTOCOL_LOG("3270 RX: WCC=%02X erase=%d screen=%d\n", wcc, erase, N);
  const int oldCur = cur;
  const bool oldLocked = kbLocked;
  const bool hadMessage = oiaMsg[0] != 0;
  if (erase) { clearBuffer(); cur = 0; markAll(); }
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
        if (i < dn) { PROTOCOL_LOG("3270 RX SF: address=%d attr=%02X\n", ba, d[i]); setFA(ba, d[i], 0, 0); }
        i++; ba = (ba + 1) % N; break;
      case 0x29: { // SFE
        int cnt = (i < dn) ? d[i] : 0; i++;
        uint8_t basic = 0, fg = 0, hl = 0;
        for (int k = 0; k < cnt && i + 1 < dn; k++, i += 2) {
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
          markAll(); // Field changes may affect subsequent rows.
          for (int k = 0; k < cnt; k++, i += 2) {
            uint8_t t = d[i], v = d[i + 1];
            if (t == 0xC0) fab[ba] = 0x80 | (v & 0x3F);
            else if (t == 0x41) xhl[ba] = v; else if (t == 0x42) xfg[ba] = v;
          }
        } else i += cnt * 2;
        ba = (ba + 1) % N; break;
      }
      case 0x13:  // IC
        cur = ba; PROTOCOL_LOG("3270 RX IC: cursor=%d\n", cur); break;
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
          else if (!(at & 0x20) && chb[ba]) { chb[ba] = 0; touch(ba); }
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
  PROTOCOL_LOG("3270 RX end: BA=%d cursor=%d\n", ba, cur);
  if (wcc & 0x02) kbLocked = false;
  if (wcc & 0x04) ringAlarm();
  if (oldCur != cur) { touch(oldCur); touch(cur); }
  if (oldCur != cur || oldLocked != kbLocked || hadMessage) markOIA();
  loginHostUpdated();
}

static void eraseAllUnprotected() {
  uint8_t at = lastFAattr();
  for (int a = 0; a < N; a++) {
    if (isFA(a)) { at = fab[a] & 0x3F; if (!(at & 0x20)) fab[a] &= ~1; }
    else if (!(at & 0x20)) chb[a] = 0;
  }
  setCursor(nextUnprot(0));
  kbLocked = false; markAll();
  loginHostUpdated();
}

// ---- structured fields: Query reply ----
static void oSF(const uint8_t* b, int n) {
  oData((n + 2) >> 8); oData((n + 2) & 0xFF);
  for (int i = 0; i < n; i++) oData(b[i]);
}

// Reply to a Read Partition Query: tell the host our screen size.
static void sendQueryReply() {
  oBegin();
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
  if (!oFinish()) return;
  PROTOCOL_LOG("WSF: sent query reply (%d x %d)\n", COLS, ROWS);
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
    else if (id == 0x03) { clearBuffer(); setCursor(0); markAll(); loginHostUpdated(); }               // Erase/Reset
    else if (id == 0x40 && len >= 5) processCommand(d + i + 4, len - 4);           // Outbound 3270DS
    i += len;
  }
}

static void processCommand(const uint8_t* d, int n) {
  if (n < 1) return;
  PROTOCOL_LOG("cmd 0x%02X len %d\n", d[0], n);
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

// ---------------------------------------------------------------------------
// Telnet input
// ---------------------------------------------------------------------------
static int optIdx(uint8_t o) { return o == O_BINARY ? 0 : o == O_TTYPE ? 1 : o == O_EOR ? 2 : -1; }

static void handleOption(uint8_t cmd, uint8_t opt) {
  PROTOCOL_LOG("telnet in: cmd %u opt %u\n", (unsigned)cmd, (unsigned)opt);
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
    if (!tx(r, n)) return;
    ESP3270_LOGF("telnet: sent terminal type %s\n", termType());
  }
}

// Never process a truncated TN3270 record.
static void appendRecordByte(uint8_t b) {
  if (recOverflow) return;
  if (recLen >= REC_MAX) {
    recOverflow = true;
    ESP3270_LOGF("3270 RX overflow: record exceeds %u bytes; discarding until EOR\n", (unsigned)REC_MAX);
    return;
  }
  if (recLen == recCapacity && !reserveRecord(min(REC_MAX, max(2048, recCapacity * 2)))) {
    recOverflow = true;
    recAllocationFailed = true;  // close after returning from the parser; never process partial data
    return;
  }
  rec[recLen++] = b;
}

static void telnetByte(uint8_t b) {
  switch (tstate) {
    case S_DATA:
      if (b == T_IAC) tstate = S_IAC;
      else appendRecordByte(b);
      break;
    case S_IAC:
      if (b == T_IAC) { appendRecordByte(0xFF); tstate = S_DATA; }
      else if (b == T_EOR) {
        if (!recOverflow) processCommand(rec, recLen);
        else ESP3270_LOGL("3270 RX: oversized record discarded");
        recLen = 0; recOverflow = false; tstate = S_DATA;
      }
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
  // Suppress typematic Alt+Tab repeats until the Tab key is released.
  // Ordinary Tab and all other repeated keys retain their original behavior.
  static bool altTabHeld=false,sshEscHeld=false,menuHotHeld=false;
  // Holding Alt+F12 must not open the menu and then dismiss it at the
  // keyboard typematic rate. An ordinary F12 is still sent to the host.
  if(k.vk==VK_F12){
    if(!k.down){menuHotHeld=false;return;}
    if(menuHotHeld)return;
    if(KALT(k))menuHotHeld=true;
  }
  // F1 is local only in the manager/help; suppress repeats until release
  // while preserving normal PF1/SSH function-key behavior in terminals.
  static bool menuHelpHeld=false;
  if(k.vk==VK_F1){
    if(!k.down){menuHelpHeld=false;return;}
    if(menuHelpHeld)return;
    if(menuMode&&!KALT(k)&&!k.CTRL)menuHelpHeld=true;
  }
  static bool menuEnterHeld=false;
  if(k.vk==VK_RETURN||k.vk==VK_KP_ENTER){
    if(!k.down){menuEnterHeld=false;return;}
    if(menuMode)menuEnterHeld=true;
    else if(menuEnterHeld&&!foregroundSsh)return;
  }
  if(k.vk==VK_ESCAPE){
    if(!k.down){sshEscHeld=false;return;}
    // Escape is a toggle in Hercules; a held key must not toggle twice.
    // A deliberate new press after key-up is still transmitted normally.
    if(!menuMode&&foregroundSsh){if(sshEscHeld)return;sshEscHeld=true;}
  }
  if(k.vk==VK_TAB){
    if(!k.down){altTabHeld=false;return;}
    if(KALT(k)){if(altTabHeld)return;altTabHeld=true;}
  }
  if (!k.down) return;
  if (routeSessionKey(k)) return;
  if (menuMode) { menuKey(k); return; }
  if ((KALT(k) && k.vk == VK_F12) || (k.CTRL && KALT(k) && k.vk == VK_W)) { openMenu(); return; }
  if (!sessionUp) return; // no application input before TLS pin verification
  // Modifier-only events (e.g. Alt before Alt+Tab) must not cancel replay.
  const bool terminalInput=(k.vk>=VK_F1&&k.vk<=VK_F12)||
    (KALT(k)&&(k.vk==VK_1||k.vk==VK_2||k.vk==VK_3))||
    k.vk==VK_RETURN||k.vk==VK_KP_ENTER||k.vk==VK_RCTRL||k.vk==VK_LCTRL||
    k.vk==VK_ESCAPE||k.vk==VK_PAGEUP||k.vk==VK_PAGEDOWN||
    k.vk==VK_LEFT||k.vk==VK_RIGHT||k.vk==VK_UP||k.vk==VK_DOWN||
    k.vk==VK_TAB||k.vk==VK_HOME||k.vk==VK_END||k.vk==VK_INSERT||
    k.vk==VK_DELETE||k.vk==VK_BACKSPACE||
    (!k.CTRL&&!KALT(k)&&k.ASCII>=0x20&&k.ASCII<0x7f);
  if(tn->loginPhase&&terminalInput){
    ESP3270_LOGF("Auto-login #%d: cancelled by terminal input\n",tnIndex()+1);
    cancelTnLogin();
  }
  cursorOn = true;
  if (k.vk == VK_LCTRL) {
    kbLocked = false; insertMode = false; oiaMsg[0] = 0; markOIA(); startKeyClick(); return;
  }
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

// Cache colours only within a render pass; menus and other drawing code
// may change the canvas state between passes.
static int renderPen = -1, renderBrush = -1;
static void renderColors(Color fg, Color bg) {
  if (renderPen != int(fg)) { canvas.setPenColor(fg); renderPen = int(fg); }
  if (renderBrush != int(bg)) { canvas.setBrushColor(bg); renderBrush = int(bg); }
}

static void flushRun(int x, int y, char* s, int n, Color fg, Color bg, bool ul) {
  if (n <= 0) return;
  s[n] = 0;
  renderColors(fg, bg);
  canvas.drawText(x, y + glyphOff, s);       // glyph cells paint their own background, so the row never goes blank
  fillGaps(x, y, n * CELL_W);
  if (ul) canvas.drawLine(x, y + glyphOff + curFontH - 1, x + n * CELL_W - 1, y + glyphOff + curFontH - 1);
}

// Format an endpoint within a fixed-width status field, preserving the port.
static void formatEndpoint(char* out, size_t n, const char* host, uint16_t port) {
  if (!n) return;
  out[0] = 0;
  if (!host[0]) return;
  char suffix[8];
  snprintf(suffix, sizeof suffix, ":%u", (unsigned)port);
  const size_t hostLen = strlen(host), portLen = strlen(suffix);
  if (hostLen + portLen < n) {
    snprintf(out, n, "%s%s", host, suffix);
  } else if (n > portLen + 4) {
    snprintf(out, n, "%.*s...%s", (int)(n - 1 - portLen - 3), host, suffix);
  } else {
    snprintf(out, n, "%s", suffix);
  }
}

static void buildOiaText(char* s) {
  memset(s, ' ', COLS); s[COLS] = 0;
  auto put = [&](int col, int width, const char* t) {
    int end = col + width;
    for (; *t && col < end && col < COLS; ++t, ++col) s[col] = *t;
  };
  // Give host:port its own field even during input errors.
  if (oiaMsg[0]) put(0, 23, oiaMsg);
  else {
    char model[20];snprintf(model,sizeof model,"#%d %s %.6s",tnIndex()+1,cfgTls?"TLS":"TCP",termType()+4);
    put(0, 14, model);
    if (kbLocked) put(14, 9, "X SYSTEM");
  }
  // Reserve seconds and optional AM/PM; shorten the hostname, never its port.
  const int endpointWidth=cfgClock12Hour?17:20;
  char endpoint[21];
  formatEndpoint(endpoint, endpointWidth+1, cfgHost, cfgPort);
  if (endpoint[0]) {
    put(24, endpointWidth, endpoint);
    const int used = (int)strlen(endpoint);
    if (used <= endpointWidth-9) put(24 + used + 1, endpointWidth-1-used, "Alt+F12");
  } else {
    put(24, endpointWidth, "Alt+F12=Setup");
  }
  put(cfgClock12Hour?42:45, cfgClock12Hour?11:8, clockTimeHms); // ends at column 52
  if (insertMode) put(54, 3, "INS");
  else if (sshSessionUsable()) put(54, 3, "SSH");
  put(58,13,tn->loginPhase?(tn->loginWaitReason?"AUTO WAIT":"AUTO LOGIN"):connStatus);
  char pos[12];
  snprintf(pos, sizeof pos, "%03d/%03d", cur / COLS + 1, cur % COLS + 1);
  put(72, 7, pos);
}

static void render(bool budgeted) {
  if(saverActive)return;
  bool any = false;
  for (int i = 0; i <= ROWS; i++) if (dirty[i]) { any = true; break; }
  if (!any) return;
  renderPen = renderBrush = -1;
  const uint32_t passStart = micros();
  constexpr uint32_t RENDER_BUDGET_US = 5000;
  static int nextRow = 0;
  if (nextRow >= ROWS) nextRow = 0;

  uint8_t fattr = 0, ffg = 0, fhl = 0;
  const int startRow = budgeted ? nextRow : 0;
  // Reconstruct inherited field attributes from the current host buffer.
  for (int i = 0, a = (startRow * COLS + N - 1) % N; i < N; ++i, a = (a ? a - 1 : N - 1))
    if (isFA(a)) { fattr = fab[a] & 0x3F; ffg = xfg[a]; fhl = xhl[a]; break; }

  const int displayCur = visualCursor(cur);
  char line[COLS + 1];
  char cch[COLS]; Color cfg[COLS], cbg[COLS]; bool cul[COLS];
  for (int step = 0; step < ROWS; ++step) {
    const int r = (startRow + step) % ROWS;
    if (budgeted && step && micros() - passStart >= RENDER_BUDGET_US) { nextRow = r; break; }
    nextRow = (r + 1) % ROWS;
    bool dr = dirty[r];
    bool fieldInRow = false;
    uint32_t h = 2166136261u;
    for (int c = 0; c < COLS; c++) {
      int a = r * COLS + c;
      bool fa = isFA(a);
      if (fa) { fattr = fab[a] & 0x3F; ffg = xfg[a]; fhl = xhl[a]; fieldInRow = true; }
      if (!dr) continue;
      const bool shiftInput = fieldInRow && !(fattr & 0x20);

      bool hidden = fa || (((fattr >> 2) & 3) == 3);
      uint8_t cc = (!fa && xfg[a]) ? xfg[a] : ffg;
      uint8_t hl = (!fa && xhl[a]) ? xhl[a] : fhl;
      Color fg = cc ? mapColor(cc) : defaultColor(fattr);
      Color bg = Color::Black;
      char ch = hidden ? ' ' : (chb[a] ? (char)E2A[chb[a]] : ' ');
      bool ul = (hl == 0xF4);
      bool inv = (hl == 0xF2) ^ flashOn;
      if (inv) { Color t = fg; fg = (bg == Color::Black && fg == Color::Black) ? Color::White : bg; bg = t; }

      // Input data and cursor must use the same screen-cell mapping.
      // Borrow the next data cell only within an unprotected field and row.
      if (shiftInput) {
        int next = a + 1;
        if (c + 1 < COLS && !isFA(next)) {
          uint8_t nc = xfg[next] ? xfg[next] : ffg;
          uint8_t nh = xhl[next] ? xhl[next] : fhl;
          fg = nc ? mapColor(nc) : defaultColor(fattr);
          bg = Color::Black;
          ch = (((fattr >> 2) & 3) == 3) ? ' ' : (chb[next] ? (char)E2A[chb[next]] : ' ');
          ul = nh == 0xF4;
          if ((nh == 0xF2) ^ flashOn) { Color t = fg; fg = bg; bg = t; }
        } else if (c != 0 || fa) {
          // Vacated cell is not part of the displayed input field.
          ch = ' ';
          ul = false;
          bg = Color::Black;
        }
      }
      // Non-display fields must conceal highlighting as well as data.
      // Attribute cells are blank unless replaced by visible input data.
      bool borrowed = shiftInput
                      && c + 1 < COLS && !isFA(a + 1);
      if (((fattr >> 2) & 3) == 3 || (fa && !borrowed)) {
        ch = ' ';
        ul = false;
        bg = Color::Black;
      }
      // Map the final inverse-video colors, leaving the hidden-field and
      // host attribute logic intact. No palette or SSH renderer changes.
      if(cfgTheme!=THEME_IBM){fg=themeColor(fg);bg=themeColor(bg);}
      cch[c] = ch; cfg[c] = fg; cbg[c] = bg; cul[c] = ul;
      h = (h ^ (uint8_t)ch) * 16777619u;
      h = (h ^ (uint8_t)fg) * 16777619u;
      h = (h ^ (uint8_t)bg) * 16777619u;
      h = (h ^ (ul ? 1u : 0u)) * 16777619u;
      h = (h ^ ((a == displayCur && cursorOn) ? 1u : 0u)) * 16777619u;
    }
    if (!dr) continue;
    dirty[r] = false;
    if (rowValid[r] && rowHash[r] == h) continue;      // this row looks exactly as it did: don't redraw it
    const bool full = !rowValid[r] || !paintedGlyph || !paintedStyle;
    rowHash[r] = h; rowValid[r] = true;

    int runLen = 0, runX = 0;
    Color runFg = Color::White, runBg = Color::Black; bool runUl = false;
    const int y = VGA_Y0 + r * CELL_H;
    for (int c = 0; c < COLS; c++) {
      const int a = r * COLS + c;
      const bool cursor = cursorOn && a == displayCur;
      const uint16_t style = uint16_t(uint8_t(cfg[c])) | (uint16_t(uint8_t(cbg[c])) << 4)
                           | (cul[c] ? 0x100 : 0) | (cursor ? 0x200 : 0);
      const bool changed = full || paintedGlyph[a] != uint8_t(cch[c]) || paintedStyle[a] != style;
      if (runLen && (!changed || cursor || cfg[c] != runFg || cbg[c] != runBg || cul[c] != runUl)) {
        flushRun(runX, y, line, runLen, runFg, runBg, runUl);
        runLen = 0;
      }
      if (!changed) continue;
      if (paintedGlyph && paintedStyle) { paintedGlyph[a] = uint8_t(cch[c]); paintedStyle[a] = style; }
      if (cursor) {
        Color fg = cbg[c], bg = cfg[c];
        if (fg == Color::Black && bg == Color::Black) bg = themeColor(Color::White);
        const int x = c * CELL_W;
        // Opaque glyph drawing plus fillGaps covers the entire cursor cell.
        char glyph[2] = {cch[c], 0};
        flushRun(x, y, glyph, 1, fg, bg, cul[c]);
        continue;
      }
      if (!runLen) { runX = c * CELL_W; runFg = cfg[c]; runBg = cbg[c]; runUl = cul[c]; }
      line[runLen++] = cch[c];
    }
    flushRun(runX, y, line, runLen, runFg, runBg, runUl);
  }

  // Always service the status line so continuous host updates cannot starve it.
  if (dirty[ROWS]) {
    char s[COLS + 1];
    buildOiaText(s);
    uint32_t h = 2166136261u;
    for (int i = 0; i < COLS; ++i) h = (h ^ (uint8_t)s[i]) * 16777619u;
    if (!rowValid[ROWS] || rowHash[ROWS] != h) {
      renderColors(cfgTheme==THEME_IBM?Color::BrightWhite:Color::Black,
                   cfgTheme==THEME_IBM?Color::Blue:themeInk());
      int oy = VGA_Y0 + ROWS * CELL_H;
      canvas.drawText(0, oy + glyphOff, s);
      fillGaps(0, oy, COLS * CELL_W);
      rowHash[ROWS] = h; rowValid[ROWS] = true;
    }
    dirty[ROWS] = false;
  }
  if (g_trace) ESP3270_LOGL("render: done");
  g_trace = false;
}

// ---------------------------------------------------------------------------
// Network service
// ---------------------------------------------------------------------------
static void onConnected() {
  ESP3270_LOGL("net: host connected");
  netConnAt = millis(); netRx = 0; netProbed = false;
  tn->lastCloseCause=TN_CLOSE_NONE;tn->lastBackgroundPoll=0;
  tlsPollingIdle = false; tlsEmptyPollAt = 0;
  memset(locOn, 0, sizeof locOn); memset(remOn, 0, sizeof remOn);
  tstate = S_DATA; recLen = 0; recOverflow = false; recAllocationFailed = false;
  clearBuffer(); cur = 0; kbLocked = true; insertMode = false;
  putText(0, 0, "TN3270 connected - waiting for host...");
  setStatus(cfgTls ? "TLS ONLINE" : "ONLINE"); markAll();
}

// ---------------------------------------------------------------------------
// Session state
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// Saved configuration: WiFi + list of host connections
// ---------------------------------------------------------------------------
constexpr int MAXCONN = 12; // room for both defaults plus all ten v2.16 profiles
struct SavedConn { char name[24]; char host[64]; uint16_t port; bool tls; };
static SavedConn* saved=nullptr;
static int connCount = 0;
static int lastConn = -1;   // index of the connection used last (-1 = none yet)
static bool profileMigrationFailed = false;

// Move an exact matching profile (including its transport) to target, or insert
// it. Adjust lastConn as entries shift, so a previously-used endpoint stays selected.
static bool ensureDefaultConnection(int target, const char* name, const char* host,
                                    uint16_t port, bool tls) {
  if (target < 0 || target > connCount || target >= MAXCONN) return false;
  int match = -1;
  for (int i = target; i < connCount; ++i) {
    if (!strcasecmp(saved[i].host, host) && saved[i].port == port && saved[i].tls == tls) {
      match = i; break;
    }
  }
  if (match < 0) {
    if (connCount >= MAXCONN) return false;
    for (int i = connCount; i > target; --i) saved[i] = saved[i - 1];
    ++connCount;
    if (lastConn >= target) ++lastConn;
    saved[target] = SavedConn{};
    strlcpy(saved[target].host, host, sizeof saved[target].host);
    saved[target].port = port;
    saved[target].tls = tls;
  } else if (match != target) {
    SavedConn c = saved[match];
    for (int i = match; i > target; --i) saved[i] = saved[i - 1];
    saved[target] = c;
    if (lastConn == match) lastConn = target;
    else if (lastConn >= target && lastConn < match) ++lastConn;
  }
  strlcpy(saved[target].name, name, sizeof saved[target].name);
  return true;
}

// Defer menu preference writes until adjustment stops or the menu closes.
static bool settingsPending = false, settingsSaveFailed = false;
static bool configStoreReady = false;
static uint32_t settingsChangedAt = 0;
static void queueSettingsSave() {
  settingsPending = true;
  settingsChangedAt = millis();
}
static void flushSettings() {
  if (!settingsPending) return;
  bool ok = true;
  if (prefs.getUChar("rows", 32) != (uint8_t)cfgRows)
    if (!prefs.putUChar("rows", (uint8_t)cfgRows)) ok = false;
  if (prefs.getUChar("termfont", 1) != cfgFont)
    if (!prefs.putUChar("termfont", cfgFont)) ok = false;
  if (prefs.getUChar("theme", THEME_IBM) != cfgTheme)
    if (!prefs.putUChar("theme", cfgTheme)) ok = false;
  if(prefs.getBool("recover",false)!=cfgAutoRecover)
    if(!prefs.putBool("recover",cfgAutoRecover))ok=false;
  if(prefs.getUChar("clocktz",0)!=cfgClockZone)
    if(!prefs.putUChar("clocktz",cfgClockZone))ok=false;
  if(prefs.getBool("clock12",false)!=cfgClock12Hour)
    if(!prefs.putBool("clock12",cfgClock12Hour))ok=false;
  if (prefs.getUChar("alarm", 0) != (uint8_t)cfgAlarm)
    if (!prefs.putUChar("alarm", (uint8_t)cfgAlarm)) ok = false;
  if (prefs.getBool("keyclick", true) != cfgKeyClick)
    if (!prefs.putBool("keyclick", cfgKeyClick)) ok = false;
  if (prefs.getUShort("kcfreq", 450) != cfgKeyClickHz)
    if (!prefs.putUShort("kcfreq", cfgKeyClickHz)) ok = false;
  if (prefs.getUChar("kcdur", 6) != cfgKeyClickMs)
    if (!prefs.putUChar("kcdur", cfgKeyClickMs)) ok = false;
  if (prefs.getUChar("kcv", 100) != cfgKeyClickVolume)
    if (!prefs.putUChar("kcv", cfgKeyClickVolume)) ok = false;
  if (prefs.getUChar("bellv", 100) != cfgBellVolume)
    if (!prefs.putUChar("bellv", cfgBellVolume)) ok = false;
  const uint16_t saverPacked=saverPackConfig();
  if(prefs.getUShort("saver",SAVER_DEFAULT_PACKED)!=saverPacked)
    if(!prefs.putUShort("saver",saverPacked))ok=false;
  settingsPending = !ok;
  if(settingsSaveFailed!=!ok){settingsSaveFailed=!ok;menuDirty=true;}
  settingsChangedAt = millis();
  if (!ok) ESP3270_LOGL("Configuration save failed; will retry in setup menu");
}

static bool saveConns() {
  char k[8];
  for (int i = 0; i < connCount; i++) {
    // When enabling TLS, commit the no-plaintext policy BEFORE the endpoint.
    // When disabling TLS, commit that explicit choice only AFTER the endpoint.
    if (saved[i].tls) {
      snprintf(k, sizeof k, "t%d", i);
      if (!prefs.putBool(k, true)) return false;
    }
    snprintf(k, sizeof k, "n%d", i); if (!prefs.putString(k, saved[i].name)) return false;
    snprintf(k, sizeof k, "h%d", i); if (!prefs.putString(k, saved[i].host)) return false;
    snprintf(k, sizeof k, "p%d", i); if (!prefs.putUShort(k, saved[i].port)) return false;
    if (!saved[i].tls) {
      snprintf(k, sizeof k, "t%d", i);
      if (!prefs.putBool(k, false)) return false;
    }
  }
  return prefs.putUChar("cn", (uint8_t)connCount) != 0;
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
  if (lastConn < 0 || lastConn >= connCount) lastConn = -1;
  { int r = prefs.getUChar("rows", 32); cfgRows = (r == 24 || r == 32 || r == 43) ? r : 32; }   // default: 32 rows (IBM-3278-3-E)
  cfgFont = prefs.getUChar("termfont", 1); if (cfgFont > 2) cfgFont = 1;
  cfgTheme=prefs.getUChar("theme",THEME_IBM);if(cfgTheme>=THEME_COUNT)cfgTheme=THEME_IBM;
  cfgAutoRecover=prefs.getBool("recover",false);
  cfgClockZone=prefs.getUChar("clocktz",0);
  if(cfgClockZone>=CLOCK_ZONE_COUNT)cfgClockZone=0;
  cfgClock12Hour=prefs.getBool("clock12",false);
  clockApplyZone();
  cfgAlarm = (prefs.getUChar("alarm", 0) == 1) ? 1 : 0;
  cfgKeyClick = prefs.getBool("keyclick", true);  // older configurations default to ON
  { uint16_t hz = prefs.getUShort("kcfreq", 450); cfgKeyClickHz = (hz >= 100 && hz <= 2000) ? hz : 450; }
  { uint8_t ms = prefs.getUChar("kcdur", 6); cfgKeyClickMs = (ms >= 2 && ms <= 20) ? ms : 6; }
  { uint8_t v = prefs.getUChar("kcv", 100); cfgKeyClickVolume = (v <= 100) ? v : 100; }
  { uint8_t v = prefs.getUChar("bellv", 100); cfgBellVolume = (v <= 100) ? v : 100; }
  saverLoadConfig(prefs.getUShort("saver",SAVER_DEFAULT_PACKED));
  {
    String savedText=prefs.getString("savtext",SAVER_DEFAULT_TEXT);
    strlcpy(cfgSaverText,saverTextValid(savedText.c_str())?savedText.c_str():SAVER_DEFAULT_TEXT,sizeof cfgSaverText);
  }
  // One-time migration only. After this point, 150 Hz / 4 ms is a valid
  // deliberate preference, including when restored from a backup.
  if(!prefs.getBool("kc_migrated",false)){
    bool migrated=true;
    if(cfgKeyClickHz==150&&cfgKeyClickMs==4){
      cfgKeyClickHz=450;cfgKeyClickMs=6;
      migrated=prefs.putUShort("kcfreq",cfgKeyClickHz)&&prefs.putUChar("kcdur",cfgKeyClickMs);
    }
    if(migrated)prefs.putBool("kc_migrated",true);
  }
  char k[8];
  for (int i = 0; i < connCount; i++) {
    snprintf(k, sizeof k, "n%d", i); String n = prefs.getString(k, "");
    snprintf(k, sizeof k, "h%d", i); String h = prefs.getString(k, "");
    snprintf(k, sizeof k, "p%d", i);
    strlcpy(saved[i].name, n.c_str(), sizeof saved[i].name);
    strlcpy(saved[i].host, h.c_str(), sizeof saved[i].host);
    saved[i].port = prefs.getUShort(k, 3270);
    snprintf(k, sizeof k, "t%d", i); saved[i].tls = prefs.getBool(k, false);
  }
  bool renamed = false;                // built-in entry used to be called "Moshix" / "Moshix BBS"
  for (int i = 0; i < connCount; i++)
    if ((!strcmp(saved[i].name, "Moshix") || !strcmp(saved[i].name, "Moshix BBS")) &&
        !strcmp(saved[i].host, "www.moshix.tech") && saved[i].port == 2300) {
      strlcpy(saved[i].name, "Forum3270", sizeof saved[i].name);
      renamed = true;
    }
  if (renamed) saveConns();
  if (connCount == 0 && !prefs.getBool("seed_v216", false) && !prefs.getBool("seed_v30", false)) { // migrate the single host saved by older builds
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

  // One-time v3.0 profile ordering. Correct the untouched v2.16 default,
  // without replacing edited/custom profiles or moving certificate pins.
  if (!prefs.getBool("seed_v30", false)) {
    bool wasOldDefaultSelected = false;
    if (prefs.getBool("seed_v216", false) && connCount > 0 &&
        !strcmp(saved[0].name, "MOSHIX") &&
        !strcasecmp(saved[0].host, "www.moshix.com") &&
        saved[0].port == 2023 && saved[0].tls) {
      wasOldDefaultSelected = (lastConn == 0);
      for (int i = 0; i + 1 < connCount; ++i) saved[i] = saved[i + 1];
      --connCount;
      if (lastConn >= 0) --lastConn;
    }
    bool first = ensureDefaultConnection(0, "Forum3270", "www.moshix.tech", 2023, true);
    bool second = first && ensureDefaultConnection(1, "Forum3270", "www.moshix.tech", 2300, false);
    if (first && wasOldDefaultSelected) lastConn = 0;
    // Pins are keyed by endpoint; the new host needs its own verified pin.
    if (!first || !second || !saveConns() ||
        !prefs.putChar("last", (int8_t)lastConn) ||
        !prefs.putBool("seed_v216", true) ||
        !prefs.putBool("seed_v30", true)) {
      profileMigrationFailed = true;
      ESP3270_LOGL("Default profile migration not saved; select host manually");
    } else {
      ESP3270_LOGL("Default profiles installed: Forum3270 TLS / Forum3270 TCP");
    }
  }
}

static void saveWifiConfig() {
  prefs.putString("ssid", cfgSsid);
  prefs.putString("pass", cfgPass);
}

// ---------------------------------------------------------------------------
// Menu
// ---------------------------------------------------------------------------
enum { M_CONN, M_WIFI, M_SCAN, M_TEXT, M_CONNECTING, M_SCANNING, M_DELCONF, M_TLS_MODE, M_TLS_FORGET, M_SSH_AUTH_WAIT, M_SSH_ONLINE, M_SSH_DELETE, M_SSH_FORGET, M_ADD_TYPE, M_SSH_AUTO, M_LOGIN_SETUP, M_LOGIN_SAVE, M_SAVER, M_SETTINGS, M_ADMIN, M_DELETE_PICK, M_SYSTEM_INFO, M_HELP, M_BACKUP, M_RESTORE_BLOCKED };
enum { TG_PASS, TG_SSID, TG_CNAME, TG_CHOST, TG_CPORT, TG_SAVER_TEXT, TG_SSH_NAME, TG_SSH_PROFILE_HOST, TG_SSH_PROFILE_PORT, TG_SSH_USER, TG_SSH_PASSWORD, TG_LOGIN_USER, TG_LOGIN_PASSWORD };
constexpr int MAXSCAN = 24, SHOWSCAN = 16;

static uint8_t  mstate = M_CONN;
static bool     profileFromSettings = false; // protected add/delete workflow
// Main connection list: -SESSION_SLOTS..-1 are the two stable numbered
// session rows; 0.. are saved profile and settings indices. Editors and
// the profile-deletion list continue to use nonnegative profile indices.
static int      csel = 0, msel = 0, lsel = 0, editIdx = -1, delIdx = -1;
static int      addTypeSelect = 0;  // 0 = TN3270, 1 = SSH
static int      saverSelect = 0;
// These indices are UI-only, never persisted. Profiles and numbered slots
// keep their original indices and the on-flash records are unchanged.
enum { C_MENU_SETTINGS, C_MENU_RESET_SECURITY, C_MENU_SYSTEM_INFO, C_MENU_HELP, C_MENU_COUNT };
static int helpPage=0,systemInfoPage=0;
constexpr int HELP_PAGES=3;
enum { SET_ROW_ADD, SET_ROW_DELETE, SET_ROW_RECOVERY, SET_ROW_WIFI, SET_ROW_SIZE, SET_ROW_FONT, SET_ROW_THEME,
       SET_ROW_CLOCK, SET_ROW_CLOCK_FORMAT, SET_ROW_SAVER, SET_ROW_ALARM, SET_ROW_CLICK, SET_ROW_FREQ, SET_ROW_DURATION, SET_ROW_ADMIN,
       SET_ROW_BACKUP, SET_ROW_BACK, SET_ROW_COUNT };
static int      settingsSelect = SET_ROW_ADD;
static bool     wifiFromSettings = false; // first-run WiFi retains its direct connection-manager return
// Independent local Settings access control. No host/protocol credential is
// reused, no master password, and no password-reset command in the normal UI.
// Low iteration count intentionally favors interactive local UI responsiveness.
// Physical access and offline dictionary attacks are outside this lock's scope.
constexpr uint32_t ADMIN_MAGIC=0x41444d31U,ADMIN_LEGACY_ROUNDS=100000U,ADMIN_V464_ROUNDS=8192U,ADMIN_ROUNDS=64U;
enum { SAVER_ROW_ON, SAVER_ROW_HOURS, SAVER_ROW_MINUTES, SAVER_ROW_STYLE, SAVER_ROW_TEXT, SAVER_ROW_PASSWORD, SAVER_ROW_PREVIEW, SAVER_ROW_BACK, SAVER_ROW_COUNT };
constexpr unsigned ADMIN_MIN_LENGTH=8,ADMIN_MAX_LENGTH=64;
struct AdminRecord {
  uint32_t magic,rounds;
  uint8_t salt[16],verifier[32];
};
static_assert(sizeof(AdminRecord)==56,"Admin record layout");
static AdminRecord& passwordStored();
static AdminRecord adminStored{},saverStored{},adminCandidate{};
static bool adminEnabled=false,adminRecordValid=false,adminUnlocked=false;
static bool saverPasswordEnabled=false,saverRecordValid=false;
static bool passwordForSaver=false,saverPrompt=false,saverPromptDirty=false;
static bool adminMigrating=false;
static char passwordMsg[72]={};
static char adminLegacyInput[ADMIN_MAX_LENGTH+1]={};
static unsigned adminLegacyLen=0;
static uint32_t saverRetryUntil=0;
enum { ADMIN_UNLOCK, ADMIN_OPTIONS, ADMIN_NEW, ADMIN_REPEAT, ADMIN_VERIFY_OFF, ADMIN_VERIFY_CHANGE };
static uint8_t adminPhase=ADMIN_UNLOCK;
static int adminSelect=0;
static bool adminDirectWifi=false;
static char adminInput[ADMIN_MAX_LENGTH+1]={};
static unsigned adminInputLen=0;
// The context lives only for a single cooperative password derivation.
static mbedtls_md_context_t adminMd;
static bool adminMdReady=false,adminWorking=false;
static uint8_t adminU[32],adminDigest[32];
static uint32_t adminDone=0,adminRounds=0,adminRedrawAt=0,adminRetryUntil=0,passwordStartedAt=0;
static void requestSettings(bool directWifi);
static void adminTick();
static void saverRestore();
static void profileEditorReturn();
static char (*menuMessageStorage)[72]=nullptr;
#define mmsg (*menuMessageStorage)
static char     (*scanSsid)[33]=nullptr;
static int*     scanRssi=nullptr;
static bool*    scanOpen=nullptr;
static int      scanCount = 0;
static char     tbuf[72];
static int      tlen = 0, tmaxLen = 63;
static uint8_t  ttarget = TG_PASS;
static bool     tpass = false, tshow = false;
static const char* tprompt = "";
static char     pendSsid[33] = "", pendPass[65] = "";
static char (*pendingNameStorage)[24]=nullptr;
static char (*pendingHostStorage)[64]=nullptr;
#define pendName (*pendingNameStorage)
#define pendHost (*pendingHostStorage)
static uint16_t pendPort = 3270;
static bool pendTls = false, pendAuto = false;
static uint32_t connStart = 0, lastMenuDraw = 0;
static uint32_t scanStart = 0;
static uint16_t scanDwell = 150;
static int      scanStage = 0;      // 0 = first scan, 1 = slower retry, 2 = after restarting the WiFi driver
static int      scanRaw = 0;

// SSH work is independent of TN3270 SavedConn and TLS certificate pins.
static bool sshWorkerBusy = false; // shared crypto task lifetime, main only
static bool sshWorkerRecovering = false;
static bool sshJobPending = false; // one trust/auth request at a time
static SemaphoreHandle_t sshWorkerDone = nullptr;
static TaskHandle_t sshInputWakeTask=nullptr; // main only; valid until worker retirement
static SemaphoreHandle_t sshLaunchReady = nullptr; // one queued job, published with a semaphore
static bool sshStopWorker = false; // atomically accessed by both cores
constexpr unsigned SSH_WORKER_HEAP_RESERVE = 8192;
// The mbedTLS hook does not affect ordinary libssh malloc/calloc calls.
// Prefer external RAM for medium-sized general allocations while the shared
// SSH worker is alive. ESP-IDF continues to honor explicit internal/DMA
// capabilities, and ordinary malloc may fall back if the preferred heap is full.
// Change only at worker launch/retirement, never between packets or slots.
static bool sshHeapPreferenceActive=false;
static void setSshHeapPreference(bool active){
#if defined(CONFIG_SPIRAM_USE_MALLOC) && CONFIG_SPIRAM_USE_MALLOC && defined(CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL)
  constexpr size_t sdkLimit=CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL;
  constexpr size_t sshLimit=ESP3270_SSH_PSRAM_PREFER_BYTES;
  static_assert(sshLimit>=256U,"Keep tiny general allocations in internal RAM");
  if(active){
    if(sshHeapPreferenceActive||!havePsram||!tlsPsramAllocator)return;
    if(sdkLimit<=sshLimit){
      ESP3270_LOGF("SSH heap preference: SDK already prefers PSRAM at %u bytes\n",(unsigned)sdkLimit);
      return;
    }
    heap_caps_malloc_extmem_enable(sshLimit);
    sshHeapPreferenceActive=true;
    ESP3270_LOGF("SSH heap preference: PSRAM >=%u bytes (SDK %u)\n",(unsigned)sshLimit,(unsigned)sdkLimit);
  }else if(sshHeapPreferenceActive){
    heap_caps_malloc_extmem_enable(sdkLimit);
    sshHeapPreferenceActive=false;
    ESP3270_LOGF("SSH heap preference: restored SDK %u bytes\n",(unsigned)sdkLimit);
  }
#else
  if(active)ESP3270_LOGL("SSH heap preference: SDK does not expose malloc threshold; using defaults");
#endif
}
constexpr unsigned SSH_AUTH_STACK=20480U; // conservative fallback
constexpr unsigned SSH_PSRAM_STACK=16384U; // requires active PSRAM crypto allocator
constexpr unsigned SSH_IO_SCRATCH=4096U; // shared PSRAM RX/TX scratch
constexpr unsigned SSH_RX_SHARED_CHUNK=2048U; // unchanged mixed-session limit
constexpr unsigned SSH_TX_CHUNK=1024U;   // preserve existing write limit
constexpr unsigned SSH_RX_ROUND_BYTES=6144U; // original 6 x 1024 maximum
constexpr uint32_t SSH_RX_ROUND_US=3000U; // soft limit, not a libssh call timeout
#ifndef ESP3270_SSH_RX_READY_GATE
#define ESP3270_SSH_RX_READY_GATE 1 // 0 restores build 141 receive pacing
#endif
constexpr uint32_t SSH_RX_FALLBACK_US=12000U; // libssh may already hold buffered bytes
static_assert(SSH_TX_CHUNK<=SSH_IO_SCRATCH&&SSH_RX_ROUND_BYTES%SSH_RX_SHARED_CHUNK==0&&SSH_RX_SHARED_CHUNK<=SSH_IO_SCRATCH,
              "SSH scratch and worker burst limits must agree");
constexpr unsigned SSH_SECOND_STACK_ENTRY=3072U;
constexpr unsigned SSH_SECOND_STACK_CRITICAL=2048U;
static uint8_t* sshWorkerScratch=nullptr; // PSRAM only, retained for reuse
static unsigned sshWorkerStackBytes=0; // main sets before task creation
static uint32_t sshWorkerStackWatermark=0; // worker publishes minimum free stack
static unsigned sshStackFloor(){
  return __atomic_load_n(&sshWorkerStackWatermark,__ATOMIC_ACQUIRE);
}
static unsigned chooseSshWorkerStack(bool psram,bool allocator){
  return psram&&allocator?SSH_PSRAM_STACK:SSH_AUTH_STACK;
}
static bool ensureSshWorkerScratch(){
  if(sshWorkerScratch)return true;
  if(!havePsram)return false;
  sshWorkerScratch=(uint8_t*)heap_caps_malloc(SSH_IO_SCRATCH,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
  return sshWorkerScratch!=nullptr;
}
constexpr unsigned SSH_SECOND_ENTRY_FREE=11000U;
constexpr unsigned SSH_SECOND_ENTRY_BLOCK=4096U;
// Keep a margin above the existing 3072-byte sustained-runtime floor.
constexpr unsigned SSH_SECOND_KEEP_FREE=3584U;
constexpr unsigned SSH_SECOND_SETTLE_MS=750U;
constexpr unsigned SSH_SECOND_KEEP_BLOCK=2048U;
enum { SSH_JOB_TRUST, SSH_JOB_AUTH };
static uint8_t sshJobMode = SSH_JOB_TRUST;
static int sshRequestedSlot=-1;
static bool sshTlsAtLaunch = false;
static bool sshSharesTlsWorker = false; // immutable while shared worker runs
static char sshAuthPassword[65] = "";
static char sshAuthExpected[80] = ""; // first-use or previously stored fingerprint, verified against NVS
constexpr int MAX_SSH_PROFILES = 4;
struct SshProfile {
  char name[24];
  char host[64];
  char user[33]; // legacy storage field: always zero on flash; runtime login only
  uint16_t port;
};
struct SshProfileStore {
  uint32_t magic;
  uint8_t count;
  SshProfile entries[MAX_SSH_PROFILES];
};
constexpr uint32_t SSH_PROFILE_MAGIC = 0x53534831U; // SSH1 storage format
static SshProfileStore* sshProfilesStorage=nullptr;
#define sshProfiles (*sshProfilesStorage)
static bool sshProfilesValid = true;
static SshProfile* sshEditStorage=nullptr;
static SshProfile* sshAuthStorage=nullptr;
#define sshEditProfile (*sshEditStorage)
#define sshAuthProfile (*sshAuthStorage)
static int sshProfileSelect = 0, sshEditIndex = -1;

// The trust result is bound to the exact endpoint checked by the worker.
struct SshSessionResult {
  bool passed = false;
  char host[64] = "";
  uint16_t port = 22;
  char message[128] = "";
  char fingerprint[80] = "";
};
static SshSessionResult* sshResultStorage=nullptr;
#define sshResult (*sshResultStorage)

// Successful slot history is independent of live transport state and profile
// numbering. No SSH usernames, passwords, TLS pins or SSH keys are stored.
// Legacy record layouts remain unchanged; former username fields are zeroed.
enum : uint8_t { SLOT_RECALL_NONE, SLOT_RECALL_TCP, SLOT_RECALL_TLS, SLOT_RECALL_SSH };
constexpr uint32_t SLOT_RECALL_MAGIC=0x534C5431U; // SLT1
struct SlotRecall {
  uint32_t magic=0;
  uint16_t port=0;
  uint8_t kind=SLOT_RECALL_NONE;
  char name[24]={},host[64]={},user[33]={};
};
static bool sshUsernameCleanupFailed=false;
static bool containsNonzeroBytes(const char* p,size_t n){
  for(size_t i=0;i<n;i++)if(p[i])return true;
  return false;
}
static SlotRecall* slotRecall=nullptr; // allocated with other application state
static bool slotRecallWritten[SESSION_SLOTS]={};
static const char* slotRecallKey(int slot){return slot==0?"recall1":"recall2";}
static bool validSlotRecall(int slot){
  if(slot<0||slot>=SESSION_SLOTS||!slotRecall)return false;
  const SlotRecall& q=slotRecall[slot];
  return q.magic==SLOT_RECALL_MAGIC&&q.kind>=SLOT_RECALL_TCP&&q.kind<=SLOT_RECALL_SSH&&
    q.port&&memchr(q.name,0,sizeof q.name)&&memchr(q.host,0,sizeof q.host)&&
    q.name[0]&&q.host[0]&&!containsNonzeroBytes(q.user,sizeof q.user);
}
static bool slotRecallMatches(int slot,uint8_t kind,const char* name,const char* host,uint16_t port){
  if(!validSlotRecall(slot))return false;
  const SlotRecall& q=slotRecall[slot];
  return q.kind==kind&&q.port==port&&!strcmp(q.name,name)&&!strcasecmp(q.host,host);
}
static void loadSlotRecall(){
  for(int i=0;i<SESSION_SLOTS;i++){
    const char* key=slotRecallKey(i);
    SlotRecall q{};
    slotRecallWritten[i]=false;
    slotRecall[i]=SlotRecall{};
    if(prefs.isKey(key)&&prefs.getBytesLength(key)==sizeof(SlotRecall)&&
       prefs.getBytes(key,&q,sizeof q)==sizeof q){
      const bool scrub=q.kind==SLOT_RECALL_SSH&&containsNonzeroBytes(q.user,sizeof q.user);
      if(scrub)memset(q.user,0,sizeof q.user);
      slotRecall[i]=q;
      if(validSlotRecall(i)){
        slotRecallWritten[i]=!scrub||prefs.putBytes(key,&q,sizeof q)==sizeof q;
        if(!slotRecallWritten[i]){
          sshUsernameCleanupFailed=true;
          ESP3270_LOGF("Slot %d: could not clear old SSH username from flash\n",i+1);
        }
        continue;
      }
    }
    slotRecall[i]=SlotRecall{};
  }
}
static void rememberSlot(int slot,uint8_t kind,const char* name,const char* host,uint16_t port){
  if(slot<0||slot>=SESSION_SLOTS)return;
  if(slotRecallWritten[slot]&&slotRecallMatches(slot,kind,name,host,port))return;
  SlotRecall q{};
  q.magic=SLOT_RECALL_MAGIC;q.kind=kind;q.port=port;
  strlcpy(q.name,name,sizeof q.name);strlcpy(q.host,host,sizeof q.host);
  slotRecall[slot]=q;
  // Write only when the successful endpoint changes (not every reconnect).
  slotRecallWritten[slot]=prefs.putBytes(slotRecallKey(slot),&q,sizeof q)==sizeof q;
  if(!slotRecallWritten[slot])ESP3270_LOGF("Slot %d history could not be saved to flash\n",slot+1);
  menuDirty=true;
}
static int slotRecallProfile(int slot){
  if(!validSlotRecall(slot))return -1;
  for(int i=0;i<connCount;i++){
    const SavedConn& p=saved[i];
    if(slotRecallMatches(slot,p.tls?SLOT_RECALL_TLS:SLOT_RECALL_TCP,p.name,p.host,p.port))return i;
  }
  if(sshProfilesValid)for(int i=0;i<sshProfiles.count;i++){
    const SshProfile& p=sshProfiles.entries[i];
    if(slotRecallMatches(slot,SLOT_RECALL_SSH,p.name,p.host,p.port))return connCount+i;
  }
  return -1;
}

// RAM-only recovery queue: the saved slot history is the identity; any
// manual interaction cancels queued recovery before profile edits are possible.
static uint8_t recoveryMask=0;
static int8_t recoveryWaiting=-1;
static bool recoveryLaunched=false,recoverySuppressed=false;
static uint32_t recoveryOnlineAt=0;
static bool recoveryQueued(int slot){return (recoveryMask&(1U<<slot))!=0;}
static void cancelRecoveryPlan(){
  if(recoveryMask||recoveryWaiting>=0)menuDirty=true;
  recoveryMask=0;recoveryWaiting=-1;recoveryLaunched=false;recoveryOnlineAt=0;
  recoverySuppressed=WiFi.status()!=WL_CONNECTED;
}
static void queueWifiRecovery(int slot){
  if(!cfgAutoRecover||recoverySuppressed||slot<0||slot>=SESSION_SLOTS||slotRecallProfile(slot)<0)return;
  if(!recoveryMask&&recoveryWaiting<0)recoveryLaunched=false;
  recoveryMask|=uint8_t(1U<<slot);recoveryOnlineAt=0;menuDirty=true;
}
// Unified display index only. Preserve the two proven on-flash formats,
// TLS certificate namespace and SSH host-key namespace.
static int connectionProfileCount() {
  return connCount + (sshProfilesValid ? int(sshProfiles.count) : 0);
}
static bool isSshSelection(int index) {
  return index >= connCount && index < connectionProfileCount();
}
// Authorization is RAM-only. A missing password is OFF; a malformed or
// unreadable enabled record fails closed even if a stale unlock flag exists.
static bool adminAccessAllowed() {
  return !adminEnabled||(adminRecordValid&&adminUnlocked);
}
// A user can relock only an enabled, authenticated administrative session.
// The same predicate drives row count, label, footer and action dispatch.
static bool resetSecurityAvailable() {
  return adminEnabled && adminAccessAllowed();
}
static const char* adminStatus() {
  return !adminEnabled?"OFF":adminAccessAllowed()?"UNLOCKED":"LOCKED";
}
// Shared by the contextual footer and profile key dispatch.
static bool profileShortcutsAllowed(int index) {
  return adminAccessAllowed() && index>=0 && index<connectionProfileCount();
}
static bool profileShortcutKey(int ascii) {
  return ascii=='e'||ascii=='E'||ascii=='u'||ascii=='U'||
         ascii=='l'||ascii=='L'||ascii=='r'||ascii=='R';
}
static int connectionMenuAction(int index){
  int option=index-connectionProfileCount();
  if(option<0)return -1;
  // Reset Security sits immediately after Settings, but is absent when
  // locked/off. Translate visible offsets without changing profile IDs.
  if(!resetSecurityAvailable()&&option>=C_MENU_RESET_SECURITY)++option;
  return option<C_MENU_COUNT?option:-1;
}
static const char* connectionManagerHint(int index) {
  if(index<0)return "Enter: Open/reconnect   BS: Disconnect   Alt+Tab   F1: Help";
  switch(connectionMenuAction(index)){
    case C_MENU_RESET_SECURITY:return "Enter: Relock administration   F1: Help   Esc: Resume";
    case C_MENU_SETTINGS:return "Enter: Settings   F1: Help   Esc: Resume";
    case C_MENU_SYSTEM_INFO:return "Enter: System information   F1: Help   Esc: Resume";
    case C_MENU_HELP:return "Enter or F1: Help   Esc: Resume";
  }
  if(!profileShortcutsAllowed(index))return "Enter: Open   F1: Help   Profile changes locked by admin";
  return isSshSelection(index)?
    "Enter: Open   E:Edit U:Auto L:Login R:Key   F1:Help":
    "Enter: Open   E:Edit U:Auto L:Login   F1:Help";
}
// Startup selection is an independent, identity-bound record. Old profile
// storage and remembered session slots are unchanged. Missing/invalid
// records fail closed (all profiles OFF). No usernames, passwords or keys are stored.
constexpr uint32_t STARTUP_PROFILE_MAGIC=0x41555431U; // AUT1
struct StartupProfiles {
  uint32_t magic=STARTUP_PROFILE_MAGIC;
  SlotRecall entries[SESSION_SLOTS]{};
};
static StartupProfiles* startupProfiles=nullptr;
static bool startupIdentity(int index,SlotRecall& q);
static bool startupIdentityEquals(const SlotRecall& a,const SlotRecall& b);
static bool startupIdentity(int index,SlotRecall& q){
  q=SlotRecall{};
  if(index<0||index>=connectionProfileCount())return false;
  q.magic=SLOT_RECALL_MAGIC;
  if(isSshSelection(index)){
    const SshProfile& p=sshProfiles.entries[index-connCount];
    q.kind=SLOT_RECALL_SSH;q.port=p.port;
    strlcpy(q.name,p.name,sizeof q.name);strlcpy(q.host,p.host,sizeof q.host);
    // The enabled endpoint is independent of the account chosen at login.
  }else{
    const SavedConn& p=saved[index];
    q.kind=p.tls?SLOT_RECALL_TLS:SLOT_RECALL_TCP;q.port=p.port;
    strlcpy(q.name,p.name,sizeof q.name);strlcpy(q.host,p.host,sizeof q.host);
  }
  return q.port&&q.name[0]&&q.host[0];
}
static bool startupIdentityEquals(const SlotRecall& a,const SlotRecall& b){
  if(a.magic!=SLOT_RECALL_MAGIC||b.magic!=SLOT_RECALL_MAGIC||
     a.kind!=b.kind||a.port!=b.port)return false;
  // Validate stored string bounds before any comparison.
  if(!memchr(a.name,0,sizeof a.name)||!memchr(a.host,0,sizeof a.host)||
     !memchr(b.name,0,sizeof b.name)||!memchr(b.host,0,sizeof b.host))return false;
  // Legacy SSH identities include a username; ignore it during migration.
  // Non-SSH identity records must not contain a username.
  if(a.kind!=SLOT_RECALL_SSH&&(containsNonzeroBytes(a.user,sizeof a.user)||containsNonzeroBytes(b.user,sizeof b.user)))return false;
  return !strcmp(a.name,b.name)&&!strcasecmp(a.host,b.host);
}
static int startupProfileIndex(const SlotRecall& q); // explicit for Arduino preprocessor
static int startupProfileIndex(const SlotRecall& q){
  for(int i=0;i<connectionProfileCount();i++){
    SlotRecall p{};
    if(startupIdentity(i,p)&&startupIdentityEquals(q,p))return i;
  }
  return -1;
}
static bool profileAutoConnect(int index){
  if(!startupProfiles)return false;
  SlotRecall q{};
  if(!startupIdentity(index,q))return false;
  for(int i=0;i<SESSION_SLOTS;i++)if(startupIdentityEquals(startupProfiles->entries[i],q))return true;
  return false;
}
static int enabledStartupCount(){
  if(!startupProfiles)return 0;
  int n=0;for(int i=0;i<SESSION_SLOTS;i++)if(startupProfileIndex(startupProfiles->entries[i])>=0)++n;
  return n;
}
static void loadStartupProfiles(){
  *startupProfiles=StartupProfiles{};
  StartupProfiles read{};
  if(prefs.getBytesLength("auto_profiles")!=sizeof read||
     prefs.getBytes("auto_profiles",&read,sizeof read)!=sizeof read||
     read.magic!=STARTUP_PROFILE_MAGIC)return;
  bool scrub=false;
  for(int i=0;i<SESSION_SLOTS;i++){
    if(read.entries[i].kind==SLOT_RECALL_SSH&&containsNonzeroBytes(read.entries[i].user,sizeof read.entries[i].user))scrub=true;
    int idx=startupProfileIndex(read.entries[i]);
    if(idx<0||profileAutoConnect(idx))continue;
    startupIdentity(idx,startupProfiles->entries[i]);
  }
  if(scrub&&prefs.putBytes("auto_profiles",startupProfiles,sizeof *startupProfiles)!=sizeof *startupProfiles){
    sshUsernameCleanupFailed=true;
    ESP3270_LOGL("Could not clear old SSH username from Auto-connect record");
  }
}
// Remove dead identities on every update. No association can be inherited
// by a different endpoint after profile deletion, editing or reordering.
static bool setProfileAutoConnect(int index,bool enable){
  if(!adminAccessAllowed())return false;
  if(!startupProfiles)return false;
  StartupProfiles next{};
  SlotRecall q{};
  if(index>=0&&!startupIdentity(index,q))return false;
  int n=0;
  for(int i=0;i<SESSION_SLOTS;i++){
    const SlotRecall& old=startupProfiles->entries[i];
    if(startupProfileIndex(old)<0||(index>=0&&startupIdentityEquals(old,q)))continue;
    next.entries[n++]=old;
  }
  if(enable){
    if(index<0||n>=SESSION_SLOTS)return false;
    next.entries[n++]=q;
  }
  // Match per identity instead of comparing uninitialized structure padding.
  bool same=true;
  for(int i=0;i<SESSION_SLOTS;i++){
    const SlotRecall& a=next.entries[i];const SlotRecall& b=startupProfiles->entries[i];
    if(!(startupIdentityEquals(a,b)||(!a.magic&&!b.magic))){same=false;break;}
  }
  if(same)return true;
  if(prefs.putBytes("auto_profiles",&next,sizeof next)!=sizeof next)return false;
  *startupProfiles=next;return true;
}
static void toggleProfileAutoConnect(int index){
  if(!profileShortcutsAllowed(index))return;
  bool enable=!profileAutoConnect(index);
  if(enable&&enabledStartupCount()>=SESSION_SLOTS){
    snprintf(mmsg,sizeof mmsg,"Maximum two Auto-connect profiles; turn another OFF");return;
  }
  if(!setProfileAutoConnect(index,enable)){snprintf(mmsg,sizeof mmsg,"Could not save Auto-connect setting");return;}
  snprintf(mmsg,sizeof mmsg,"Auto-connect %s (takes effect at next startup)",enable?"ON":"OFF");
}
static void toggleEditorAutoConnect(int editIndex){
  if(!adminAccessAllowed())return;
  if(!pendAuto&&!profileAutoConnect(editIndex)&&enabledStartupCount()>=SESSION_SLOTS){
    snprintf(mmsg,sizeof mmsg,"Maximum two Auto-connect profiles; turn another OFF");return;
  }
  pendAuto=!pendAuto;
}

static bool canStartTlsWithSsh(){
  return sshSessionUsable()&&tlsLentToSsh&&tlsSharedReady&&tlsWorkerHandle&&
         tlsPsramAllocator&&havePsram&&!anyTlsAlive();
}
static bool slotLive(int i){
  return i>=0&&i<SESSION_SLOTS&&(sshSlotUsable(i)||tnSlots[i].up||tnSlots[i].wanted);
}
static bool sessionSlotFree(int i){
  return i>=0&&i<SESSION_SLOTS&&!sshSlotReserved(i)&&!tnOccupied(i)&&!tlsOwnerHeld(i);
}
// Explicit reconnect never silently chooses a different slot. Opening a
// saved profile prefers its remembered free slot, then an unused slot.
static int chooseSessionSlot(int requested,uint8_t kind,const char* name,const char* host,uint16_t port){
  if(requested>=0)return sessionSlotFree(requested)?requested:-1;
  for(int i=0;i<SESSION_SLOTS;i++)if(sessionSlotFree(i)&&slotRecallMatches(i,kind,name,host,port))return i;
  for(int i=0;i<SESSION_SLOTS;i++)if(sessionSlotFree(i)&&!validSlotRecall(i))return i;
  for(int i=0;i<SESSION_SLOTS;i++)if(sessionSlotFree(i))return i;
  return -1;
}
static bool anyPendingTn(){
  for(int i=0;i<SESSION_SLOTS;i++)if(tnOccupied(i)&&!tnSlots[i].up)return true;
  return false;
}
static bool allActiveTnInPsram(){
  for(int i=0;i<SESSION_SLOTS;i++)if(tnOccupied(i)&&!tnSlots[i].externalScreen)return false;
  return true;
}
// Settings, information and help are permanent; Reset Security is conditional.
static int connectionMenuCount(){
  return connectionProfileCount()+C_MENU_COUNT-(resetSecurityAvailable()?0:1);
}
static int sessionRowSelection(int slot){return slot-SESSION_SLOTS;}
static int selectedSessionSlot(int selection){
  return selection>=-SESSION_SLOTS&&selection<0?selection+SESSION_SLOTS:-1;
}
static int clampConnectionSelection(int selection){
  if(selection<-SESSION_SLOTS)return -SESSION_SLOTS;
  int total=connectionMenuCount();
  return selection>=total?total-1:selection;
}
static int moveConnectionSelection(int selection,int delta){
  selection=clampConnectionSelection(selection)+delta;
  if(selection<-SESSION_SLOTS)return connectionMenuCount()-1;
  if(selection>=connectionMenuCount())return -SESSION_SLOTS;
  return selection;
}

// Volatile stores prevent the compiler from optimizing away the credential wipe.
static void wipeSecret(void* ptr, size_t n) {
  volatile uint8_t* p = static_cast<volatile uint8_t*>(ptr);
  while (n--) *p++ = 0;
}

// Admin storage: only an absent namespace/key means OFF. A malformed record
// or read failure is locked, never silently converted to an unlocked device.
static int adminReadRecord(bool saver,void* out) {
  AdminRecord record{};
  nvs_handle_t handle;
  esp_err_t rc=nvs_open("esp3270_admin",NVS_READONLY,&handle);
  if(rc==ESP_ERR_NVS_NOT_FOUND)return 0;
  if(rc!=ESP_OK)return -1;
  size_t len=sizeof record;
  rc=nvs_get_blob(handle,saver?"saver":"lock",&record,&len);
  nvs_close(handle);
  if(rc==ESP_ERR_NVS_NOT_FOUND)return 0;
  if(rc!=ESP_OK||len!=sizeof record||record.magic!=ADMIN_MAGIC||
      (record.rounds!=ADMIN_ROUNDS&&record.rounds!=ADMIN_V464_ROUNDS&&(saver||record.rounds!=ADMIN_LEGACY_ROUNDS)))return -1;
  memcpy(out,&record,sizeof record);
  return 1;
}
static void passwordLoad(bool saver) {
  AdminRecord& stored=saver?saverStored:adminStored;
  wipeSecret(&stored,sizeof stored);
  const int status=adminReadRecord(saver,&stored);
  if(saver){saverPasswordEnabled=status!=0;saverRecordValid=status==1;}
  else {adminEnabled=status!=0;adminRecordValid=status==1;adminUnlocked=false;}
  if(status<0)ESP3270_LOGL("Local password storage invalid; protection remains enabled");
}
static void adminLoad(){passwordLoad(false);passwordLoad(true);}
static bool passwordEnabled(){return passwordForSaver?saverPasswordEnabled:adminEnabled;}
static bool passwordValid(){return passwordForSaver?saverRecordValid:adminRecordValid;}
static AdminRecord& passwordStored(){return passwordForSaver?saverStored:adminStored;}
static uint32_t& passwordRetry(){return passwordForSaver?saverRetryUntil:adminRetryUntil;}
static bool adminEqual(const uint8_t* a,const uint8_t* b,size_t n) {
  uint8_t diff=0;
  for(size_t i=0;i<n;i++)diff|=a[i]^b[i];
  return diff==0;
}
// A single NVS record is the source of truth; never alter protection until
// the write and a fresh read agree. On error re-read and require login again.
static bool adminWriteRecord(bool saver,bool enable,const void* data) {
  nvs_handle_t handle;
  esp_err_t rc=nvs_open("esp3270_admin",NVS_READWRITE,&handle);
  if(rc!=ESP_OK)return false;
  const char* key=saver?"saver":"lock";
  rc=enable?nvs_set_blob(handle,key,data,sizeof(AdminRecord)):nvs_erase_key(handle,key);
  if(rc==ESP_OK)rc=nvs_commit(handle);
  nvs_close(handle);
  if(rc!=ESP_OK)return false;
  AdminRecord check{};
  const int status=adminReadRecord(saver,&check);
  const bool ok=enable?(status==1&&adminEqual((const uint8_t*)data,(const uint8_t*)&check,sizeof check)):status==0;
  if(ok){
    AdminRecord& stored=saver?saverStored:adminStored;
    if(saver){saverPasswordEnabled=enable;saverRecordValid=enable;}
    else {adminEnabled=enable;adminRecordValid=enable;}
    if(enable)stored=check;
    else wipeSecret(&stored,sizeof stored);
  }
  wipeSecret(&check,sizeof check);
  return ok;
}
static void adminClearInput() {
  wipeSecret(adminInput,sizeof adminInput);adminInputLen=0;
}
static void adminStopWork() {
  if(adminMdReady){mbedtls_md_free(&adminMd);adminMdReady=false;}
  adminWorking=false;adminDone=adminRounds=0;
  wipeSecret(adminU,sizeof adminU);wipeSecret(adminDigest,sizeof adminDigest);
  adminClearInput();
}
static void adminClearEditor() {
  adminStopWork();wipeSecret(&adminCandidate,sizeof adminCandidate);
  wipeSecret(adminLegacyInput,sizeof adminLegacyInput);adminLegacyLen=0;adminMigrating=false;
}
static void adminClearTransient() {
  // A background disconnect can open the manager while the saver owns VGA.
  // Never cancel its independent unlock editor.
  if(saverActive&&saverPrompt)return;
  if(adminWorking||adminMdReady||adminInputLen||adminCandidate.magic||adminLegacyLen||adminMigrating)adminClearEditor();
}
static void adminLock() {
  adminUnlocked=false;
  adminClearTransient();
}
// Derive a single 32-byte PBKDF2-HMAC-SHA256 block. Use the library's
// standard HMAC API and execute subsequent iterations in bounded slices
// on the main task, leaving the worker and network loop intact.
static bool adminBeginKdf(const uint8_t salt[16],uint32_t rounds) {
  mbedtls_md_init(&adminMd);adminMdReady=true;
  const mbedtls_md_info_t* info=mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
  int rc=info?mbedtls_md_setup(&adminMd,info,1):-1;
  if(!rc)rc=mbedtls_md_hmac_starts(&adminMd,(const uint8_t*)adminInput,adminInputLen);
  adminClearInput();
  const uint8_t block[4]={0,0,0,1};
  if(!rc)rc=mbedtls_md_hmac_update(&adminMd,salt,16);
  if(!rc)rc=mbedtls_md_hmac_update(&adminMd,block,4);
  if(!rc)rc=mbedtls_md_hmac_finish(&adminMd,adminU);
  if(rc){adminStopWork();return false;}
  memcpy(adminDigest,adminU,sizeof adminDigest);
  adminDone=1;adminRounds=rounds;adminWorking=true;adminRedrawAt=millis();
  return true;
}
static int adminKdfSlice() {
  if(!adminWorking)return -1;
  const uint32_t started=micros();
  for(unsigned step=0;step<1024&&adminDone<adminRounds;step++){
    int rc=mbedtls_md_hmac_reset(&adminMd);
    if(!rc)rc=mbedtls_md_hmac_update(&adminMd,adminU,sizeof adminU);
    if(!rc)rc=mbedtls_md_hmac_finish(&adminMd,adminU);
    if(rc)return -1;
    for(unsigned i=0;i<sizeof adminDigest;i++)adminDigest[i]^=adminU[i];
    ++adminDone;
    if((step&15U)==15U&&(uint32_t)(micros()-started)>=6000U)break;
  }
  return adminDone>=adminRounds?1:0;
}

// Independent login records leave SavedConn, SshProfile and slot recall unchanged.
// Keyed by complete profile identity (kind/name/host/port), not list index.
constexpr uint32_t LOGIN_MAGIC=0x4c4f4731U; // LOG1
// LOG1 values 1 and 2 are retained for older anchored login records.
enum : uint8_t { LOGIN_NATIVE_SSH=0, LOGIN_COMBINED=1, LOGIN_SEPARATE=2,
                 LOGIN_TAB=3, LOGIN_ENTER=4 };
struct LoginRecord {
  uint32_t magic=LOGIN_MAGIC;
  SlotRecall identity{};
  uint8_t layout=LOGIN_NATIVE_SSH;
  uint8_t userRow=0,userCol=0,passRow=0,passCol=0;
  char username[33]={},password[65]={};
  char userText[49]={},passText[49]={};
};
constexpr uint32_t LEARN_MAGIC_V2=0x4c4f4732U; // exact screen format, retained for migration
constexpr uint32_t LEARN_MAGIC=0x4c4f4733U; // LOG3, same NVS layout; two 128-bit SHA256 prefixes
constexpr unsigned LEARN_MAX_STEPS=3,LEARN_MAX_FIELDS=4,LEARN_FIELD_BYTES=64;
struct LearnedField {
  uint16_t start=0,capacity=0; // first data cell, not field-attribute cell
  uint8_t attr=0,len=0;
  uint8_t data[LEARN_FIELD_BYTES]={};
};
struct LearnedStep {
  uint8_t fingerprint[32]={};
  uint16_t rows=0,cursor=0;
  uint8_t fields=0;
  LearnedField edited[LEARN_MAX_FIELDS]{};
};
struct LearnedLogin {
  uint32_t magic=LEARN_MAGIC;
  SlotRecall identity{};
  uint8_t count=0;
  LearnedStep steps[LEARN_MAX_STEPS]{};
};
static LearnedLogin* tnLearned=nullptr;
static LearnedLogin* learnedScratch=nullptr; // single main-loop NVS check buffer
static LoginRecord* loginEdit=nullptr; // application memory, PSRAM on VGA32
static LoginRecord* tnLoginRecords=nullptr;
static bool sshAutoLoginRequested=false;
static bool loginIdentity(int index,SlotRecall& id);
static bool loginKey(const SlotRecall& id,char key[16]);
static int loadLogin(const SlotRecall& id,LoginRecord& out);
static bool saveLogin(const LoginRecord& q);
static bool eraseLogin(const SlotRecall& id);
static bool loginRecordValid(const LoginRecord& q,const SlotRecall& id);
static bool selectLoginFields(const LoginRecord& q,bool user,int& u,int& p);
static bool loginIdentity(int index,SlotRecall& id){return startupIdentity(index,id);}
static bool loginKey(const SlotRecall& id,char key[16]){
  if(id.magic!=SLOT_RECALL_MAGIC||id.kind<SLOT_RECALL_TCP||id.kind>SLOT_RECALL_SSH||
     !id.port||!memchr(id.name,0,sizeof id.name)||!memchr(id.host,0,sizeof id.host)||
     !id.name[0]||!id.host[0])return false;
  char canonical[112];
  int len=snprintf(canonical,sizeof canonical,"%u:%u:%u:%s:%s",
      (unsigned)id.kind,(unsigned)id.port,(unsigned)strlen(id.name),id.name,id.host);
  if(len<=0||len>=(int)sizeof canonical)return false;
  // Hostname comparisons in the profile manager are case insensitive;
  // only the host portion is canonicalized, not the profile name.
  char* host=canonical+len-strlen(id.host);
  for(char* c=host;*c;++c)if(*c>='A'&&*c<='Z')*c+=('a'-'A');
  uint8_t digest[32];
  if(mbedtls_sha256_ret((const uint8_t*)canonical,len,digest,0)!=0)return false;
  key[0]='l';for(int i=0;i<7;++i)snprintf(key+1+2*i,3,"%02x",digest[i]);
  return true;
}
static bool loginPrintable(const char* p,size_t n,bool noSpaces){
  if(!memchr(p,0,n)||!p[0])return false;
  for(;*p;++p)if((unsigned char)*p<(noSpaces?33:32)||(unsigned char)*p>126)return false;
  return true;
}
static bool loginRecordValid(const LoginRecord& q,const SlotRecall& id){
  if(q.magic!=LOGIN_MAGIC||!startupIdentityEquals(q.identity,id)||
     containsNonzeroBytes(q.identity.user,sizeof q.identity.user)||
     !loginPrintable(q.username,sizeof q.username,id.kind==SLOT_RECALL_SSH)||
     !loginPrintable(q.password,sizeof q.password,false))return false;
  if(id.kind==SLOT_RECALL_SSH)return q.layout==LOGIN_NATIVE_SSH;
  if(id.kind!=SLOT_RECALL_TCP&&id.kind!=SLOT_RECALL_TLS)return false;
  if(q.layout==LOGIN_TAB||q.layout==LOGIN_ENTER)return true;
  return (q.layout==LOGIN_COMBINED||q.layout==LOGIN_SEPARATE)&&
    q.userRow>=1&&q.userRow<=MAXROWS&&q.passRow>=1&&q.passRow<=MAXROWS&&
    q.userCol>=1&&q.userCol<=COLS&&q.passCol>=1&&q.passCol<=COLS&&
    loginPrintable(q.userText,sizeof q.userText,false)&&loginPrintable(q.passText,sizeof q.passText,false)&&
    strlen(q.userText)>=4&&strlen(q.passText)>=4&&
    (q.layout==LOGIN_COMBINED?(q.userRow!=q.passRow||q.userCol!=q.passCol):strcmp(q.userText,q.passText)!=0);
}
// 0 missing, 1 valid, -1 unreadable/collision. Never use a partial record.
static int loadLogin(const SlotRecall& id,LoginRecord& out){
  wipeSecret(&out,sizeof out);
  char key[16];if(!loginKey(id,key))return -1;
  if(!prefs.isKey(key))return 0;
  if(prefs.getBytesLength(key)!=sizeof out||prefs.getBytes(key,&out,sizeof out)!=sizeof out||
     !loginRecordValid(out,id)){wipeSecret(&out,sizeof out);return -1;}
  return 1;
}
static bool learnedRecordValid(const LearnedLogin& q,const SlotRecall& id);
static int loadLearned(const SlotRecall& id,LearnedLogin& out);
static bool saveLogin(const LoginRecord& q){
  if(!adminAccessAllowed()||!loginRecordValid(q,q.identity))return false;
  char key[16];if(!loginKey(q.identity,key))return false;
  // Validate the existing record's full identity before replacing it, including
  // legacy learned records. Never delete a working record as a separate step.
  int status=0;
  if(q.identity.kind!=SLOT_RECALL_SSH&&learnedScratch){
    status=loadLearned(q.identity,*learnedScratch);
    wipeSecret(learnedScratch,sizeof(LearnedLogin));
    if(status<0)return false;
  }
  if(status==0){
    LoginRecord old{};status=loadLogin(q.identity,old);
    wipeSecret(&old,sizeof old);
    if(status<0)return false;
  }
  if(prefs.putBytes(key,&q,sizeof q)!=sizeof q)return false;
  LoginRecord check{};const bool ok=loadLogin(q.identity,check)==1&&
    !memcmp(&q,&check,sizeof q);
  wipeSecret(&check,sizeof check);
  return ok;
}
static bool fieldHasNonblank(const LearnedField& f);
static bool fieldHasNonblank(const LearnedField& f){
  for(unsigned j=0;j<f.len&&j<LEARN_FIELD_BYTES;j++)if(f.data[j]&&f.data[j]!=0x40)return true;
  return false;
}
static bool learnedRecordValid(const LearnedLogin& q,const SlotRecall& id){
  if((q.magic!=LEARN_MAGIC&&q.magic!=LEARN_MAGIC_V2)||!startupIdentityEquals(q.identity,id)||
     (id.kind!=SLOT_RECALL_TCP&&id.kind!=SLOT_RECALL_TLS)||
     !q.count||q.count>LEARN_MAX_STEPS)return false;
  bool passwordSeen=false;
  for(unsigned i=0;i<q.count;i++){
    const LearnedStep& st=q.steps[i];
    if((st.rows!=24&&st.rows!=32&&st.rows!=43)||st.cursor>=st.rows*COLS||
       st.fields>LEARN_MAX_FIELDS||!containsNonzeroBytes((const char*)st.fingerprint,sizeof st.fingerprint))return false;
    if(q.magic==LEARN_MAGIC&&
       (!containsNonzeroBytes((const char*)st.fingerprint,16)||
        !containsNonzeroBytes((const char*)st.fingerprint+16,16)))return false;
    bool hidden=false;
    for(unsigned j=0;j<st.fields;j++){
      const LearnedField& f=st.edited[j];
      if(f.start>=st.rows*COLS||!f.capacity||f.capacity>=st.rows*COLS||
         f.len>LEARN_FIELD_BYTES||f.len>f.capacity||(f.attr&~0x1e))return false;
      for(unsigned k=0;k<j;k++)if(st.edited[k].start==f.start)return false;
      for(unsigned k=0;k<f.len;k++)if(f.data[k]&&f.data[k]<0x40)return false;
      if((f.attr&0x0c)==0x0c&&fieldHasNonblank(f))hidden=true;
    }
    if(hidden){if(i+1!=q.count||passwordSeen)return false;passwordSeen=true;}
  }
  return passwordSeen;
}
// 0 absent or old LOG1 format (legacy replay remains supported).
// -1 corrupt or identity collision: never replace or replay it.
static int loadLearned(const SlotRecall& id,LearnedLogin& out){
  wipeSecret(&out,sizeof out);
  char key[16];if(!loginKey(id,key))return -1;
  if(!prefs.isKey(key))return 0;
  const size_t len=prefs.getBytesLength(key);
  if(len==sizeof(LoginRecord))return 0;
  if(len!=sizeof out||prefs.getBytes(key,&out,sizeof out)!=sizeof out||!learnedRecordValid(out,id)){
    wipeSecret(&out,sizeof out);return -1;
  }
  return 1;
}
static bool eraseLogin(const SlotRecall& id){
  if(!adminAccessAllowed())return false;
  char key[16];if(!loginKey(id,key))return false;
  if(id.kind!=SLOT_RECALL_SSH&&learnedScratch){
    int learned=loadLearned(id,*learnedScratch);wipeSecret(learnedScratch,sizeof(LearnedLogin));
    if(learned!=0)return learned==1&&prefs.remove(key);
  }
  LoginRecord old{};int status=loadLogin(id,old);wipeSecret(&old,sizeof old);
  return status==0||(status==1&&prefs.remove(key));
}
static bool profileAutoLogin(int index){
  SlotRecall id{};LoginRecord q{};
  if(!loginIdentity(index,id))return false;
  if(id.kind!=SLOT_RECALL_SSH&&learnedScratch){
    int learned=loadLearned(id,*learnedScratch);wipeSecret(learnedScratch,sizeof(LearnedLogin));
    if(learned!=0)return learned==1;
  }
  bool enabled=loadLogin(id,q)==1;
  wipeSecret(&q,sizeof q);return enabled;
}
static void cancelMatchingTnLogins(const SlotRecall& id);
static bool forgetProfileLogin(int index){
  SlotRecall id{};
  if(!loginIdentity(index,id)||!eraseLogin(id))return false;
  cancelMatchingTnLogins(id);
  return true;
}
static void cancelTnLogin(){
  if(!tn||!tnLoginRecords)return;
  const int i=tnIndex();
  if(i>=0&&i<SESSION_SLOTS){
    if(tn->loginPhase)wipeSecret(&tnLoginRecords[i],sizeof(LoginRecord));
    if(tnLearned&&tn->loginPhase==3)wipeSecret(&tnLearned[i],sizeof(LearnedLogin));
  }
  const bool wasLogin=tn->loginPhase!=0;
  tn->loginPhase=0;tn->loginScreenReady=false;tn->loginWaitReason=0;
  tn->learnReplayStep=0;
  if(wasLogin&&chb)markOIA();
}
static void cancelMatchingTnLogins(const SlotRecall& id){
  TnContextScope restore(tn);
  for(int i=0;i<SESSION_SLOTS;i++){
    tn=&tnSlots[i];
    if(tn->loginPhase==3&&startupIdentityEquals(tnLearned[i].identity,id))cancelTnLogin();
    else if(tn->loginPhase&&startupIdentityEquals(tnLoginRecords[i].identity,id))cancelTnLogin();
  }
}
static void currentTnIdentity(SlotRecall& id);
static void currentTnIdentity(SlotRecall& id){
  id=SlotRecall{};id.magic=SLOT_RECALL_MAGIC;
  id.kind=cfgTls?SLOT_RECALL_TLS:SLOT_RECALL_TCP;id.port=cfgPort;
  strlcpy(id.name,curConnName,sizeof id.name);strlcpy(id.host,cfgHost,sizeof id.host);
}
static void armTnLogin(){
  cancelTnLogin();
  SlotRecall id{};currentTnIdentity(id);
  int learned=loadLearned(id,tnLearned[tnIndex()]);
  if(learned==1){
    tn->loginPhase=3;tn->learnReplayStep=0;tn->loginAt=millis();markOIA();
    ESP3270_LOGF("Auto-login #%d: armed learned record (%u steps, format %u)\n",
      tnIndex()+1,(unsigned)tnLearned[tnIndex()].count,
      tnLearned[tnIndex()].magic==LEARN_MAGIC?3U:2U);
    return;
  }
  if(learned<0||loadLogin(id,tnLoginRecords[tnIndex()])!=1)return;
  tn->loginPhase=1;tn->loginAt=millis();markOIA();
  ESP3270_LOGF("Auto-login #%d: armed method %u\n",tnIndex()+1,(unsigned)tnLoginRecords[tnIndex()].layout);
}
// Hash the exact pre-edit screen, including the field layout, any prefilled
// values and host MDTs. Normalize null/space only for protected text.
// A changed screen, unformatted screen or unknown geometry never replays.
static bool loginScreenFingerprint(uint8_t digest[32]){
  if(!chb||!fab||(ROWS!=24&&ROWS!=32&&ROWS!=43)||N!=ROWS*COLS)return false;
  mbedtls_sha256_context context;
  mbedtls_sha256_init(&context);
  int rc=mbedtls_sha256_starts_ret(&context,0);
  const uint8_t dims[2]={(uint8_t)ROWS,(uint8_t)COLS};
  if(!rc)rc=mbedtls_sha256_update_ret(&context,dims,sizeof dims);
  uint8_t block[128];unsigned used=0,fields=0,protectedChars=0;
  uint8_t attr=lastFAattr();
  for(int p=0;p<N&&!rc;p++){
    if(isFA(p)){
      attr=fab[p]&0x3f;++fields;block[used++]=0x80|attr;block[used++]=0;
    }else{
      uint8_t value=chb[p];
      if(attr&0x20){
        if(!value)value=0x40;
        if((attr&0x0c)!=0x0c&&value!=0x40&&E2A[value]!=' ')++protectedChars;
      }
      block[used++]=0;block[used++]=value;
    }
    if(used==sizeof block){rc=mbedtls_sha256_update_ret(&context,block,used);used=0;}
  }
  if(!rc&&used)rc=mbedtls_sha256_update_ret(&context,block,used);
  if(!rc)rc=mbedtls_sha256_finish_ret(&context,digest);
  mbedtls_sha256_free(&context);wipeSecret(block,sizeof block);
  if(rc||!fields||protectedChars<4){wipeSecret(digest,32);return false;}
  return true;
}
// LOG3: first half covers the whole field layout and pre-edit input data;
// second half covers visible protected text near recorded fields. Changes
// to banners elsewhere, MDT, null-vs-space and protected digit values
// do not invalidate a login. Exact positions and field attributes still
// matter. If local labels are too sparse, use all visible protected text.
// If the entire formatted screen has fewer than four protected letters,
// use a separate full-screen digest domain and preserve every protected
// byte including digits and punctuation (rather than the rich-label
// normalization). A text-free panel still has to match its entire field
// layout, input baseline and protected area; unformatted screens never
// replay. Hidden credentials still require an exact blank hidden field.
// Old rich-label LOG3 fingerprints are byte-for-byte unchanged.
// No credentials or screen contents are emitted to Serial.
static bool loginLearnDigest(const LearnedStep& st,bool labels,uint8_t* result);
static bool loginLearnDigest(const LearnedStep& st,bool labels,uint8_t* result){
  if(!chb||!fab||(ROWS!=24&&ROWS!=32&&ROWS!=43)||N!=ROWS*COLS)return false;
  bool nearby[MAXROWS]={};
  unsigned letters[MAXROWS]={};
  bool sparse=false;
  if(labels){
    uint8_t a=lastFAattr();
    for(int p=0;p<N;p++){
      if(isFA(p)){a=fab[p]&0x3f;continue;}
      if(!(a&0x20)||(a&0x0c)==0x0c)continue;
      uint8_t c=E2A[chb[p]];
      if((c>='A'&&c<='Z')||(c>='a'&&c<='z'))++letters[p/COLS];
    }
    bool all=st.fields==0;
    for(unsigned i=0;i<st.fields;i++){
      if(st.edited[i].start>=N)return false;
      int r=st.edited[i].start/COLS;
      nearby[r]=true;if(r>0)nearby[r-1]=true;
      if(letters[r]+(r>0?letters[r-1]:0)<4)all=true;
    }
    if(all)for(int r=0;r<ROWS;r++)nearby[r]=true;
    unsigned count=0;for(int r=0;r<ROWS;r++)if(nearby[r])count+=letters[r];
    sparse=count<4;
    // Some hosts present only a short prompt, punctuation, unprotected
    // text or a blank nondisplay input panel. Hash the entire protected
    // display in that case; never simply skip the label comparison.
    if(sparse)for(int r=0;r<ROWS;r++)nearby[r]=true;
  }
  mbedtls_sha256_context context;mbedtls_sha256_init(&context);
  int rc=mbedtls_sha256_starts_ret(&context,0);
  // Existing LOG3 domains: 0 = layout, 1 = rich labels. New 2 = sparse
  // full-screen protected text. Legacy records cannot accidentally match
  // a sparse panel just because its field layout is the same.
  const uint8_t dims[3]={(uint8_t)ROWS,(uint8_t)COLS,(uint8_t)(labels?(sparse?2:1):0)};
  if(!rc)rc=mbedtls_sha256_update_ret(&context,dims,sizeof dims);
  uint8_t block[128],hash[32];unsigned used=0,fields=0;
  uint8_t attr=lastFAattr();
  for(int p=0;p<N&&!rc;p++){
    uint8_t tag=0,value=0;
    if(isFA(p)){
      attr=fab[p]&0x3e;++fields;
      if(!labels)tag=0x80|attr;
    }else if(!labels&&!(attr&0x20)){
      tag=1;value=chb[p]?chb[p]:0x40; // exact input, except blank representation
    }else if(labels&&nearby[p/COLS]&&(attr&0x20)&&(attr&0x0c)!=0x0c){
      tag=2;value=chb[p]?chb[p]:0x40;
      uint8_t c=E2A[value];
      if(!sparse&&c>='0'&&c<='9')value=0xf0; // normalize digits only for rich-label panels
    }
    block[used++]=tag;block[used++]=value;
    if(used==sizeof block){rc=mbedtls_sha256_update_ret(&context,block,used);used=0;}
  }
  if(!rc&&used)rc=mbedtls_sha256_update_ret(&context,block,used);
  if(!rc)rc=mbedtls_sha256_finish_ret(&context,hash);
  mbedtls_sha256_free(&context);wipeSecret(block,sizeof block);
  if(!rc&&fields)memcpy(result,hash,16);else wipeSecret(result,16);
  wipeSecret(hash,sizeof hash);return !rc&&fields;
}
static bool validateLearnField(const LearnedField& f);
static bool validateLearnField(const LearnedField& f){
  if(f.start>=N||isFA(f.start))return false;
  const int fa=(f.start+N-1)%N;
  if(!isFA(fa)||(fab[fa]&0x3e)!=f.attr||(fab[fa]&0x20)||fieldTail(f.start)+1!=f.capacity)return false;
  if((f.attr&0x0c)==0x0c){
    for(unsigned j=0;j<f.capacity;j++)if(chb[(f.start+j)%N]&&chb[(f.start+j)%N]!=0x40)return false;
  }
  return true;
}
static void reportLoginWait(uint8_t reason,const char* detail){
  if(tn->loginWaitReason==reason)return;
  tn->loginWaitReason=reason;markOIA();
  ESP3270_LOGF("Auto-login #%d step %u: %s\n",tnIndex()+1,tn->loginPhase==3?(unsigned)tn->learnReplayStep+1:(unsigned)tn->loginPhase,detail);
}
static void serviceLearnedReplay(){
  LearnedLogin& q=tnLearned[tnIndex()];
  const unsigned step=tn->learnReplayStep;
  if(step>=q.count){cancelTnLogin();return;}
  const LearnedStep& st=q.steps[step];
  uint8_t hash[32];
  if(st.rows!=ROWS){reportLoginWait(1,"waiting for recorded terminal size");return;}
  if(q.magic==LEARN_MAGIC_V2){
    if(!loginScreenFingerprint(hash)||memcmp(hash,st.fingerprint,32)){
      reportLoginWait(2,"old exact screen differs; configure a new login method");return;
    }
  }else{
    if(!loginLearnDigest(st,false,hash)||memcmp(hash,st.fingerprint,16)){
      reportLoginWait(3,"waiting for recorded field layout / input baseline");return;
    }
    if(!loginLearnDigest(st,true,hash)||memcmp(hash,st.fingerprint+16,16)){
      reportLoginWait(4,"waiting for recorded login labels");return;
    }
  }
  // Validate every field before mutating any screen cell.
  for(unsigned i=0;i<st.fields;i++)if(!validateLearnField(st.edited[i])){
    reportLoginWait(5,"recorded field changed or hidden field not blank");return;
  }
  tn->loginWaitReason=0;markOIA();
  ESP3270_LOGF("Auto-login #%d: matched step %u/%u; sending Enter\n",tnIndex()+1,step+1,(unsigned)q.count);
  uint16_t secretStart[LEARN_MAX_FIELDS]={},secretLength[LEARN_MAX_FIELDS]={};unsigned secrets=0;
  for(unsigned i=0;i<st.fields;i++){
    const LearnedField& f=st.edited[i];
    const int fa=(f.start+N-1)%N;
    for(unsigned j=0;j<f.capacity;j++){
      int p=(f.start+j)%N;chb[p]=j<f.len?f.data[j]:0;xfg[p]=xhl[p]=0;touch(p);
    }
    fab[fa]|=1;
    if((f.attr&0x0c)==0x0c){secretStart[secrets]=f.start;secretLength[secrets++]=f.capacity;}
  }
  setCursor(st.cursor);
  const bool sent=sendAID(AID_ENTER);
  // netStop may wipe the replay record on a failed write; use local positions.
  for(unsigned i=0;i<secrets;i++){
    int fa=(secretStart[i]+N-1)%N;
    for(unsigned j=0;j<secretLength[i];j++){int p=(secretStart[i]+j)%N;chb[p]=0;touch(p);}
    fab[fa]&=~1;
  }
  wipeSecret(outb,TX_CHUNK);
  if(sent&&tn->loginPhase==3&&step+1<q.count){
    wipeSecret(&q.steps[step],sizeof(LearnedStep));
    tn->learnReplayStep=step+1;tn->loginAt=millis();tn->loginWaitReason=0;
  }else{
    if(sent)ESP3270_LOGF("Auto-login #%d: sequence sent; host controls authentication result\n",tnIndex()+1);
    else ESP3270_LOGF("Auto-login #%d: send failed; no retry\n",tnIndex()+1);
    cancelTnLogin();
  } // no retry, no post-login recording or replay
}
// Require a unique, visible, protected text anchor within a single row.
// A match in user data or a nondisplay field does not count.
static bool loginAnchor(const char* phrase){
  const int len=strlen(phrase);int matches=0;
  bool nonblank=false;for(int j=0;j<len;j++)if(phrase[j]!=' ')nonblank=true;
  if(!nonblank)return false;
  uint8_t attr=lastFAattr();
  for(int a=0;a<N;a++){
    if(isFA(a)){attr=fab[a]&0x3f;continue;}
    if(!(attr&0x20)||(attr&0x0c)==0x0c||a%COLS+len>COLS)continue;
    int j=0;for(;j<len;j++){
      if(isFA(a+j)||E2A[chb[a+j]]!=(uint8_t)phrase[j])break;
    }
    if(j==len&&++matches>1)return false;
  }
  return matches==1;
}
// Verify exact field start, type, capacity, and blank contents, before writing.
// Never put a password into an unformatted or visible field.
static int loginField(int row,int col,const char* value,bool secret){
  if(row<1||row>ROWS||col<1||col>COLS)return -1;
  const int a=(row-1)*COLS+col-1;
  const int f=(a+N-1)%N;
  if(isFA(a)||!isFA(f)||(fab[f]&0x20)||(((fab[f]&0x0c)==0x0c)!=secret))return -1;
  const int len=strlen(value);
  if(!len||len>fieldTail(a)+1)return -1;
  for(int j=0;j<len;j++){
    const uint8_t c=value[j];
    if(!A2E[c]||((fab[f]&0x10)&&!((c>='0'&&c<='9')||c=='.'||c=='-')))return -1;
  }
  for(int p=a;p!=f&&!isFA(p);p=(p+1)%N)
    if(chb[p]&&chb[p]!=0x40)return -1;
  return a;
}
// Locate the formatted field the host has selected for keyboard entry.
// Do not guess a field on an unformatted screen or a protected cursor.
static int focusedLoginField(const char* value,bool secret){
  if(!chb||!fab||cur<0||cur>=N||isFA(cur))return -1;
  const int f=fieldStart(cur);
  if(f<0)return -1;
  const int a=(f+1)%N;
  return loginField(a/COLS+1,a%COLS+1,value,secret);
}
static int loginInputCount(bool secret){
  int count=0;
  for(int a=0;a<N;a++)if(isFA(a)&&!(fab[a]&0x20)&&
      !isFA((a+1)%N)&&(((fab[a]&0x0c)==0x0c)==secret))++count;
  return count;
}
static bool selectLoginFields(const LoginRecord& q,bool user,int& u,int& p){
  u=p=-1;
  if(q.layout==LOGIN_TAB){
    if(!user||(u=focusedLoginField(q.username,false))<0)return false;
    // A 3270 Tab goes to the next unprotected field after this one.
    // Resolve from the username field end, not from a cursor which may
    // already auto-advance when the username fills the field exactly.
    const int next=nextUnprot((u+fieldTail(u)+1)%N);
    if(next==u)return false;
    p=loginField(next/COLS+1,next%COLS+1,q.password,true);
    return p>=0&&p!=u;
  }
  if(q.layout==LOGIN_ENTER){
    if(user){
      // The host cursor selects the username even if optional visible fields
      // exist. A hidden input here means the combined method is required.
      if(loginInputCount(true)!=0)return false;
      return (u=focusedLoginField(q.username,false))>=0;
    }
    // The fresh host response must focus the single hidden password field.
    if(loginInputCount(true)!=1)return false;
    return (p=focusedLoginField(q.password,true))>=0;
  }
  // Preserve older explicit coordinates and protected label requirements.
  const bool pass=!user||q.layout==LOGIN_COMBINED;
  if(user&&(!loginAnchor(q.userText)||(u=loginField(q.userRow,q.userCol,q.username,false))<0))return false;
  if(pass&&(!loginAnchor(q.passText)||(p=loginField(q.passRow,q.passCol,q.password,true))<0))return false;
  return !(user&&pass&&u==p);
}
static const char* loginMethodName(uint8_t layout){
  return layout==LOGIN_TAB||layout==LOGIN_COMBINED?"Username TAB Password ENTER":
    layout==LOGIN_ENTER||layout==LOGIN_SEPARATE?"Username ENTER Password ENTER":"SSH username / password";
}
static void fillLoginField(int a,const char* value){
  const int f=(a+N-1)%N;
  for(int j=0;value[j];++j){
    int p=(a+j)%N;chb[p]=A2E[(uint8_t)value[j]];xfg[p]=xhl[p]=0;touch(p);
  }
  fab[f]|=1;
  int nx=(a+strlen(value))%N;
  setCursor(isFA(nx)?nextUnprot(nx):nx);
}
static void serviceTnLogin(){
  if(!tn->loginPhase)return;
  if(!sessionUp||(uint32_t)(millis()-tn->loginAt)>45000U){
    if(sessionUp){
      ESP3270_LOGF("Auto-login #%d: timeout (fresh=%u locked=%u lastReason=%u); manual login\n",
        tnIndex()+1,(unsigned)tn->loginScreenReady,(unsigned)kbLocked,(unsigned)tn->loginWaitReason);
      inhibit("AUTO-LOGIN: MANUAL");
    }
    cancelTnLogin();return;
  }
  if(!tn->loginScreenReady||kbLocked||recLen||tstate!=S_DATA||
     ((uint32_t)(millis()-tn->loginWriteAt)<75U&&
      (uint32_t)(millis()-tn->loginReadyAt)<500U))return;
  tn->loginScreenReady=false; // at most once per completed update
  if(tn->loginPhase==3){serviceLearnedReplay();return;}
  LoginRecord& q=tnLoginRecords[tnIndex()];
  const bool user=tn->loginPhase==1;
  const bool pass=!user||q.layout==LOGIN_COMBINED||q.layout==LOGIN_TAB;
  int u=-1,p=-1;
  if(!selectLoginFields(q,user,u,p)){
    reportLoginWait(6,"waiting for matching blank login field(s)");return;
  }
  tn->loginWaitReason=0;markOIA();
  if(user)fillLoginField(u,q.username);
  if(pass)fillLoginField(p,q.password);
  // Do not retry a transmitted credential, even on server rejection.
  const int passLen=pass?strlen(q.password):0; // netStop may wipe q during a failed TX
  const bool sent=sendAID(AID_ENTER);
  if(pass){
    const int f=(p+N-1)%N;
    for(int j=0;j<passLen;++j){int pos=(p+j)%N;chb[pos]=0;touch(pos);}
    fab[f]&=~1;
  }
  wipeSecret(outb,TX_CHUNK); // TX scratch can contain encoded credentials
  if(sent&&user&&!pass&&tn->loginPhase==1){
    wipeSecret(q.username,sizeof q.username);
    tn->loginPhase=2;tn->loginAt=millis();
    ESP3270_LOGF("Auto-login #%d: username sent; waiting for password screen\n",tnIndex()+1);
  }else{
    if(sent)ESP3270_LOGF("Auto-login #%d: credentials sent; host controls authentication result\n",tnIndex()+1);
    cancelTnLogin();
  }
}

// SSH terminal buffers. The display task owns cells/parser; the worker owns
// libssh. Each queue has exactly one producer and one consumer.
struct SshByteRing {
  uint8_t* data = nullptr;
  uint8_t* escapeFlags = nullptr; // TX only; PSRAM, same indexing as data
  uint32_t cap = 0, rd = 0, wr = 0;
  void init(uint8_t* p, uint32_t n,uint8_t* flags=nullptr) { data=p;escapeFlags=flags;cap=n;rd=wr=0; }
  uint32_t used() const {
    uint32_t r=__atomic_load_n(&rd,__ATOMIC_ACQUIRE);
    return __atomic_load_n(&wr,__ATOMIC_ACQUIRE)-r;
  }
  uint32_t space() const { return cap-used(); }
  bool push(const uint8_t* p, uint32_t n,bool standaloneEscape=false) {
    if (!cap || n>space()||(standaloneEscape&&(!escapeFlags||n!=1||p[0]!=27))) return false;
    uint32_t w=__atomic_load_n(&wr,__ATOMIC_RELAXED), i=w%cap;
    uint32_t a=n<cap-i?n:cap-i;
    memcpy(data+i,p,a); memcpy(data,p+a,n-a);
    // Publish byte data and its boundary marker in the same release store.
    if(escapeFlags){
      memset(escapeFlags+i,0,a);memset(escapeFlags,0,n-a);
      if(standaloneEscape)escapeFlags[i]=1;
    }
    __atomic_store_n(&wr,w+n,__ATOMIC_RELEASE); return true;
  }
  uint32_t peek(uint8_t* p, uint32_t n,bool* standaloneEscape=nullptr) const {
    if(standaloneEscape)*standaloneEscape=false;
    if (!cap) return 0;
    uint32_t r=__atomic_load_n(&rd,__ATOMIC_RELAXED), count=used(), i=r%cap;
    if(n>count)n=count;
    // Ordinary escape-prefixed arrow/function keys and terminal replies are
    // not marked. Only a physical standalone Escape creates a boundary.
    if(standaloneEscape&&escapeFlags&&n){
      if(escapeFlags[i]){n=1;*standaloneEscape=true;}
      else{
        uint32_t a=n<cap-i?n:cap-i;
        const uint8_t* hit=(const uint8_t*)memchr(escapeFlags+i,1,a);
        if(hit)n=(uint32_t)(hit-(escapeFlags+i));
        else if(n>a){
          hit=(const uint8_t*)memchr(escapeFlags,1,n-a);
          if(hit)n=a+(uint32_t)(hit-escapeFlags);
        }
      }
    }
    uint32_t a=n<cap-i?n:cap-i;
    memcpy(p,data+i,a); memcpy(p+a,data,n-a); return n;
  }
  void consume(uint32_t n) {
    __atomic_store_n(&rd,__atomic_load_n(&rd,__ATOMIC_RELAXED)+n,__ATOMIC_RELEASE);
  }
  uint32_t pop(uint8_t* p,uint32_t n) { n=peek(p,n); consume(n); return n; }
  // Direct spans are RX-only (no Escape flags). Producer owns wr and
  // consumer owns rd. Pointers remain valid until publish/consume respectively.
  uint8_t* writeSpan(uint32_t& n){
    if(!cap||escapeFlags){n=0;return nullptr;}
    const uint32_t w=__atomic_load_n(&wr,__ATOMIC_RELAXED);
    const uint32_t free=cap-(w-__atomic_load_n(&rd,__ATOMIC_ACQUIRE));
    const uint32_t i=w%cap;
    if(n>free)n=free;if(n>cap-i)n=cap-i;
    return n?data+i:nullptr;
  }
  void publish(uint32_t n){
    __atomic_store_n(&wr,__atomic_load_n(&wr,__ATOMIC_RELAXED)+n,__ATOMIC_RELEASE);
  }
  const uint8_t* readSpan(uint32_t& n) const{
    if(!cap||escapeFlags){n=0;return nullptr;}
    const uint32_t r=__atomic_load_n(&rd,__ATOMIC_RELAXED);
    const uint32_t count=__atomic_load_n(&wr,__ATOMIC_ACQUIRE)-r;
    const uint32_t i=r%cap;
    if(n>count)n=count;if(n>cap-i)n=cap-i;
    return n?data+i:nullptr;
  }
};
struct SshTermMemory {
  uint16_t cells[2][MAXN], painted[MAXN];
  uint8_t rx[65536], tx[2048], txEscape[2048]; // PSRAM only; RX parsed in-place
};
struct SshVt;
struct SshTerminalContext {
  SshTermMemory* memory=nullptr;
  SshByteRing rx,tx;
  SshVt* parser=nullptr;
  SshProfile profile{};
  int rows=32;
  uint32_t fullAt=0,lastPaint=0,lastBlink=0,lastKeyAt=0;
  bool txFull=false,cursor=true,framePending=false,keyPaint=false,escapeRefresh=false;
  uint32_t escapeAt=0; // main/display task only
  int paintRow=0;
  uint32_t lastAuditAt=0; // main/display task, safe renderer only
};
static SshTerminalContext* sshUi=nullptr; // main/display task only
#define sshTermMem (sshUi->memory)
#define sshRx (sshUi->rx)
#define sshTx (sshUi->tx)
#define sshTermRows (sshUi->rows)
#define sshTxFullAt (sshUi->fullAt)
#define sshTxFull (sshUi->txFull)
#define sshVt (*sshUi->parser)
#define sshLastPaint (sshUi->lastPaint)
#define sshLastBlink (sshUi->lastBlink)
#define sshCursor (sshUi->cursor)
#define sshFramePending (sshUi->framePending)
#define sshKeyPaint (sshUi->keyPaint)
#define sshPaintRow (sshUi->paintRow)
static bool sshQueueInput(const uint8_t* p,size_t n,bool standaloneEscape) {
  if(sshTx.push(p,n,standaloneEscape)){
    // A key immediately wakes the idle worker, even during its longer wait.
    // It is still the sole owner of libssh; enqueue never performs I/O.
    if(sshInputWakeTask)xTaskNotifyGive(sshInputWakeTask);
    return true;
  }
  sshTxFull=true; sshTxFullAt=millis(); return false;
}
// Compact ASCII xterm/ANSI emulator. High-bit text is decoded as UTF-8,
// with common box drawing characters approximated using ASCII glyphs.
struct SshVt {
  enum { GROUND, ESC, CSI, OSC, STR, STR_ESC, CHARSET, HASH };
  int state=GROUND, bank=0, x=0,y=0,top=0,bottom=31;
  int sx[2]={},sy[2]={}, sf[2]={7,7},sb[2]={}, sa[2]={};
  bool so[2]={},sw[2]={true,true},sp[2]={},sg0[2]={},sg1[2]={},ss[2]={};
  int primaryTop=0,primaryBottom=31;bool primaryOrigin=false;
  int fg=7,bg=0,attr=0, params[16]={}, np=0, charBank=0;
  uint16_t colonParams=0;uint8_t csiPrefix=0,csiIntermediate=0;
  bool tabs[COLS]={};
  bool vtDirty[MAXROWS]={}, valid[MAXROWS]={}, privateMode=false, skip=false;
  bool wrap=true,pending=false, origin=false, insert=false, newline=false;
  bool appCursor=false, cursorVisible=true,gfx[2]={}, shift=false;
  unsigned utfLeft=0; uint32_t utf=0;
  uint8_t lastPrinted=0;
  // Coalesce same-direction scrolls of the identical full-width region.
  // Different regions, alternate screens or opposite directions fall back
  // to ordinary changed-cell rendering.
  int pendingScroll=0,scrollFirst=0,scrollLast=0;
  bool scrollBlocked=false;
  void clearScroll(){pendingScroll=0;scrollBlocked=false;scrollFirst=scrollLast=0;}
  void blockScroll(){pendingScroll=0;scrollBlocked=true;}
  int clip(int v,int low,int high) {return v<low?low:v>high?high:v;}
  uint16_t* screen(){return sshTermMem->cells[bank];}
  uint16_t cell(uint8_t c){return uint16_t(c)|(fg<<8)|(bg<<11)|attr;}
  void mark(int r){if(r>=0&&r<sshTermRows)vtDirty[r]=true;}
  void all(){for(int r=0;r<sshTermRows;r++)vtDirty[r]=true;}
  void move(int r,int c){
    const int newRow=clip(r,0,sshTermRows-1),newCol=clip(c,0,COLS-1);
    if(cursorVisible){mark(y);mark(newRow);}
    y=newRow;x=newCol;pending=false;
  }
  void erase(int first,int end){
    first=clip(first,0,sshTermRows*COLS);end=clip(end,first,sshTermRows*COLS);
    uint16_t blankCell=cell(' ');uint16_t* cells=screen();
    while(first<end){
      int rr=first/COLS,stopAt=(rr+1)*COLS;if(stopAt>end)stopAt=end;
      // Existing identical blanks do not need another framebuffer pass.
      if(!vtDirty[rr]){
        while(first<stopAt&&cells[first]==blankCell)++first;
        if(first<stopAt)mark(rr);
      }
      while(first<stopAt)cells[first++]=blankCell;
    }
  }
  void scroll(int a,int b,int n){
    if(a>b||a<0||b>=sshTermRows||!n)return;
    int count=clip(n>0?n:-n,1,b-a+1), remain=b-a+1-count;
    if(!scrollBlocked){
      int delta=n>0?count:-count;
      int sum=pendingScroll+delta;
      const int height=b-a+1;
      if((pendingScroll&&(a!=scrollFirst||b!=scrollLast))||sum>=height||sum<=-height||
         (pendingScroll>0&&delta<0)||(pendingScroll<0&&delta>0))blockScroll();
      else {pendingScroll=sum;scrollFirst=a;scrollLast=b;}
    }
    uint16_t* p=screen()+a*COLS;
    if(n>0){memmove(p,p+count*COLS,remain*COLS*sizeof(*p));erase((b-count+1)*COLS,(b+1)*COLS);}
    else{memmove(p+count*COLS,p,remain*COLS*sizeof(*p));erase(a*COLS,(a+count)*COLS);}
    for(int r=a;r<=b;r++)mark(r);
  }
  void index(bool reverse=false){
    pending=false;
    if(!reverse&&y==bottom)scroll(top,bottom,1);
    else if(reverse&&y==top)scroll(top,bottom,-1);
    else move(y+(reverse?-1:1),x);
  }
  void save(){
    sx[bank]=x;sy[bank]=y;sf[bank]=fg;sb[bank]=bg;sa[bank]=attr;
    so[bank]=origin;sw[bank]=wrap;sp[bank]=pending;
    sg0[bank]=gfx[0];sg1[bank]=gfx[1];ss[bank]=shift;
  }
  void restore(){
    fg=sf[bank];bg=sb[bank];attr=sa[bank];origin=so[bank];wrap=sw[bank];
    gfx[0]=sg0[bank];gfx[1]=sg1[bank];shift=ss[bank];
    move(origin?clip(sy[bank],top,bottom):sy[bank],sx[bank]);pending=sp[bank]&&wrap&&x==COLS-1;
  }
  void defaultTabs(){for(int i=0;i<COLS;i++)tabs[i]=i>0&&i%8==0;}
  void tabMove(int count,bool backward=false){
    int col=x;count=clip(count,1,COLS);
    while(count--){
      if(backward){while(col>0){--col;if(tabs[col])break;}}
      else {while(col<COLS-1){++col;if(tabs[col])break;}}
    }
    move(y,col);
  }
  void softReset(){
    // DECSTR resets editing/mode state but does not erase screen contents.
    top=0;bottom=sshTermRows-1;wrap=true;pending=origin=insert=newline=appCursor=shift=false;
    fg=7;bg=attr=0;cursorVisible=true;gfx[0]=gfx[1]=false;utfLeft=0;lastPrinted=0;
    sx[bank]=sy[bank]=sb[bank]=sa[bank]=0;sf[bank]=7;
    so[bank]=sp[bank]=sg0[bank]=sg1[bank]=ss[bank]=false;sw[bank]=true;
    mark(y);
  }
  void reset(){
    state=GROUND;bank=0;fg=7;bg=attr=0;top=0;bottom=sshTermRows-1;
    x=y=0;wrap=true;pending=origin=insert=newline=appCursor=shift=false;
    cursorVisible=true;gfx[0]=gfx[1]=false;utfLeft=0;utf=0;lastPrinted=0;
    primaryTop=0;primaryBottom=sshTermRows-1;primaryOrigin=false;defaultTabs();
    colonParams=0;csiPrefix=csiIntermediate=0;
    for(int i=0;i<2;i++){
      sx[i]=sy[i]=sb[i]=sa[i]=0;sf[i]=7;
      so[i]=sp[i]=sg0[i]=sg1[i]=ss[i]=false;sw[i]=true;
    }
    for(int i=0;i<2;i++)for(int j=0;j<sshTermRows*COLS;j++)sshTermMem->cells[i][j]=cell(' ');
    memset(valid,0,sizeof valid);clearScroll();all();
  }
  void alternate(bool on,bool saveCursor){
    if(on&&bank==0){
      blockScroll();if(saveCursor)save();
      primaryTop=top;primaryBottom=bottom;primaryOrigin=origin;
      bank=1;top=0;bottom=sshTermRows-1;origin=false;
      move(0,0);erase(0,sshTermRows*COLS);all();
    }else if(!on&&bank==1){
      blockScroll();bank=0;top=primaryTop;bottom=primaryBottom;origin=primaryOrigin;
      if(saveCursor)restore();else move(origin?top:0,0);all();
    }
  }
  void put(uint8_t c){
    if(pending){if(wrap){x=0;index();}pending=false;}
    if(gfx[shift?1:0]){if(c=='q')c='-';else if(c=='x')c='|';else if(c=='j'||c=='k'||c=='l'||c=='m'||c=='n'||(c>='t'&&c<='w'))c='+';}
    uint16_t* p=screen()+y*COLS;
    const bool shifted=insert&&x<COLS-1;
    if(shifted)memmove(p+x+1,p+x,(COLS-x-1)*sizeof(*p));
    lastPrinted=c;
    const uint16_t nextCell=cell(c);
    if(shifted||cursorVisible||p[x]!=nextCell)mark(y);
    p[x]=nextCell;
    if(x==COLS-1)pending=wrap;else x++;
  }
  // Fast case: printable ASCII, normal character set, replace mode.
  // Feed escapes, control bytes, graphics sets and split UTF-8 through
  // the exact original state machine. Never skip or reorder a byte.
  void feedBlock(const uint8_t* data,uint32_t len){
    uint32_t i=0;
    while(i<len){
      if(state!=GROUND||utfLeft||insert||gfx[shift?1:0]||data[i]<32||data[i]>=127){
        feed(data[i++]);continue;
      }
      if(pending){if(wrap){x=0;index();}pending=false;}
      const uint32_t limit=(len-i<(uint32_t)(COLS-x))?len-i:(uint32_t)(COLS-x);
      uint32_t n=1;
      while(n<limit&&data[i+n]>=32&&data[i+n]<127)n++;
      const uint16_t style=cell(0);
      uint16_t* dest=screen()+y*COLS+x;
      uint32_t j=0;
      if(!cursorVisible&&!vtDirty[y]){
        // Full-screen apps often resend unchanged text with a hidden cursor.
        // Once any cell changes, the normal fast write loop handles the rest.
        while(j<n&&dest[j]==(style|data[i+j]))++j;
        if(j<n)mark(y);
      }else mark(y);
      for(;j<n;j++)dest[j]=style|data[i+j];
      lastPrinted=data[i+n-1];i+=n;
      if(x+(int)n==COLS){x=COLS-1;pending=wrap;}
      else x+=(int)n;
    }
  }
  int p(int i,int def=1){return i<np&&params[i]?params[i]:def;}
  void reply(const char* s){
    sshQueueInput((const uint8_t*)s,strlen(s),false);
  }
  // Match the actual 3279-style palette used by VGA8Controller. The
  // hardware has eight entries, so normal/bright variants share colors.
  int ansi16(int n){return n==8?7:n&7;} // approximate bright black/gray visibly
  int rgbToVga(int r,int g,int b){
    static const uint8_t pal[8][3]={{0,0,0},{255,0,0},{0,170,85},{255,255,0},
      {85,85,255},{255,0,255},{85,255,255},{255,255,255}};
    r=clip(r,0,255);g=clip(g,0,255);b=clip(b,0,255);
    int best=0,dist=200000;
    for(int i=0;i<8;i++){
      int dr=r-pal[i][0],dg=g-pal[i][1],db=b-pal[i][2];
      int d=dr*dr+dg*dg+db*db;if(d<dist){dist=d;best=i;}
    }
    return best;
  }
  int indexedToVga(int n){
    n=clip(n,0,255);
    if(n<16)return ansi16(n);
    if(n>=232){int v=8+10*(n-232);return rgbToVga(v,v,v);}
    static const uint8_t level[]={0,95,135,175,215,255};
    n-=16;return rgbToVga(level[n/36],level[(n/6)%6],level[n%6]);
  }
  void sgr(){
    for(int i=0;i<np;i++){
      int a=params[i];
      // Colon-separated SGR subparameters form one group; do not treat
      // their RGB components or underline style as independent SGR codes.
      int end=i;
      while(end+1<np&&(colonParams&(1U<<(end+1))))end++;
      if(end>i){
        int color=-1;
        if(a==4){if(params[i+1])attr|=0x4000;else attr&=~0x4000;}
        else if(a==38||a==48){
          int count=end-i;
          if(params[i+1]==5&&count==2)color=indexedToVga(params[i+2]);
          else if(params[i+1]==2&&(count==4||(count==5&&params[i+2]==0))){
            int first=end-2;color=rgbToVga(params[first],params[first+1],params[first+2]);
          }
          if(color>=0){if(a==38)fg=color;else bg=color;}
        }
        i=end;continue;
      }
      if(a==0){fg=7;bg=attr=0;}
      else if(a==4)attr|=0x4000;
      else if(a==24)attr&=~0x4000;
      else if(a==7)attr|=0x8000;
      else if(a==27)attr&=~0x8000;
      else if(a>=30&&a<=37)fg=a-30;
      else if(a>=40&&a<=47)bg=a-40;
      else if(a>=90&&a<=97)fg=ansi16(a-90+8);
      else if(a>=100&&a<=107)bg=ansi16(a-100+8);
      else if(a==39)fg=7;
      else if(a==49)bg=0;
      else if(a==38||a==48){
        // Extended SGR colors (semicolon form): preserve foreground/background
        // independently, and never interpret RGB components as other SGR codes.
        if(i+1>=np)break;
        int mode=params[++i],color;
        if(mode==5&&i+1<np){color=indexedToVga(params[i+1]);i++;}
        else if(mode==2&&i+3<np){color=rgbToVga(params[i+1],params[i+2],params[i+3]);i+=3;}
        else break;
        if(a==38)fg=color;else bg=color;
      }
    }
  }
  void csi(uint8_t c){
    int a=p(0), rmin=origin?top:0,rmax=origin?bottom:sshTermRows-1;
    int pos=y*COLS+x,n=clip(a,1,COLS-x);uint16_t* q=screen()+y*COLS;
    if(csiIntermediate){
      if(!csiPrefix&&csiIntermediate=='!'&&c=='p')softReset();
      return;
    }
    if(csiPrefix=='>'){
      if(c=='c'&&params[0]==0)reply("\033[>0;0;0c");
      return;
    }
    if(privateMode&&c!='h'&&c!='l'&&c!='n')return;
    switch(c){
      case 'A':move(clip(y-a,rmin,rmax),x);break;
      case 'B':case 'e':move(clip(y+a,rmin,rmax),x);break;
      case 'C':case 'a':move(y,x+a);break;
      case 'D':move(y,x-a);break;
      case 'E':move(clip(y+a,rmin,rmax),0);break;
      case 'F':move(clip(y-a,rmin,rmax),0);break;
      case 'G':case '`':move(y,a-1);break;
      case 'I':tabMove(a);break;
      case 'Z':tabMove(a,true);break;
      case 'g':if(params[0]==0)tabs[x]=false;else if(params[0]==3)memset(tabs,0,sizeof tabs);break;
      case 'd':move(clip(a-1+rmin,rmin,rmax),x);break;
      case 'H':case 'f':move(clip(a-1+rmin,rmin,rmax),p(1)-1);break;
      case 'J':
        if(params[0]==0)erase(pos,COLS*sshTermRows);else if(params[0]==1)erase(0,pos+1);else if(params[0]==2||params[0]==3)erase(0,COLS*sshTermRows);pending=false;break;
      case 'K':if(params[0]==0)erase(pos,(y+1)*COLS);else if(params[0]==1)erase(y*COLS,pos+1);else if(params[0]==2)erase(y*COLS,(y+1)*COLS);pending=false;break;
      case 'm':sgr();break;
      case 'b':if(lastPrinted){int count=clip(a,1,COLS*sshTermRows);while(count--)put(lastPrinted);}break;
      case '@':memmove(q+x+n,q+x,(COLS-x-n)*sizeof(*q));erase(pos,pos+n);mark(y);pending=false;break;
      case 'P':memmove(q+x,q+x+n,(COLS-x-n)*sizeof(*q));erase((y+1)*COLS-n,(y+1)*COLS);mark(y);pending=false;break;
      case 'X':erase(pos,pos+n);pending=false;break;
      case 'L':if(y>=top&&y<=bottom)scroll(y,bottom,-a);pending=false;break;
      case 'M':if(y>=top&&y<=bottom)scroll(y,bottom,a);pending=false;break;
      case 'S':scroll(top,bottom,a);break;
      case 'T':scroll(top,bottom,-a);break;
      case 'r':{int t=clip(a-1,0,sshTermRows-1),b=clip(p(1,sshTermRows)-1,0,sshTermRows-1);if(t<b){top=t;bottom=b;move(origin?top:0,0);}break;}
      case 's':save();break;
      case 'u':restore();break;
      case 'h':case 'l':{
        bool on=c=='h';
        for(int i=0;i<np;i++){
          int m=params[i];
          if(privateMode){
            if(m==1)appCursor=on;
            else if(m==6){origin=on;move(on?top:0,0);}
            else if(m==7){wrap=on;pending=false;}
            else if(m==25){cursorVisible=on;mark(y);}
            else if(m==47||m==1047||m==1049)alternate(on,m==1049);
            else if(m==1048){if(on)save();else restore();}
          }else if(m==4)insert=on;else if(m==20)newline=on;
        }break;
      }
      case 'n':
        if(a==5&&!privateMode)reply("\033[0n");
        else if(a==6){char b[24];snprintf(b,sizeof b,privateMode?"\033[?%d;%dR":"\033[%d;%dR",y-(origin?top:0)+1,x+1);reply(b);}
        break;
      case 't':
        if(a==18){char b[24];snprintf(b,sizeof b,"\033[8;%d;%dt",sshTermRows,COLS);reply(b);}
        break;
      case 'c':if(params[0]==0)reply("\033[?1;0c");break;
    }
  }
  void feed(uint8_t c){
    // CAN/SUB cancel incomplete control strings, too. A new ESC sequence
    // other than ST abandons an interrupted OSC/DCS rather than swallowing
    // a subsequent application panel restore indefinitely.
    if(c==0x18||c==0x1a){state=GROUND;utfLeft=0;return;}
    if(state==STR_ESC){if(c=='\\'){state=GROUND;return;}state=ESC;}
    if(state==OSC||state==STR){if(c==0x1b){state=STR_ESC;}else if(c==7&&state==OSC)state=GROUND;return;}
    if(c==0x1b){utfLeft=0;state=ESC;return;}
    if(c<32){
      utfLeft=0;
      switch(c){
        case 7:if(cfgAlarm==0)startChime();break;
        case 8:move(y,x-1);break;
        case 9:tabMove(1);break;
        case 10:case 11:case 12:if(newline)x=0;index();break;
        case 13:move(y,0);break;
        case 14:shift=true;break;
        case 15:shift=false;break;
      }return;
    }
    if(c==127)return;
    if(state==ESC){
      state=GROUND;
      switch(c){
        case '[':state=CSI;np=1;params[0]=0;privateMode=skip=false;colonParams=0;csiPrefix=csiIntermediate=0;break;
        case ']':state=OSC;break;
        case 'P':case '^':case '_':state=STR;break;
        case '(':case ')':charBank=(c==')');state=CHARSET;break;
        case '#':state=HASH;break;
        case '7':save();break;case '8':restore();break;
        case 'D':index();break;case 'M':index(true);break;
        case 'H':tabs[x]=true;break;
        case 'E':x=0;index();break;
        case 'c':reset();break;
        case 'Z':reply("\033[?1;0c");break;
      }return;
    }
    if(state==CHARSET){gfx[charBank]=(c=='0');state=GROUND;return;}
    if(state==HASH){state=GROUND;return;}
    if(state==CSI){
      if(c>='0'&&c<='9'){if(!skip&&!csiIntermediate)params[np-1]=clip(params[np-1]*10+c-'0',0,9999);else skip=true;}
      else if(c==';'||c==':'){
        if(np<16&&!csiIntermediate){if(c==':')colonParams|=uint16_t(1U<<np);params[np++]=0;}
        else skip=true;
      }else if((c=='?'||c=='>')&&np==1&&!params[0]&&!csiPrefix&&!csiIntermediate){csiPrefix=c;privateMode=c=='?';}
      else if(c>=0x20&&c<=0x2f&&!csiIntermediate)csiIntermediate=c;
      else if(c>=0x40&&c<=0x7e){if(!skip&&(!colonParams||c=='m'))csi(c);state=GROUND;}
      else skip=true;
      return;
    }
    if(utfLeft){
      if((c&0xc0)==0x80){
        utf=(utf<<6)|(c&63);
        if(--utfLeft==0){uint8_t v='?';if(utf==0x2502||utf==0x2503)v='|';else if(utf==0x2500||utf==0x2501)v='-';else if(utf>=0x2500&&utf<=0x257f)v='+';else if(utf>=0x2580&&utf<=0x259f)v=(utf==0x2591?'.':utf==0x2592?':':'#');put(v);}return;
      }
      utfLeft=0;put('?');
    }
    if(c<128)put(c);
    else if(c>=0xc2&&c<=0xdf){utf=c&31;utfLeft=1;}
    else if(c>=0xe0&&c<=0xef){utf=c&15;utfLeft=2;}
    else if(c>=0xf0&&c<=0xf4){utf=c&7;utfLeft=3;}
    else put('?');
  }
  uint16_t visual(int r,int c,bool cursor){
    uint16_t v=screen()[r*COLS+c];
    bool rev=bool(v&0x8000)^(cursor&&cursorVisible&&r==y&&c==x);
    if(rev){unsigned f=(v>>8)&7,b=(v>>11)&7;if(f==b&&cursor&&cursorVisible&&r==y&&c==x)f=(b==7?0:7);v=(v&0x40ff)|(b<<8)|(f<<11);}
    return v&0x7fff;
  }
  void visualRow(int r,bool cursor,uint16_t* row){
    memcpy(row,screen()+r*COLS,COLS*sizeof(*row));
    const int cursorColumn=(cursor&&cursorVisible&&r==y)?x:-1;
    // Toggle the visible cursor once, rather than checking for it on
    // every character. Ordinary cells already have the final bit layout.
    if(cursorColumn>=0)row[cursorColumn]^=0x8000U;
    for(int c=0;c<COLS;c++){
      const uint16_t v=row[c];
      if(!(v&0x8000U))continue;
      unsigned f=(v>>8)&7,b=(v>>11)&7;
      if(f==b&&c==cursorColumn)f=(b==7?0:7);
      row[c]=(v&0x40ff)|(b<<8)|(f<<11);
    }
  }
};
// Main owns slot allocation and the online/stopping flags. The worker owns
// its libssh handles, communicates with the UI via atomic state publication,
// and never reads or modifies sshUi. A DONE publication is the final access.
enum { SSH_SLOT_QUEUED, SSH_SLOT_ONLINE, SSH_SLOT_DONE };
enum { SSH_PHASE_QUEUED, SSH_PHASE_ALLOC, SSH_PHASE_CONNECT, SSH_PHASE_KEX, SSH_PHASE_KEY,
       SSH_PHASE_AUTH, SSH_PHASE_CHANNEL, SSH_PHASE_PTY, SSH_PHASE_SHELL,
       SSH_PHASE_MONITOR, SSH_PHASE_ONLINE };
static const char* sshPhaseName(int phase){
  switch(phase){
    case SSH_PHASE_ALLOC:return "Allocating SSH session";
    case SSH_PHASE_CONNECT:return "Connecting TCP socket";
    case SSH_PHASE_KEX:return "TCP connected; SSH key exchange";
    case SSH_PHASE_KEY:return "Verifying server host key";
    case SSH_PHASE_AUTH:return "Password authentication";
    case SSH_PHASE_CHANNEL:return "Opening SSH channel";
    case SSH_PHASE_PTY:return "Requesting terminal (PTY)";
    case SSH_PHASE_SHELL:return "Starting login shell";
    case SSH_PHASE_MONITOR:return "Starting session monitor";
    case SSH_PHASE_ONLINE:return "Shell online";
    default:return "Waiting for SSH worker";
  }
}
struct SshSlotContext {
  SshTerminalContext terminal;
  SshVt parser;
  SshSessionResult result;
  int slot=-1;
  uint8_t job=SSH_JOB_TRUST;
  bool online=false,stopping=false,dual=false,inheritedTls=false,secondSsh=false;
  int state=SSH_SLOT_QUEUED;
  int phase=SSH_PHASE_QUEUED; // worker publishes; menu reads atomically
  uint32_t queuedAt=0,phaseAt=0; // queuedAt immutable, phaseAt worker only
  bool cancelled=false; // main-only; never auto-display a cancelled job
  bool stop=false;
  char password[65]={},expected[80]={};
#if ESP3270_ENABLE_SSH
  ssh_session session=nullptr;
  ssh_channel channel=nullptr;
  ssh_event event=nullptr;
#if ESP3270_SSH_EVENT_RX
  // libssh retains the callback pointer, so keep it in the slot until
  // ssh_channel_free. The crypto worker alone reads/writes these fields.
  struct ssh_channel_callbacks_struct rxCallbacks{};
  bool callbackTried=false,callbackInstalled=false,eventMode=false,eventCopy=false;
  uint8_t eventPending=0,eventNextStream=0;
  uint32_t eventFallbackAt[2]={},eventTotal=0,eventBudget=0;
#endif
  bool rxPaused=false,escapeQuiet=false;
  uint8_t rxPhase=0; // worker-owned next receive class (stdout, stderr, event)
  bool rxStreaming=false; // most recent stdout service produced data
  bool rxDrainPending=true; // worker-only hint: another libssh operation may have buffered stdout
  uint32_t lastStdoutAt=0;
  uint32_t lastExt=0,lastIdle=0,opened=0,lastTxAt=0; // worker-owned
#endif
};
static SshSlotContext* sshSlots[SESSION_SLOTS]={}; // main only
static SshSlotContext* sshLaunchRequest=nullptr; // protected by sshLaunchReady and single outstanding request
static bool sshSlotReserved(int slot){
  return slot>=0&&slot<SESSION_SLOTS&&sshSlots[slot]!=nullptr;
}
static bool sshSlotUsable(int slot){
  return sshSlotReserved(slot)&&sshSlots[slot]->online&&!sshSlots[slot]->stopping;
}
static int sshOnlineCount(){
  int n=0;for(int i=0;i<SESSION_SLOTS;i++)if(sshSlotUsable(i))n++;return n;
}
static bool sshSessionUsable(){return sshOnlineCount()!=0;}
static bool anySshClosing(){
  for(int i=0;i<SESSION_SLOTS;i++)if(sshSlotReserved(i)&&sshSlots[i]->stopping)return true;
  return false;
}
static bool sshEntryHeadroom(){
  return heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)>=SSH_SECOND_ENTRY_FREE&&
    heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)>=SSH_SECOND_ENTRY_BLOCK;
}
static bool allocateSshSlotContext(int slot,uint8_t job){
  if(slot<0||slot>=SESSION_SLOTS||sshSlots[slot]||!havePsram)return false;
  void* p=heap_caps_malloc(sizeof(SshSlotContext),MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
  if(!p)return false;
  SshSlotContext* q=new(p) SshSlotContext();
  q->slot=slot;q->job=job;q->terminal.rows=cfgRows;q->queuedAt=millis();
  q->terminal.parser=&q->parser;q->terminal.profile=sshAuthProfile;
  strlcpy(q->result.host,sshAuthProfile.host,sizeof q->result.host);q->result.port=sshAuthProfile.port;
  if(job==SSH_JOB_AUTH){
    q->terminal.memory=(SshTermMemory*)heap_caps_calloc(1,sizeof(SshTermMemory),MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
    if(!q->terminal.memory){q->~SshSlotContext();heap_caps_free(q);return false;}
    q->terminal.rx.init(q->terminal.memory->rx,sizeof q->terminal.memory->rx);
    q->terminal.tx.init(q->terminal.memory->tx,sizeof q->terminal.memory->tx,q->terminal.memory->txEscape);
    strlcpy(q->password,sshAuthPassword,sizeof q->password);
    strlcpy(q->expected,sshAuthExpected,sizeof q->expected);
  }
  sshSlots[slot]=q;
  return true;
}
static void releaseSshSlotContext(int slot){
  if(!sshSlotReserved(slot))return;
  SshSlotContext* q=sshSlots[slot];
  if(sshUi==&q->terminal)sshUi=nullptr;
  wipeSecret(q->password,sizeof q->password);
  heap_caps_free(q->terminal.memory);q->~SshSlotContext();heap_caps_free(q);sshSlots[slot]=nullptr;
}
static bool sshStatusDirty=true,sshImmediateDrawing=false;

// Internet time uses the SDK/lwIP SNTP service; it does not wait for DNS or
// an NTP reply in the main loop. No additional worker task or receive ring.
// Restart synchronization once when WiFi comes back, not on each UI frame.
static void clockService(){
  const uint32_t ms=millis();
  if(clockSampleAt&&(uint32_t)(ms-clockSampleAt)<500U)return;
  clockSampleAt=ms?ms:1;
  const bool online=WiFi.status()==WL_CONNECTED;
  if(online&&!clockNetworkOnline){
    configTzTime(clockZones[cfgClockZone].rule,"pool.ntp.org","time.nist.gov");
    ESP3270_LOGF("Clock: SNTP requested (%s)\n",clockZones[cfgClockZone].label);
  }
  clockNetworkOnline=online;
  time_t seconds=time(nullptr);
  struct tm local={};
  char nextHms[sizeof clockTimeHms];
  strcpy(nextHms,cfgClock12Hour?"--:--:-- --":"--:--:--");
  // A cold boot has no valid wall time. Never display Jan 1970 as real time.
  if(seconds>=time_t(1577836800)&&localtime_r(&seconds,&local)){
    const int hour=cfgClock12Hour?(local.tm_hour%12?local.tm_hour%12:12):local.tm_hour;
    const char* suffix=cfgClock12Hour?(local.tm_hour<12?" AM":" PM"):"";
    snprintf(nextHms,sizeof nextHms,"%02d:%02d:%02d%s",hour,local.tm_min,local.tm_sec,suffix);
  }
  if(strcmp(clockTimeHms,nextHms)!=0){
    strcpy(clockTimeHms,nextHms);
    // Only the status row is dirtied, and only when the displayed time changes.
    markAllSlotOia();sshStatusDirty=true;
  }
}
static bool pendingSecondSsh(){
  return sshJobPending&&sshSlotReserved(sshRequestedSlot)&&sshSlots[sshRequestedSlot]->secondSsh;
}
static void cancelSecondSsh(const char* reason){
  if(!pendingSecondSsh())return;
  SshSlotContext* q=sshSlots[sshRequestedSlot];
  if(q->cancelled)return;
  q->cancelled=true;q->stopping=true;
  __atomic_store_n(&q->stop,true,__ATOMIC_RELEASE);
  // Keep reservation until the worker confirms cleanup, never free a live job.
  if(menuMode&&mstate==M_SSH_AUTH_WAIT){mstate=M_CONN;menuDirty=true;}
  snprintf(mmsg,sizeof mmsg,"SSH #%d: %.56s",sshRequestedSlot+1,reason);
  ESP3270_LOGF("SSH #%d: %s\n",sshRequestedSlot+1,reason);
}
// Avoid repeatedly switching the FabGL retrace execution engine on every
// SSH update. All canvas operations are still on the main/display task.
static void setSshImmediateDrawing(bool enable){
  if(sshImmediateDrawing==enable)return;
  display.enableBackgroundPrimitiveExecution(!enable);
  sshImmediateDrawing=enable;
}
static fabgl::FontInfo sshDisplayFont; // independent of the 3270 terminal layout
static const fabgl::FontInfo* sshActiveFont=nullptr;
static bool sshFastRows=false,sshBlankSpace=false;
static const Color sshColors[]={Color::Black,Color::BrightRed,Color::BrightGreen,Color::BrightYellow,
  Color::BrightBlue,Color::BrightMagenta,Color::BrightCyan,Color::BrightWhite};
// ANSI order to the BGR index order assigned in setup(). A VGA8 cell
// contains eight consecutive packed 3-bit pixels, exactly three bytes.
static unsigned sshPaletteIndex(unsigned ansi){
  return ((ansi&1U)<<2)|(ansi&2U)|((ansi&4U)>>2);
}
// Expand the complete 8-bit glyph row with a single read-only lookup.
// This is the same mask as the earlier pair of nibble lookups.
static uint32_t sshPackedMask(uint8_t bits){
  static const uint32_t mask[256]={
    0x000000U,0x000007U,0x000038U,0x00003fU,0x0001c0U,0x0001c7U,0x0001f8U,0x0001ffU,
    0x000e00U,0x000e07U,0x000e38U,0x000e3fU,0x000fc0U,0x000fc7U,0x000ff8U,0x000fffU,
    0x007000U,0x007007U,0x007038U,0x00703fU,0x0071c0U,0x0071c7U,0x0071f8U,0x0071ffU,
    0x007e00U,0x007e07U,0x007e38U,0x007e3fU,0x007fc0U,0x007fc7U,0x007ff8U,0x007fffU,
    0x038000U,0x038007U,0x038038U,0x03803fU,0x0381c0U,0x0381c7U,0x0381f8U,0x0381ffU,
    0x038e00U,0x038e07U,0x038e38U,0x038e3fU,0x038fc0U,0x038fc7U,0x038ff8U,0x038fffU,
    0x03f000U,0x03f007U,0x03f038U,0x03f03fU,0x03f1c0U,0x03f1c7U,0x03f1f8U,0x03f1ffU,
    0x03fe00U,0x03fe07U,0x03fe38U,0x03fe3fU,0x03ffc0U,0x03ffc7U,0x03fff8U,0x03ffffU,
    0x1c0000U,0x1c0007U,0x1c0038U,0x1c003fU,0x1c01c0U,0x1c01c7U,0x1c01f8U,0x1c01ffU,
    0x1c0e00U,0x1c0e07U,0x1c0e38U,0x1c0e3fU,0x1c0fc0U,0x1c0fc7U,0x1c0ff8U,0x1c0fffU,
    0x1c7000U,0x1c7007U,0x1c7038U,0x1c703fU,0x1c71c0U,0x1c71c7U,0x1c71f8U,0x1c71ffU,
    0x1c7e00U,0x1c7e07U,0x1c7e38U,0x1c7e3fU,0x1c7fc0U,0x1c7fc7U,0x1c7ff8U,0x1c7fffU,
    0x1f8000U,0x1f8007U,0x1f8038U,0x1f803fU,0x1f81c0U,0x1f81c7U,0x1f81f8U,0x1f81ffU,
    0x1f8e00U,0x1f8e07U,0x1f8e38U,0x1f8e3fU,0x1f8fc0U,0x1f8fc7U,0x1f8ff8U,0x1f8fffU,
    0x1ff000U,0x1ff007U,0x1ff038U,0x1ff03fU,0x1ff1c0U,0x1ff1c7U,0x1ff1f8U,0x1ff1ffU,
    0x1ffe00U,0x1ffe07U,0x1ffe38U,0x1ffe3fU,0x1fffc0U,0x1fffc7U,0x1ffff8U,0x1fffffU,
    0xe00000U,0xe00007U,0xe00038U,0xe0003fU,0xe001c0U,0xe001c7U,0xe001f8U,0xe001ffU,
    0xe00e00U,0xe00e07U,0xe00e38U,0xe00e3fU,0xe00fc0U,0xe00fc7U,0xe00ff8U,0xe00fffU,
    0xe07000U,0xe07007U,0xe07038U,0xe0703fU,0xe071c0U,0xe071c7U,0xe071f8U,0xe071ffU,
    0xe07e00U,0xe07e07U,0xe07e38U,0xe07e3fU,0xe07fc0U,0xe07fc7U,0xe07ff8U,0xe07fffU,
    0xe38000U,0xe38007U,0xe38038U,0xe3803fU,0xe381c0U,0xe381c7U,0xe381f8U,0xe381ffU,
    0xe38e00U,0xe38e07U,0xe38e38U,0xe38e3fU,0xe38fc0U,0xe38fc7U,0xe38ff8U,0xe38fffU,
    0xe3f000U,0xe3f007U,0xe3f038U,0xe3f03fU,0xe3f1c0U,0xe3f1c7U,0xe3f1f8U,0xe3f1ffU,
    0xe3fe00U,0xe3fe07U,0xe3fe38U,0xe3fe3fU,0xe3ffc0U,0xe3ffc7U,0xe3fff8U,0xe3ffffU,
    0xfc0000U,0xfc0007U,0xfc0038U,0xfc003fU,0xfc01c0U,0xfc01c7U,0xfc01f8U,0xfc01ffU,
    0xfc0e00U,0xfc0e07U,0xfc0e38U,0xfc0e3fU,0xfc0fc0U,0xfc0fc7U,0xfc0ff8U,0xfc0fffU,
    0xfc7000U,0xfc7007U,0xfc7038U,0xfc703fU,0xfc71c0U,0xfc71c7U,0xfc71f8U,0xfc71ffU,
    0xfc7e00U,0xfc7e07U,0xfc7e38U,0xfc7e3fU,0xfc7fc0U,0xfc7fc7U,0xfc7ff8U,0xfc7fffU,
    0xff8000U,0xff8007U,0xff8038U,0xff803fU,0xff81c0U,0xff81c7U,0xff81f8U,0xff81ffU,
    0xff8e00U,0xff8e07U,0xff8e38U,0xff8e3fU,0xff8fc0U,0xff8fc7U,0xff8ff8U,0xff8fffU,
    0xfff000U,0xfff007U,0xfff038U,0xfff03fU,0xfff1c0U,0xfff1c7U,0xfff1f8U,0xfff1ffU,
    0xfffe00U,0xfffe07U,0xfffe38U,0xfffe3fU,0xffffc0U,0xffffc7U,0xfffff8U,0xffffffU
  };
  return mask[bits];
}
static uint32_t sshPackedColors(uint8_t bits,uint32_t fg,uint32_t bg){
  return bg^((fg^bg)&sshPackedMask(bits));
}
static uint8_t sshGlyphBits(const fabgl::FontInfo* font,uint16_t cell,int line){
  const int gy=line-glyphOff;
  if(gy<0||gy>=curFontH)return 0;
  if((cell&0x4000)&&gy==curFontH-1)return 255;
  return font->data[(cell&255U)*curFontH+gy];
}
static uint32_t sshCellPixels(const fabgl::FontInfo* font,uint16_t cell,int line){
  const uint32_t fg=sshPaletteIndex((cell>>8)&7)*0x249249U;
  const uint32_t bg=sshPaletteIndex((cell>>11)&7)*0x249249U;
  return sshPackedColors(sshGlyphBits(font,cell,line),fg,bg);
}
// Before direct writes, compare the exact bytes of normal Canvas glyphs
// in all eight colors including background, spacing and underline. If the
// library's layout or font differs, never enable the packed painter.
static bool verifySshPackedRows(){
  if(!sshImmediateDrawing||!sshActiveFont||!sshActiveFont->data||
     sshActiveFont->chptr||sshActiveFont->width!=8||sshActiveFont->height!=curFontH||
     CELL_H<curFontH||CELL_H>20||glyphOff<0||
     display.getViewPortWidth()!=COLS*CELL_W||VGA_Y0<0||
     VGA_Y0+CELL_H>display.getViewPortHeight())return false;
  for(int i=0;i<CELL_H;i++)if(!display.sshScanline(VGA_Y0+i))return false;
  bool match=true;
  renderPen=renderBrush=-1;
  for(int c=0;c<8;c++){
    char glyph[2]={'A',0};
    const bool ul=(c&1)!=0;
    const int bg=7-c;
    flushRun(c*CELL_W,VGA_Y0,glyph,1,sshColors[c],sshColors[bg],ul);
    const uint16_t v='A'|(c<<8)|(bg<<11)|(ul?0x4000:0);
    for(int i=0;i<CELL_H;i++){
      const uint32_t expect=sshCellPixels(sshActiveFont,v,i);
      const uint8_t* p=display.sshScanline(VGA_Y0+i)+c*3;
      if(p[0]!=uint8_t(expect)||p[1]!=uint8_t(expect>>8)||p[2]!=uint8_t(expect>>16))match=false;
    }
  }
  // The verification strip is transient and must not appear on the terminal.
  canvas.setBrushColor(Color::Black);
  canvas.fillRectangle(0,VGA_Y0,8*CELL_W-1,VGA_Y0+CELL_H-1);
  renderPen=renderBrush=-1;
  return match;
}
// Write only changed cells in the existing framebuffer, with the same
// foreground/background, glyph, spacing, underline and inverse cursor as
// the original Canvas route. Main/display task only; no extra heap.
static bool paintSshPackedRow(int r,const uint16_t* target,uint16_t* prev,bool valid){
  if(!sshFastRows||!sshImmediateDrawing||!sshActiveFont||CELL_H<1||CELL_H>20||
     curFontH<1||glyphOff<0||glyphOff+curFontH>CELL_H)return false;
  const int y=VGA_Y0+r*CELL_H;
  if(y<0||y+CELL_H>display.getViewPortHeight())return false;
  uint8_t* lines[20];
  for(int i=0;i<CELL_H;i++){
    lines[i]=display.sshScanline(y+i);
    if(!lines[i])return false;
  }
  for(int c=0;c<COLS;c++){
    const uint16_t v=target[c];
    if(valid&&v==prev[c])continue;
    const uint32_t fg=sshPaletteIndex((v>>8)&7)*0x249249U;
    const uint32_t bg=sshPaletteIndex((v>>11)&7)*0x249249U;
    const uint32_t diffBits=fg^bg;
    const int offset=c*3;
    const uint8_t fill0=uint8_t(bg),fill1=uint8_t(bg>>8),fill2=uint8_t(bg>>16);
    // Common terminal blank cells or matching colors need no glyph lookup.
    if(!diffBits||(sshBlankSpace&&(v&255U)==' '&&!(v&0x4000))){
      // Clear/cmatrix updates often contain long runs of blank cells.
      // Combine consecutive changed solid cells with this background.
      int runEnd=c+1;
      if(fill0==fill1&&fill1==fill2){
        // Black/white backgrounds have a single repeated framebuffer byte.
        // This covers the usual black ANSI background without any new RAM.
        const unsigned back=(v>>11)&7U;
        while(runEnd<COLS){
          const uint16_t w=target[runEnd];
          if(valid&&w==prev[runEnd])break;
          if(((w>>11)&7U)!=back)break;
          if(((w>>8)&7U)!=back&&!(sshBlankSpace&&(w&255U)==' '&&!(w&0x4000)))break;
          ++runEnd;
        }
      }
      if(runEnd-c>=3){
        const int bytes=(runEnd-c)*3;
        for(int i=0;i<CELL_H;i++)memset(lines[i]+offset,fill0,bytes);
        memcpy(prev+c,target+c,(runEnd-c)*sizeof(*prev));
        c=runEnd-1;continue;
      }
      for(int i=0;i<CELL_H;i++){
        uint8_t* p=lines[i]+offset;p[0]=fill0;p[1]=fill1;p[2]=fill2;
      }
    }else{
      const uint8_t* glyph=sshActiveFont->data+(v&255U)*curFontH;
      int i=0;
      for(;i<glyphOff;i++){
        uint8_t* p=lines[i]+offset;p[0]=fill0;p[1]=fill1;p[2]=fill2;
      }
      const int glyphLines=curFontH-((v&0x4000)?1:0);
      for(int gy=0;gy<glyphLines;gy++,i++){
        const uint32_t pixels=bg^(diffBits&sshPackedMask(glyph[gy]));
        uint8_t* p=lines[i]+offset;
        p[0]=uint8_t(pixels);p[1]=uint8_t(pixels>>8);p[2]=uint8_t(pixels>>16);
      }
      if(v&0x4000){
        uint8_t* p=lines[i++]+offset;p[0]=uint8_t(fg);p[1]=uint8_t(fg>>8);p[2]=uint8_t(fg>>16);
      }
      for(;i<CELL_H;i++){
        uint8_t* p=lines[i]+offset;p[0]=fill0;p[1]=fill1;p[2]=fill2;
      }
    }
    prev[c]=v;
  }
  return true;
}
static void showSshSession(){
  if(!sshSlotUsable(sshSlot))return;
  SshTerminalContext* previous=(!ESP3270_SSH_SAFE_RENDERER&&!menuMode&&foregroundSsh&&sshImmediateDrawing&&sshFastRows)?sshUi:nullptr;
  const int oldPitch=CELL_H,oldHeight=curFontH,oldTop=VGA_Y0,oldOffset=glyphOff;
  const uint8_t* oldFont=sshActiveFont?sshActiveFont->data:nullptr;
  sshUi=&sshSlots[sshSlot]->terminal;
  if(!sshTermMem)return;
  flushSettings();
  foregroundSsh=true;lastForegroundSsh=true;menuMode=false;menuDirty=false;
  if(saverActive)return; // restore selected logical screen only after password/wake
  setSshImmediateDrawing(true);
  const fabgl::FontInfo* f=nullptr;int h=0,pitch=0;
  pickFont(sshTermRows+1,&f,&h,&pitch);
  if(cfgFont){sshDisplayFont=*f;sshDisplayFont.data=ibmFontData(h);sshDisplayFont.chptr=nullptr;f=&sshDisplayFont;}
  CELL_H=pitch;curFontH=h;glyphOff=(pitch-h)/2;
  vgaY0=(usableH-(sshTermRows+1)*pitch)/2;if(vgaY0<0)vgaY0=0;
  canvas.selectFont(f);sshActiveFont=f;
  // Do not assume every custom font has an empty space glyph.
  sshBlankSpace=f&&f->data&&!f->chptr&&f->width==8&&f->height==curFontH;
  if(sshBlankSpace)for(int i=0;i<curFontH;i++)if(f->data[32*curFontH+i]){sshBlankSpace=false;break;}
  const bool reuse=previous&&previous!=sshUi&&previous->memory&&previous->parser&&
    previous->rows==sshTermRows&&oldFont==f->data&&oldPitch==CELL_H&&oldHeight==curFontH&&oldTop==VGA_Y0&&oldOffset==glyphOff;
  if(reuse){
    // The preceding screen is still physically present. Its cache and
    // valid flags describe those pixels, even if its parser has newer data.
    // Transfer only the physical cache, never either session's VT state.
    memcpy(sshTermMem->painted,previous->memory->painted,sizeof sshTermMem->painted);
    memcpy(sshVt.valid,previous->parser->valid,sizeof sshVt.valid);
  }else{
    canvas.setBrushColor(Color::Black);canvas.clear();
    sshFastRows=!ESP3270_SSH_SAFE_RENDERER&&verifySshPackedRows();
    ESP3270_LOGF("SSH renderer: %s\n",ESP3270_SSH_SAFE_RENDERER?"safe Canvas (no raw VGA/scroll)":sshFastRows?"fast packed VGA8":"Canvas fallback");
    memset(sshVt.valid,0,sizeof sshVt.valid);
  }
  sshVt.clearScroll();sshVt.all();
  sshUi->lastAuditAt=millis();
  sshCursor=true;sshLastBlink=millis();sshStatusDirty=true;sshPaintRow=0;sshLastPaint=0;sshFramePending=true;sshKeyPaint=false;
}
static void beginSshTerminal(){
  // Each SSH terminal has its own cursor, colors, parser and alternate screen.
  sshUi=&sshSlots[sshSlot]->terminal;sshVt.reset();showSshSession();
}
// Cache each row's visual cells once. Only repaint actual differences;
// FabGL drawText still submits one primitive per glyph, even within a run.
static void paintSshRow(int r){
  uint16_t* prev=sshTermMem->painted+r*COLS;
  const bool valid=sshVt.valid[r];
  // A painted cache never contains the raw inverse bit. Raw equality
  // is therefore sufficient on a non-cursor row, especially after scroll.
  if(!ESP3270_SSH_SAFE_RENDERER&&valid&&!(sshCursor&&sshVt.cursorVisible&&r==sshVt.y)&&
     !memcmp(sshVt.screen()+r*COLS,prev,COLS*sizeof(*prev))){
    sshVt.vtDirty[r]=false;return;
  }
  uint16_t target[COLS];
  sshVt.visualRow(r,sshCursor,target);
  if(valid&&!memcmp(target,prev,sizeof target)){
    sshVt.vtDirty[r]=false;return;
  }
  if(!ESP3270_SSH_SAFE_RENDERER&&paintSshPackedRow(r,target,prev,valid)){
    sshVt.valid[r]=true;sshVt.vtDirty[r]=false;return;
  }
  // The equality check above handles unchanged/audited rows without
  // copying. On changed rows, read the prior cache once into the stack
  // rather than repeatedly indexing it in PSRAM throughout each run.
  uint16_t priorRow[COLS];
  if(valid)memcpy(priorRow,prev,sizeof priorRow);
  for(int c=0;c<COLS;){
    if(valid&&priorRow[c]==target[c]){c++;continue;}
    const int first=c;int last=c;
    const uint16_t style=target[c]&0x7f00;
    for(int j=c+1;j<COLS&&(target[j]&0x7f00)==style;j++){
      if(!valid||priorRow[j]!=target[j])last=j;
      else break;
    }
    c=last+1;
    char run[COLS+1];bool blank=true;
    for(int j=first;j<c;j++){run[j-first]=target[j]&255;if(run[j-first]!=' ')blank=false;}
    Color fg=sshColors[(style>>8)&7],bg=sshColors[(style>>11)&7];
    const int x=first*CELL_W,y=VGA_Y0+r*CELL_H,n=c-first;
    if(blank&&!(style&0x4000)){
      renderColors(fg,bg);canvas.fillRectangle(x,y,x+n*CELL_W-1,y+CELL_H-1);
    }else{
      // Identical run boundaries and glyph draws to v4.2.9.
      // A valid cache with equal backgrounds already has the correct
      // pixels above/below the glyph; do not submit redundant fills.
      bool repaintSpacing=!valid;
      if(valid&&CELL_H>curFontH){
        for(int j=first;j<c;j++)if((priorRow[j]^target[j])&0x3800U){repaintSpacing=true;break;}
      }
      if(repaintSpacing||CELL_H<=curFontH){
        flushRun(x,y,run,n,fg,bg,style&0x4000);
      }else{
        run[n]=0;renderColors(fg,bg);
        canvas.drawText(x,y+glyphOff,run);
        if(style&0x4000)canvas.drawLine(x,y+glyphOff+curFontH-1,x+n*CELL_W-1,y+glyphOff+curFontH-1);
      }
    }
    memcpy(prev+first,target+first,n*sizeof(*prev));
  }
  sshVt.valid[r]=true;sshVt.vtDirty[r]=false;
}
// FabGL can scroll a full-width region by moving VGA line pointers instead
// of repainting glyphs. Move the visual cache the same way, and let the
// normal dirty-cell renderer correct edits, the cursor, and exposed rows.
// Never move menu/status pixels. Invalid source rows remain invalid after
// the move, so they are fully redrawn. Skip if too little cache is valid.
static void applySshScroll(){
  const int delta=sshVt.pendingScroll,first=sshVt.scrollFirst,last=sshVt.scrollLast;
  sshVt.clearScroll();
  // The VT parser already dirties every scrolled row. In safe mode let
  // Canvas redraw those cells normally, without moving VGA scanline pointers.
  if(ESP3270_SSH_SAFE_RENDERER)return;
  if(!delta||first<0||last>=sshTermRows||first>last)return;
  const int count=delta>0?delta:-delta,remain=last-first+1-count;
  const int width=COLS*CELL_W,top=VGA_Y0+first*CELL_H,bottom=VGA_Y0+(last+1)*CELL_H-1;
  if(remain<=0||width!=canvas.getWidth()||top<0||bottom>=canvas.getHeight())return;
  const int source=first+(delta>0?count:0),dest=first+(delta>0?0:count);
  int cachedRows=0;
  for(int i=0;i<remain;i++)if(sshVt.valid[source+i])cachedRows++;
  if(cachedRows*2<remain)return;
  canvas.setBrushColor(Color::Black);
  canvas.setScrollingRegion(0,top,width-1,bottom);
  canvas.scroll(0,-delta*CELL_H);
  canvas.setScrollingRegion(0,0,canvas.getWidth()-1,canvas.getHeight()-1);
  renderPen=renderBrush=-1;
  uint16_t* p=sshTermMem->painted;
  memmove(p+dest*COLS,p+source*COLS,remain*COLS*sizeof(*p));
  memmove(sshVt.valid+dest,sshVt.valid+source,remain*sizeof(sshVt.valid[0]));
  memset(sshVt.valid+(delta>0?first+remain:first),0,count*sizeof(sshVt.valid[0]));
}
// Foreground SSH uses the immediate-draw mode selected by showSshSession.
// Limit each changed-cell slice by elapsed time and row count so the main
// task continues servicing keys and concurrent sessions.
static bool serviceOneSshTerminal(bool paint){
  if(!sshTermMem)return false;
  uint32_t started=micros(),parsed=0;
  const bool background=!paint&&sshOnlineCount()>1;
  const bool solo=paint&&sshOnlineCount()==1&&tnActiveCount()==0&&!sshJobPending;
  const uint32_t serviceAt=millis();
  if(sshUi->escapeRefresh&&(uint32_t)(serviceAt-sshUi->escapeAt)>=750U)sshUi->escapeRefresh=false;
  if(sshUi->lastKeyAt&&(uint32_t)(serviceAt-sshUi->lastKeyAt)>=140U)sshUi->lastKeyAt=0;
  // During typing, service smaller slices so the main loop can check PS/2
  // again even if the host is streaming. Preserve Hercules ESC catch-up.
  const bool interactive=paint&&!sshUi->escapeRefresh&&(sshKeyPaint||sshUi->lastKeyAt);
  const bool soloBacklog=solo&&!interactive&&!sshKeyPaint&&!sshTx.used()&&sshRx.used()>8192U;
  const bool catchup=paint&&sshUi->escapeRefresh&&sshRx.used()>2048U;
  const unsigned parseBudget=background?1500U:interactive?2200U:(catchup||soloBacklog)?6500U:4500U;
  const uint32_t chunk=solo&&!interactive?2048U:1024U;
  const int passes=background?4:interactive?6:(catchup||soloBacklog)?24:16;
  for(int i=0;i<passes;i++){
    uint32_t n=chunk;const uint8_t* b=sshRx.readSpan(n);if(!b||!n)break;
    // The worker cannot overwrite this span until consume publishes rd.
    sshVt.feedBlock(b,n);
    sshRx.consume(n);parsed+=n;
    if((uint32_t)(micros()-started)>=parseBudget)break;
  }
  if(!paint||saverActive)return parsed!=0; // consume host output/replies without touching VGA
  uint32_t now=millis();
  // Re-evaluate every row periodically while a screen is active, even if
  // remote cursor-hiding or a missed dirty flag would otherwise skip it.
  // The normal visual-cell cache prevents unnecessary VGA writes.
  if(ESP3270_SSH_SAFE_RENDERER&&parsed&&(uint32_t)(now-sshUi->lastAuditAt)>=80U){
    sshUi->lastAuditAt=now;sshVt.all();
  }
  if((uint32_t)(now-sshLastBlink)>=530){
    sshLastBlink=now;sshCursor=!sshCursor;
    if(sshVt.cursorVisible)sshVt.mark(sshVt.y);
  }
  bool showFull=sshTxFull&&(uint32_t)(now-sshTxFullAt)<1200;
  static bool wasFull=false;static int wasOther=-1;
  if(!showFull)sshTxFull=false;
  const int otherSlot=1-sshSlot;
  const int other=sshSlotUsable(otherSlot)?1:tnSlots[otherSlot].up?(tnSlots[otherSlot].secure?2:3):
    (tnOccupied(otherSlot)||sshSlotReserved(otherSlot))?4:0;
  int dirtyRows=0;
  for(int r=0;r<sshTermRows;r++)if(sshVt.vtDirty[r])dirtyRows++;
  bool statusChanged=sshStatusDirty||showFull!=wasFull||wasOther!=other;
  // A small echo must not wait behind the bulk screen throttle. A frame
  // already being painted continues promptly, but large fresh updates
  // are coalesced to limit CPU use. Skipped frames do not move the clock.
  if(!dirtyRows&&!statusChanged){sshFramePending=false;sshKeyPaint=false;return parsed!=0;}
  const bool busy=dirtyRows>6||parsed>2048U||sshRx.used()>2048U;
  const bool echo=parsed>0&&parsed<=256U&&dirtyRows<=3;
  uint32_t interval=sshFastRows?(sshFramePending?1U:busy?8U:2U):(sshFramePending?3U:busy?12U:4U);
  // Avoid drawing intermediate frames when a full-screen update is still
  // being parsed. This is limited to solo SSH and never exceeds 10 ms
  // between paint opportunities; keyboard echo/status bypass the throttle.
  if(solo&&sshRx.used()>4096U&&interval<10U)interval=10U;
  if(!sshStatusDirty&&!sshKeyPaint&&!echo&&(uint32_t)(now-sshLastPaint)<interval)return parsed!=0;
  sshLastPaint=now;
  started=micros();renderPen=renderBrush=-1;
  applySshScroll();
  if(statusChanged){
    char line[COLS+1],ep[23],msg[81],otherText[18];
    formatEndpoint(ep,cfgClock12Hour?20:sizeof ep,sshUi->profile.host,sshUi->profile.port);
    static const char* const kinds[]={"","SSH","TLS","TCP","WAIT"};
    if(other>0&&other<4)snprintf(otherText,sizeof otherText,"Alt+Tab:%d %s",otherSlot+1,kinds[other]);
    else snprintf(otherText,sizeof otherText,"Slot %d %s",otherSlot+1,other==4?"pending":"idle");
    snprintf(msg,sizeof msg,"#%d SSH %-7s %s 80x%d | %s | Alt+F12",sshSlot+1,showFull?"TX FULL":"ONLINE",ep,sshTermRows,otherText);
    snprintf(line,sizeof line,cfgClock12Hour?"%-68.68s %-11.11s":"%-71.71s %-8.8s",msg,clockTimeHms);
    flushRun(0,VGA_Y0+sshTermRows*CELL_H,line,COLS,Color::BrightWhite,showFull?Color::Red:Color::Blue,false);
    sshStatusDirty=false;wasFull=showFull;wasOther=other;
  }
  unsigned rowsPainted=0;
  // Prioritize the cursor/echo line after a keystroke, then continue
  // round-robin drawing so an animation cannot starve other rows.
  if((sshKeyPaint||echo)&&sshVt.vtDirty[sshVt.y]){
    paintSshRow(sshVt.y);rowsPainted++;
  }
  sshKeyPaint=false;
  const unsigned paintBudget=interactive?2400U:sshFastRows?5000U:4000U,rowLimit=interactive?12U:sshFastRows?24U:12U;
  for(int i=0;i<sshTermRows&&(!rowsPainted||(uint32_t)(micros()-started)<paintBudget);i++){
    int r=sshPaintRow;sshPaintRow=(sshPaintRow+1)%sshTermRows;
    if(!sshVt.vtDirty[r])continue;
    paintSshRow(r);
    // Keep each slice bounded so keys and the other slot continue to run.
    if(++rowsPainted>=rowLimit||(uint32_t)(micros()-started)>=paintBudget)break;
  }
  sshFramePending=false;
  for(int r=0;r<sshTermRows;r++)if(sshVt.vtDirty[r]){sshFramePending=true;break;}
#if ESP3270_SSH_TRACE && ESP3270_SERIAL_DEBUG
  static uint32_t lastPaintLagLog=0;
  uint32_t elapsed=micros()-started;
  if(elapsed>=20000U&&(uint32_t)(now-lastPaintLagLog)>=2000U){
    lastPaintLagLog=now;
    SSH_TRACEF("SSH pacing: VGA paint %u us dirty=%d RX=%u bytes\n",
      (unsigned)elapsed,dirtyRows,(unsigned)sshRx.used());
  }
#endif
  return parsed!=0||rowsPainted!=0||statusChanged;
}
static bool serviceSshTerminal(bool paint){
  // Always parse the foreground first. Hidden sessions are drained in
  // bounded slices; they never touch VGA and keep their own terminal state.
  bool foregroundWork=false;
  if(paint&&sshSlotUsable(sshSlot)){
    sshUi=&sshSlots[sshSlot]->terminal;
    foregroundWork=serviceOneSshTerminal(true);
  }
  for(int i=0;i<SESSION_SLOTS;i++)if(sshSlotUsable(i)&&!(paint&&i==sshSlot)){
    sshUi=&sshSlots[i]->terminal;serviceOneSshTerminal(false);
  }
  sshUi=sshSlotUsable(sshSlot)?&sshSlots[sshSlot]->terminal:nullptr;
  return foregroundWork;
}
static void sshTerminalKey(const VirtualKeyItem& k){
  if(!sshSlotUsable(sshSlot))return;
  sshUi=&sshSlots[sshSlot]->terminal;
  const char* seq=nullptr;char data[8];size_t n=0;
  switch(k.vk){
    case VK_RETURN:case VK_KP_ENTER:seq="\r";break;
    case VK_BACKSPACE:seq="\177";break;
    case VK_ESCAPE:seq="\033";break;
    case VK_TAB:seq=k.SHIFT?"\033[Z":"\t";break;
    case VK_UP:seq=sshVt.appCursor?"\033OA":"\033[A";break;
    case VK_DOWN:seq=sshVt.appCursor?"\033OB":"\033[B";break;
    case VK_RIGHT:seq=sshVt.appCursor?"\033OC":"\033[C";break;
    case VK_LEFT:seq=sshVt.appCursor?"\033OD":"\033[D";break;
    case VK_HOME:seq=sshVt.appCursor?"\033OH":"\033[H";break;case VK_END:seq=sshVt.appCursor?"\033OF":"\033[F";break;
    case VK_INSERT:seq="\033[2~";break;case VK_DELETE:seq="\033[3~";break;
    case VK_PAGEUP:seq="\033[5~";break;case VK_PAGEDOWN:seq="\033[6~";break;
    default:
      if(k.vk>=VK_F1&&k.vk<=VK_F12){
        static const char* const fn[]={"\033OP","\033OQ","\033OR","\033OS","\033[15~","\033[17~","\033[18~","\033[19~","\033[20~","\033[21~","\033[23~","\033[24~"};
        seq=fn[k.vk-VK_F1];
      }else{
        unsigned char c=k.ASCII;
        if(k.CTRL&&c>='a'&&c<='z')c-=96;
        else if(k.CTRL&&c>='A'&&c<='Z')c-=64;
        if(k.CTRL&&k.vk==VK_SPACE)c=0;
        else if(!c||c>=127||(!k.CTRL&&c<32))return;
        if(KALT(k))data[n++]=27;
        data[n++]=c;
      }
  }
  if(seq){n=strlen(seq);memcpy(data,seq,n);}
  const bool standaloneEscape=k.vk==VK_ESCAPE;
  const bool queued=n&&sshQueueInput((const uint8_t*)data,n,standaloneEscape);
  if(queued){
    if(standaloneEscape){sshUi->escapeRefresh=true;sshUi->escapeAt=millis();}
    startKeyClick();
    sshUi->lastKeyAt=millis();
    if(!sshCursor&&sshVt.cursorVisible)sshVt.mark(sshVt.y);
    sshCursor=true;sshLastBlink=sshUi->lastKeyAt;sshKeyPaint=true;
  }
}

// Heap checks are used by production session admission and low-RAM guards,
// not by a standalone test. Keep only the measurements those guards need.
struct SshHeapSample {
  unsigned internal = 0, largest = 0;
  void capture() {
    internal = (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    largest = (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  }
  void log(const char* stage) const {
    SSH_TRACEF("SSH %s: internal=%u largest=%u PSRAM=%u\n", stage, internal, largest,
      (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
  }
};

static bool validSshHost(const char* host) {
  size_t n = strlen(host);
  if (!n || n >= sizeof sshAuthProfile.host || host[0] == '-' || host[0] == '.') return false;
  for (size_t i = 0; i < n; ++i) {
    char c = host[i];
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
          (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '_')) return false;
  }
  return true;
}

static bool validSshUser(const char* user) {
  const size_t n = strlen(user);
  if (!n || n >= sizeof sshAuthProfile.user) return false;
  for (size_t i = 0; i < n; ++i)
    if ((unsigned char)user[i] <= 32 || (unsigned char)user[i] >= 127) return false;
  return true;
}

static bool validSshProfileFields(const char* name, const char* host, uint16_t port) {
  if (!name[0] || !validSshHost(host) || !port) return false;
  for (const char* p = name; *p; ++p)
    if ((unsigned char)*p < 32 || (unsigned char)*p >= 127) return false;
  return true;
}

static void loadSshProfiles() {
  memset(&sshProfiles, 0, sizeof sshProfiles);
  sshProfiles.magic = SSH_PROFILE_MAGIC; sshProfilesValid = true;
  if (!prefs.isKey("ssh_profiles")) return;
  SshProfileStore data = {};
  if (prefs.getBytesLength("ssh_profiles") != sizeof data ||
      prefs.getBytes("ssh_profiles", &data, sizeof data) != sizeof data ||
      data.magic != SSH_PROFILE_MAGIC || data.count > MAX_SSH_PROFILES) {
    sshProfilesValid = false; return;
  }
  for (unsigned i = 0; i < data.count; ++i) {
    const SshProfile& p = data.entries[i];
    if (!memchr(p.name, 0, sizeof p.name) || !memchr(p.host, 0, sizeof p.host) ||
        !validSshProfileFields(p.name, p.host, p.port)) {
      sshProfilesValid = false; return;
    }
  }
  // Keep all existing names, hosts and ports, but clear legacy usernames,
  // including unused profile entries. Preserve the original blob layout.
  bool scrub=false;
  for(int i=0;i<MAX_SSH_PROFILES;i++){
    if(containsNonzeroBytes(data.entries[i].user,sizeof data.entries[i].user))scrub=true;
    memset(data.entries[i].user,0,sizeof data.entries[i].user);
  }
  sshProfiles = data;
  if(scrub&&prefs.putBytes("ssh_profiles",&data,sizeof data)!=sizeof data){
    sshUsernameCleanupFailed=true;
    ESP3270_LOGL("Could not clear old usernames from SSH profiles; will retry next boot");
  }
}

static bool saveSshProfiles(const void* candidate) {
  if (!sshProfilesValid || !candidate) return false;
  // Never persist a login username even if a caller passes a runtime profile.
  SshProfileStore data = *static_cast<const SshProfileStore*>(candidate);
  if (data.magic != SSH_PROFILE_MAGIC || data.count > MAX_SSH_PROFILES) return false;
  for(int i=0;i<MAX_SSH_PROFILES;i++)memset(data.entries[i].user,0,sizeof data.entries[i].user);
  if (prefs.putBytes("ssh_profiles", &data, sizeof data) != sizeof data) return false;
  SshProfileStore check = {};
  if (prefs.getBytes("ssh_profiles", &check, sizeof check) != sizeof check ||
      memcmp(&data, &check, sizeof data)) {
    sshProfilesValid = false; return false;
  }
  sshProfiles = check;
  return true;
}

// Separate SSH host-key pin namespace; TLS pins always begin with 't'.
// A verified pin is bound to the exact canonical host and TCP port.
static bool sshPinKey(const char* host, uint16_t port, char key[16], char endpoint[80]) {
  if (!validSshHost(host) || !port) return false;
  char lower[64]; strlcpy(lower, host, sizeof lower);
  for (char* p = lower; *p; ++p) if (*p >= 'A' && *p <= 'Z') *p += 'a' - 'A';
  snprintf(endpoint, 80, "%s:%u", lower, (unsigned)port);
  uint8_t hash[32];
  if (mbedtls_sha256_ret((const uint8_t*)endpoint, strlen(endpoint), hash, 0) != 0) return false;
  key[0] = 's';
  for (int i = 0; i < 7; ++i) snprintf(key + 1 + 2*i, 3, "%02x", hash[i]);
  return true;
}
static bool validSshFingerprint(const char* fp) {
  if (strlen(fp) != 50 || strncmp(fp, "SHA256:", 7)) return false;
  for (const char* p = fp + 7; *p; ++p) {
    char c = *p;
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
          (c >= '0' && c <= '9') || c == '+' || c == '/')) return false;
  }
  return true;
}
// Return 1=verified stored pin, 0=missing, -1=invalid/collision/read failure.
static int readSshPin(const char* host, uint16_t port, char out[80]) {
  out[0] = 0;
  char key[16], endpoint[80], value[160];
  if (!sshPinKey(host, port, key, endpoint)) return -1;
  if (!prefs.isKey(key)) return 0;
  String stored = prefs.getString(key, "");
  size_t n = strlen(endpoint);
  if (stored.length() != n + 1 + 50) return -1;
  strlcpy(value, stored.c_str(), sizeof value);
  if (strncmp(value, endpoint, n) || value[n] != '|' || !validSshFingerprint(value + n + 1)) return -1;
  strlcpy(out, value + n + 1, 80);
  return 1;
}
static bool saveSshPin(const char* host, uint16_t port, const char* fp) {
  char key[16], endpoint[80], value[160], check[80];
  if (!validSshFingerprint(fp) || !sshPinKey(host, port, key, endpoint) || prefs.isKey(key)) return false;
  snprintf(value, sizeof value, "%s|%s", endpoint, fp);
  if (!prefs.putString(key, value)) return false;
  return readSshPin(host, port, check) == 1 && !strcmp(check, fp);
}
static bool forgetSshPin(const char* host, uint16_t port) {
  if(!adminAccessAllowed())return false;
  char key[16], endpoint[80], fp[80];
  if (!sshPinKey(host, port, key, endpoint)) return false;
  int state = readSshPin(host, port, fp);
  if (state == 0) return true;
  if (state != 1) return false; // don't erase a colliding/unknown record
  return prefs.remove(key) && !prefs.isKey(key);
}

#if ESP3270_ENABLE_SSH
static bool sshLibraryStarted = false;

// The main loop is the sole TLS job submitter. An explicit TCP session
// does not use the TLS worker; release only an idle TLS worker, never an
// authenticated or pending TLS session, before SSH starts.
static bool retireIdleTlsWorkerForSsh() {
  if(!reapTlsAsyncPoll(portMAX_DELAY))return false;
  if (occupiedTls() || anyTlsAlive() || tlsPending) return false;
  if (!tlsWorkerHandle) return true;
  TlsJob shutdown(TJOB_EXIT);
  if (!submitTlsJob(&shutdown)) return false;
  tlsWorkerHandle = nullptr;
  // FreeRTOS releases a self-deleted task's stack in its idle task.
  // Let the idle task run before checking how much contiguous heap remains.
  delay(150);
  ESP3270_LOGL("SSH: idle TLS worker released; TLS will restart on demand");
  return true;
}

// TLS connect/poll/write/stop all stay on the same worker as SSH.
// Connect runs only while the SSH shell is online (or the main loop has
// accepted the session). A failed/low-memory handshake closes only TLS.
// The return value is worker-local socket state, not the main-loop flag.
static bool serviceLentTlsOnSshWorker(bool active,bool canPark,bool& park){
  if(!sshSharesTlsWorker||!tlsRequestReady)return active;
  if(xSemaphoreTake(tlsRequestReady,0)!=pdTRUE)return active;
  TlsJob* j=tlsPending;
  if(j){
    if(j->op==TJOB_CONNECT){
      unsigned f=(unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
      unsigned b=(unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
      SSH_TRACEF("TLS on SSH worker: free=%u/%u largest=%u/%u; stack watermark=%u\n",
        f,SSH_FIRST_TLS_ENTRY_FREE,b,SSH_FIRST_TLS_ENTRY_BLOCK,(unsigned)uxTaskGetStackHighWaterMark(nullptr));
      if(j->sharedRamStage==2){
        // The handshake completed in a previous round. Never run it again.
        // Until the reserve is accepted, no TN3270 data or pin decision is
        // dispatched to this socket. Keep the earlier SSH shell serviced.
        if(f>=SSH_FIRST_TLS_KEEP_FREE&&b>=SSH_FIRST_TLS_KEEP_BLOCK){
          ESP3270_LOGF("TLS on SSH: post-handshake RAM recovered: free=%u block=%u\n",f,b);
        }else if(f>=SSH_TLS_CRITICAL_FREE&&b>=SSH_TLS_CRITICAL_BLOCK&&
                 (uint32_t)(millis()-j->sharedRamAt)<SSH_TLS_SETTLE_MS&&
                 xSemaphoreGive(tlsRequestReady)==pdTRUE){
          return active; // submitter still owns the live request; no DONE yet
        }else{
          closeWorkerTlsSlot(j->slot);j->result=-2;j->alive=false;
          snprintf(j->detail,sizeof j->detail,"TLS RAM low after handshake: free %u block %u",f,b);
        }
      }else if(active){
        j->result=-2;j->alive=validTlsSlot(j->slot)&&tlsSockets[j->slot]!=nullptr;
        strlcpy(j->detail,"TLS already active",sizeof j->detail);
      }else if(f<SSH_FIRST_TLS_ENTRY_FREE||b<SSH_FIRST_TLS_ENTRY_BLOCK){
        if(!j->sharedRamStage){
          j->sharedRamStage=1;j->sharedRamAt=millis();
          ESP3270_LOGF("TLS on SSH: waiting for RAM: free=%u block=%u\n",f,b);
        }
        // Requeue exactly this request. A synchronous submitter is blocked
        // until DONE, so no other job can replace tlsPending here.
        if((uint32_t)(millis()-j->sharedRamAt)<SSH_TLS_WORKER_WAIT_MS&&
           xSemaphoreGive(tlsRequestReady)==pdTRUE)return active;
        j->result=-2;j->alive=false;snprintf(j->detail,sizeof j->detail,"TLS RAM low before handshake: free %u block %u",f,b);
      }else{
        if(j->sharedRamStage==1)ESP3270_LOGF("TLS on SSH: entry RAM recovered: free=%u block=%u\n",f,b);
        executeTlsJob(j);
        f=(unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
        b=(unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
        SSH_TRACEF("TLS on SSH worker result=%d internal=%u largest=%u stack watermark=%u\n",
          j->result,f,b,(unsigned)uxTaskGetStackHighWaterMark(nullptr));
        if(j->result==1&&(f<SSH_FIRST_TLS_KEEP_FREE||b<SSH_FIRST_TLS_KEEP_BLOCK)){
          if(f>=SSH_TLS_CRITICAL_FREE&&b>=SSH_TLS_CRITICAL_BLOCK){
            j->sharedRamStage=2;j->sharedRamAt=millis();
            ESP3270_LOGF("TLS on SSH: settling handshake RAM: free=%u block=%u\n",f,b);
            if(xSemaphoreGive(tlsRequestReady)==pdTRUE)return active;
          }
          closeWorkerTlsSlot(j->slot);j->result=-2;j->alive=false;
          snprintf(j->detail,sizeof j->detail,"TLS RAM low after handshake: free %u block %u",f,b);
        }
      }
      j->sharedRamStage=0;
      active=workerTlsCount()!=0;
    }else if(j->op==TJOB_POLL||j->op==TJOB_WRITE||j->op==TJOB_STOP){
      executeTlsJob(j);active=workerTlsCount()!=0;
    }else if(j->op==TJOB_PARK&&canPark){
      executeTlsJob(j);park=true;
    }else{
      j->result=-1;j->alive=active; // no PARK/EXIT while SSH channel is live
    }
  }
  xSemaphoreGive(tlsRequestDone);
  return active;
}
// Arduino's sketch preprocessor must not put prototypes referring to the
// ring type ahead of its declaration.
static bool sshRxAllowed(SshByteRing& ring,bool& paused);
static int sshReadIntoRing(SshByteRing& ring,ssh_channel channel,uint8_t* buf,int stream,unsigned limit);
// Bound the application's outstanding output, not the size of the storage.
// A smaller backlog reduces the latency before Ctrl+C/ESC output is visible.
// No host bytes are discarded: the channel and TCP apply backpressure.
constexpr uint32_t SSH_RX_QUEUE_HIGH=24576U;
constexpr uint32_t SSH_RX_QUEUE_LOW=12288U;
static uint32_t sshRxHighWater(uint32_t cap){
  return cap<SSH_RX_QUEUE_HIGH?cap:SSH_RX_QUEUE_HIGH;
}
static bool sshRxAllowed(SshByteRing& ring,bool& paused){
  if(!ring.cap)return false;
  const uint32_t buffered=ring.used();
  const uint32_t high=sshRxHighWater(ring.cap);
  const uint32_t low=high==SSH_RX_QUEUE_HIGH?SSH_RX_QUEUE_LOW:high/2U;
  if(paused){if(buffered<=low)paused=false;}
  else if(buffered>=high)paused=true;
  return !paused;
}
// Only a readiness hint: select cannot see data buffered inside libssh.
// The periodic zero-timeout read and post-pump drain guarantee a fallback.
static bool sshSocketMayRead(ssh_session session){
  const int fd=ssh_get_fd(session);
  if(fd<0||fd>=FD_SETSIZE)return true;
  fd_set readable;FD_ZERO(&readable);FD_SET(fd,&readable);
  struct timeval wait={0,0};
  const int rc=select(fd+1,&readable,nullptr,nullptr,&wait);
  return rc!=0; // includes errors/EOF; libssh alone decides connection state
}
// Use the shared PSRAM worker scratch area for bounded libssh reads,
// then publish the bytes to the SPSC ring in one release operation.
// Keep IO separate from a simultaneously active PSRAM parser span.
static int sshReadIntoRing(SshByteRing& ring,ssh_channel channel,uint8_t* buf,int stream,unsigned limit){
  const uint32_t high=sshRxHighWater(ring.cap),buffered=ring.used();
  if(buffered>=high)return 0;
  uint32_t n=high-buffered;
  if(n>SSH_IO_SCRATCH)n=SSH_IO_SCRATCH;
  if(n>limit)n=limit;
  // The channel is already nonblocking once its PTY/shell opens.
  // Use the public timeout-read API directly, with a zero-millisecond
  // wait, instead of the nonblocking wrapper's separate channel poll.
  // The normal event loop still pumps protocol/window traffic.
  int r=ssh_channel_read_timeout(channel,buf,n,stream,0);
  if(r>0){if(uint32_t(r)>n||!ring.push(buf,(uint32_t)r))return SSH_ERROR;return r;}
  return (r==SSH_AGAIN||r==SSH_EOF)?0:r;
}
#if ESP3270_SSH_EVENT_RX
// Runs synchronously inside the existing worker's libssh calls, never on
// the display core. No allocation, rendering, waiting or recursive SSH API
// calls. Return exactly the number of bytes accepted, not the requested
// size. libssh retains any remainder for a later callback or explicit read.
static int sshEventData(ssh_session,ssh_channel,void* data,uint32_t len,int isStderr,void* user){
  SshSlotContext* q=static_cast<SshSlotContext*>(user);
  if(!q->eventMode||!len)return 0; // shared TLS/second SSH uses the original read path
  const uint8_t bit=isStderr?2U:1U;
  if(!q->eventCopy||!sshRxAllowed(q->terminal.rx,q->rxPaused)){
    q->eventPending|=bit;return 0;
  }
  const uint32_t high=sshRxHighWater(q->terminal.rx.cap);
  const uint32_t used=q->terminal.rx.used();
  uint32_t n=used<high?high-used:0U;
  if(n>len)n=len;
  if(n>q->eventBudget)n=q->eventBudget; // preserve original 6 KiB service bound
  if(n&&!q->terminal.rx.push((const uint8_t*)data,n))n=0;
  if(n<len){
    q->eventPending|=bit;
  }else q->eventPending&=~bit;
  if(n){
    q->eventTotal+=n;q->eventBudget-=n;
  }
  return (int)n;
}
static bool sshConfigureEventMode(void* request,bool solo){
  SshSlotContext* q=static_cast<SshSlotContext*>(request);
  if(solo&&!q->callbackTried){
    q->callbackTried=true;
    q->rxCallbacks.userdata=q;
    q->rxCallbacks.channel_data_function=sshEventData;
    ssh_callbacks_init(&q->rxCallbacks);
    q->callbackInstalled=ssh_set_channel_callbacks(q->channel,&q->rxCallbacks)==SSH_OK;
    ESP3270_LOGF("SSH #%d RX: %s\n",q->slot+1,q->callbackInstalled?"direct event callback":"callback unavailable; bounded reads");
  }
  const bool enabled=solo&&q->callbackInstalled;
  if(enabled!=q->eventMode){
    q->eventMode=q->eventCopy=enabled;
    if(enabled){
      // Login shell could have delivered initial text before registration.
      q->eventPending=3;
      q->eventFallbackAt[0]=q->eventFallbackAt[1]=micros()-50000U;
    }else{
      // Leave any unconsumed bytes in libssh. The original service will
      // resume from stdout and drain both streams.
      q->rxPhase=0;q->rxDrainPending=true;
      q->lastExt=q->lastIdle=micros()-24000U;
    }
  }
  return enabled;
}
// The fallback is essential even if there is no further network traffic:
// a pre-registration banner or partially accepted packet may already
// be in libssh's channel buffer. Suspend queue copying during explicit
// reads so an internal packet callback cannot compete for reserved room.
static int sshEventFallback(void* request,uint8_t* buf,unsigned stream){
  SshSlotContext* q=static_cast<SshSlotContext*>(request);
  const uint8_t bit=1U<<stream;
  q->eventPending&=~bit;
  q->eventFallbackAt[stream]=micros();
  q->eventCopy=false;
  int r=sshReadIntoRing(q->terminal.rx,q->channel,buf,stream,q->eventBudget);
  q->eventCopy=true;
  if(r>0){
    // Even a short read can be limited by the ring's high water mark.
    q->eventPending|=bit;q->eventBudget-=(uint32_t)r;
  }
  return r;
}
#endif
// A blocking key exchange is serialized on the existing 20 KiB worker.
// During this brief interval an existing shell remains allocated and its
// buffered data is untouched. No second FreeRTOS task or libssh global init.
static void publishSshPhase(void* request,int phase){
  SshSlotContext* q=static_cast<SshSlotContext*>(request);
  q->phaseAt=millis();
  const uint32_t floor=(uint32_t)uxTaskGetStackHighWaterMark(nullptr);
  __atomic_store_n(&sshWorkerStackWatermark,floor,__ATOMIC_RELEASE);
  __atomic_store_n(&q->phase,phase,__ATOMIC_RELEASE);
  if(q->secondSsh){
    ESP3270_LOGF("SSH #%d: %s (internal=%u largest=%u stack-free=%u)\n",q->slot+1,sshPhaseName(phase),
      (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
      (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),(unsigned)floor);
  }else if(phase==SSH_PHASE_ONLINE){
    ESP3270_LOGF("SSH #%d ready: stack=%u minimum-free=%u internal=%u largest=%u\n",
      q->slot+1,sshWorkerStackBytes,(unsigned)floor,
      (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
      (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));
  }
}
static bool openWorkerSsh(void* request){
  SshSlotContext* q=static_cast<SshSlotContext*>(request);
  ssh_session session = nullptr;
  ssh_channel channel = nullptr;
  ssh_key hostKey = nullptr;
  unsigned char* hash = nullptr;
  char* fingerprint = nullptr;
  size_t hashLen = 0;
  bool connectAttempted = false;
  ssh_event event = nullptr;
  bool eventAdded = false;
  const bool authenticating = q->job == SSH_JOB_AUTH;
  // The ESP32 port owns library initialization. Do not reconfigure the global
  // mbedTLS allocator, as it may also be used by TN3270/TLS.
  if (!sshLibraryStarted) {
    libssh_begin();
    sshLibraryStarted = true;
    SSH_TRACEF("SSH library initialized: %s\n", ssh_version(0));
  }
  do {
    if(q->secondSsh&&!sshEntryHeadroom()){
      snprintf(q->result.message,sizeof q->result.message,"Second SSH RAM low: free %u block %u",
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));
      break;
    }
    publishSshPhase(q,SSH_PHASE_ALLOC);
    session = ssh_new();
    if (!session) {
      strlcpy(q->result.message, "ssh_new failed (session allocation)", sizeof q->result.message);
      break;
    }
    unsigned int port = q->result.port;
    long timeout = 12;
    bool processConfig = false;
    // No local SSH config is read. The first-connection trust probe never
    // sends credentials; authentication follows an exact pin match.
    if (ssh_options_set(session, SSH_OPTIONS_PROCESS_CONFIG, &processConfig) != SSH_OK ||
        ssh_options_set(session, SSH_OPTIONS_HOST, q->result.host) != SSH_OK ||
        ssh_options_set(session, SSH_OPTIONS_PORT, &port) != SSH_OK ||
        ssh_options_set(session, SSH_OPTIONS_USER, q->terminal.profile.user) != SSH_OK ||
        ssh_options_set(session, SSH_OPTIONS_TIMEOUT, &timeout) != SSH_OK ||
        // Select P-256 ECDH and SHA-2 host signatures to avoid the more
        // stack-intensive software crypto paths on this board.
        // This is an algorithm restriction, not an insecure fallback.
        ssh_options_set(session, SSH_OPTIONS_KEY_EXCHANGE, "ecdh-sha2-nistp256") != SSH_OK ||
        ssh_options_set(session, SSH_OPTIONS_HOSTKEYS, "ecdsa-sha2-nistp256,rsa-sha2-512,rsa-sha2-256") != SSH_OK) {
      snprintf(q->result.message, sizeof q->result.message, "SSH option error: %.100s", ssh_get_error(session));
      break;
    }
    SSH_TRACEF("SSH key exchange to %s:%u (no authentication)\n", q->result.host, (unsigned)q->result.port);
    SSH_TRACEF("SSH before exchange: internal=%u largest=%u PSRAM=%u stack watermark=%u\n",
      (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
      (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
      (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT),
      (unsigned)uxTaskGetStackHighWaterMark(nullptr));
    publishSshPhase(q,SSH_PHASE_CONNECT);
    connectAttempted = true;
    int rc = ssh_connect(session);
    SSH_TRACEF("SSH stack watermark after exchange=%u (rc=%d)\n",
      (unsigned)uxTaskGetStackHighWaterMark(nullptr), rc);
    if (rc != SSH_OK) {
      snprintf(q->result.message, sizeof q->result.message, "SSH connection failed: %.100s", ssh_get_error(session));
      break;
    }
    publishSshPhase(q,SSH_PHASE_KEY);
    if (ssh_get_server_publickey(session, &hostKey) != SSH_OK || !hostKey ||
        ssh_get_publickey_hash(hostKey, SSH_PUBLICKEY_HASH_SHA256, &hash, &hashLen) != SSH_OK ||
        !hash || hashLen != 32) {
      strlcpy(q->result.message, "SSH exchange completed but host key hash failed", sizeof q->result.message);
      break;
    }
    fingerprint = ssh_get_fingerprint_hash(SSH_PUBLICKEY_HASH_SHA256, hash, hashLen);
    if (!fingerprint || !validSshFingerprint(fingerprint)) {
      strlcpy(q->result.message, "SSH host fingerprint formatting failed", sizeof q->result.message);
      break;
    }
    strlcpy(q->result.fingerprint, fingerprint, sizeof q->result.fingerprint);
    // Free the temporary key/hash storage before allocating auth/monitor buffers.
    ssh_string_free_char(fingerprint); fingerprint = nullptr;
    ssh_clean_pubkey_hash(&hash); hash = nullptr;
    ssh_key_free(hostKey); hostKey = nullptr;
    SSH_TRACEF("SSH presented host key: %s\n", q->result.fingerprint);
    if (!authenticating) {
      q->result.passed = true;
      strlcpy(q->result.message, "SSH host key received; not yet verified", sizeof q->result.message);
      break;
    }
    // The worker independently checks the persisted fingerprint received
    // from the main loop. No auth API may execute on a mismatch or empty pin.
    if (!validSshFingerprint(q->expected) || strcmp(q->expected, q->result.fingerprint)) {
      strlcpy(q->result.message, "SSH HOST KEY CHANGED - password NOT sent", sizeof q->result.message);
      ESP3270_LOGL("SSH: stored host key mismatch; authentication refused");
      break;
    }
    ESP3270_LOGL("SSH: verified stored host key; attempting password authentication");
    publishSshPhase(q,SSH_PHASE_AUTH);
    const int auth = ssh_userauth_password(session, nullptr, q->password);
    wipeSecret(q->password, sizeof q->password);
    SSH_TRACEF("SSH auth result=%d internal=%u largest=%u stack watermark=%u\n",
      auth, (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
      (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
      (unsigned)uxTaskGetStackHighWaterMark(nullptr));
    if (auth != SSH_AUTH_SUCCESS) {
      snprintf(q->result.message, sizeof q->result.message,
        "SSH password authentication unsuccessful (code %d)", auth);
      break;
    }
    // All channel/PTY/shell API calls stay on the SSH worker.
    publishSshPhase(q,SSH_PHASE_CHANNEL);
    channel = ssh_channel_new(session);
    if (!channel) {
      snprintf(q->result.message, sizeof q->result.message, "SSH channel allocation failed: %.90s", ssh_get_error(session)); break;
    }
    SshHeapSample shellHeap;
    if (ssh_channel_open_session(channel) != SSH_OK) {
      snprintf(q->result.message, sizeof q->result.message, "SSH channel open failed: %.90s", ssh_get_error(session)); break;
    }
    publishSshPhase(q,SSH_PHASE_PTY);
    if (ssh_channel_request_pty_size(channel, "xterm", COLS, q->terminal.rows) != SSH_OK) {
      snprintf(q->result.message, sizeof q->result.message, "SSH PTY request failed: %.90s", ssh_get_error(session)); break;
    }
    publishSshPhase(q,SSH_PHASE_SHELL);
    if (ssh_channel_request_shell(channel) != SSH_OK) {
      snprintf(q->result.message, sizeof q->result.message, "SSH shell request failed: %.90s", ssh_get_error(session)); break;
    }
    publishSshPhase(q,SSH_PHASE_MONITOR);
    event = ssh_event_new();
    if (!event || ssh_event_add_session(event, session) != SSH_OK) {
      strlcpy(q->result.message, "SSH shell started but session monitor allocation failed", sizeof q->result.message);
      break;
    }
    eventAdded = true;
    shellHeap.capture(); shellHeap.log("shell online");
    // Keep some internal heap available to the network stack. This is a
    // conservative preview guard, not proof of sufficient memory under load.
    if(q->dual&&(shellHeap.internal<(q->secondSsh?SSH_SECOND_KEEP_FREE:q->inheritedTls?4096U:3072U)||shellHeap.largest<(q->secondSsh?SSH_SECOND_KEEP_BLOCK:q->inheritedTls?2048U:1536U))){
      ESP3270_LOGF("SSH shell guard: free=%u required=%u largest=%u required=%u; retaining earlier session\n",
        shellHeap.internal,q->secondSsh?SSH_SECOND_KEEP_FREE:q->inheritedTls?4096U:3072U,shellHeap.largest,q->secondSsh?SSH_SECOND_KEEP_BLOCK:q->inheritedTls?2048U:1536U);
      snprintf(q->result.message,sizeof q->result.message,
        "SSH RAM low after shell: free %u, block %u; earlier session retained",shellHeap.internal,shellHeap.largest);
      break;
    }
    ESP3270_LOGF("SSH #%d online (TERM=xterm), 80x%d; internal=%u largest=%u\n",q->slot+1,q->terminal.rows,shellHeap.internal,shellHeap.largest);
    SSH_TRACEF("SSH shell stack watermark=%u\n",(unsigned)uxTaskGetStackHighWaterMark(nullptr));
    q->result.passed = true;
    ssh_set_blocking(session, 0);
    q->session=session;q->channel=channel;q->event=event;
    q->opened=millis();q->lastExt=q->lastIdle=micros()-8000U;
    q->lastTxAt=micros()-80000U;q->escapeQuiet=false;q->rxPaused=false;
    publishSshPhase(q,SSH_PHASE_ONLINE);
    return true;
  } while (false);
  // Always wipe credentials, including connection/pin/option failure paths.
  if (authenticating) wipeSecret(q->password, sizeof q->password);
  if (event) {
    if (eventAdded) ssh_event_remove_session(event, session);
    ssh_event_free(event);
  }
  if (channel) {
    ssh_set_blocking(session,0);
    if(ssh_channel_is_open(channel)){
      ssh_channel_send_eof(channel); ssh_channel_close(channel);
    }
    ssh_channel_free(channel);
  }
  if (fingerprint) ssh_string_free_char(fingerprint);
  if (hash) ssh_clean_pubkey_hash(&hash);
  if (hostKey) ssh_key_free(hostKey);
  if (session) {
    if (connectAttempted) ssh_disconnect(session);
    ssh_free(session);
  }
  for (char* p = q->result.message; *p; ++p)
    if ((unsigned char)*p < 32 || (unsigned char)*p > 126) *p = ' ';
  ESP3270_LOGF("SSH: %s\n",q->result.message);

  return false;
}

// Cooperative login for a second SSH slot. One libssh operation per
// service round; SSH_AGAIN is retried without blocking the other shell.
// libssh authentication uses SSH_AUTH_AGAIN (a distinct return code).
// Returns 0=continue, 1=shell online, -1=failed or trust probe completed.
static int advanceSecondSsh(void* request){
  SshSlotContext* q=static_cast<SshSlotContext*>(request);
  const int phase=__atomic_load_n(&q->phase,__ATOMIC_ACQUIRE);
  if(__atomic_load_n(&q->stop,__ATOMIC_ACQUIRE)){
    strlcpy(q->result.message,"SSH login cancelled",sizeof q->result.message);return -1;
  }
  const uint32_t now=millis();
  if((uint32_t)(now-q->queuedAt)>=50000U||
      (phase!=SSH_PHASE_QUEUED&&(uint32_t)(now-q->phaseAt)>=(phase==SSH_PHASE_KEX?25000U:phase==SSH_PHASE_CONNECT?18000U:12000U))){
    snprintf(q->result.message,sizeof q->result.message,"SSH timed out: %s",sshPhaseName(phase));return -1;
  }
  if(phase!=SSH_PHASE_QUEUED&&sshStackFloor()<SSH_SECOND_STACK_CRITICAL){
    snprintf(q->result.message,sizeof q->result.message,"SSH stack reserve low: %u; earlier shell retained",sshStackFloor());return -1;
  }
  if(phase!=SSH_PHASE_QUEUED&&
     (heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)<2048U||
      heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)<768U)){
    strlcpy(q->result.message,"SSH login RAM pressure; earlier shell retained",sizeof q->result.message);return -1;
  }
  switch(phase){
    case SSH_PHASE_QUEUED:{
      const uint32_t room=(uint32_t)uxTaskGetStackHighWaterMark(nullptr);
      __atomic_store_n(&sshWorkerStackWatermark,room,__ATOMIC_RELEASE);
      if(room<SSH_SECOND_STACK_ENTRY){
        snprintf(q->result.message,sizeof q->result.message,"Second SSH stack reserve low: %u/%u",unsigned(room),SSH_SECOND_STACK_ENTRY);
        return -1;
      }
      if(!sshEntryHeadroom()){
        snprintf(q->result.message,sizeof q->result.message,"Second SSH RAM low: free %u block %u",
          (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
          (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));return -1;
      }
      publishSshPhase(q,SSH_PHASE_ALLOC);return 0;
    }
    case SSH_PHASE_ALLOC:{
      if(!sshLibraryStarted){libssh_begin();sshLibraryStarted=true;}
      q->session=ssh_new();
      if(!q->session){strlcpy(q->result.message,"SSH session allocation failed",sizeof q->result.message);return -1;}
      unsigned int port=q->result.port;long timeout=12;bool processConfig=false;
      if(ssh_options_set(q->session,SSH_OPTIONS_PROCESS_CONFIG,&processConfig)!=SSH_OK||
         ssh_options_set(q->session,SSH_OPTIONS_HOST,q->result.host)!=SSH_OK||
         ssh_options_set(q->session,SSH_OPTIONS_PORT,&port)!=SSH_OK||
         ssh_options_set(q->session,SSH_OPTIONS_USER,q->terminal.profile.user)!=SSH_OK||
         ssh_options_set(q->session,SSH_OPTIONS_TIMEOUT,&timeout)!=SSH_OK||
         ssh_options_set(q->session,SSH_OPTIONS_KEY_EXCHANGE,"ecdh-sha2-nistp256")!=SSH_OK||
         ssh_options_set(q->session,SSH_OPTIONS_HOSTKEYS,"ecdsa-sha2-nistp256,rsa-sha2-512,rsa-sha2-256")!=SSH_OK){
        snprintf(q->result.message,sizeof q->result.message,"SSH option error: %.100s",ssh_get_error(q->session));return -1;
      }
      ssh_set_blocking(q->session,0);
      publishSshPhase(q,SSH_PHASE_CONNECT);return 0;
    }
    case SSH_PHASE_CONNECT:case SSH_PHASE_KEX:{
      int rc=ssh_connect(q->session);
      if(rc==SSH_AGAIN){
        if(phase==SSH_PHASE_CONNECT){
          const int fd=ssh_get_fd(q->session);
          struct sockaddr_storage peer{};socklen_t len=sizeof peer;
          if(fd>=0&&getpeername(fd,(struct sockaddr*)&peer,&len)==0)
            publishSshPhase(q,SSH_PHASE_KEX);
        }
        return 0;
      }
      if(rc!=SSH_OK){snprintf(q->result.message,sizeof q->result.message,"SSH connect failed: %.100s",ssh_get_error(q->session));return -1;}
      publishSshPhase(q,SSH_PHASE_KEY);return 0;
    }
    case SSH_PHASE_KEY:{
      ssh_key key=nullptr;unsigned char* hash=nullptr;size_t len=0;char* fp=nullptr;
      bool good=ssh_get_server_publickey(q->session,&key)==SSH_OK&&key&&
        ssh_get_publickey_hash(key,SSH_PUBLICKEY_HASH_SHA256,&hash,&len)==SSH_OK&&hash&&len==32;
      if(good)fp=ssh_get_fingerprint_hash(SSH_PUBLICKEY_HASH_SHA256,hash,len);
      good=fp&&validSshFingerprint(fp);
      if(good)strlcpy(q->result.fingerprint,fp,sizeof q->result.fingerprint);
      if(fp)ssh_string_free_char(fp);if(hash)ssh_clean_pubkey_hash(&hash);if(key)ssh_key_free(key);
      if(!good){strlcpy(q->result.message,"SSH host key unavailable",sizeof q->result.message);return -1;}
      if(q->job==SSH_JOB_TRUST){
        q->result.passed=true;
        strlcpy(q->result.message,"SSH host key received; not yet verified",sizeof q->result.message);return -1;
      }
      if(!validSshFingerprint(q->expected)||strcmp(q->expected,q->result.fingerprint)){
        strlcpy(q->result.message,"SSH HOST KEY CHANGED - password NOT sent",sizeof q->result.message);return -1;
      }
      publishSshPhase(q,SSH_PHASE_AUTH);return 0;
    }
    case SSH_PHASE_AUTH:{
      const int rc=ssh_userauth_password(q->session,nullptr,q->password);
      if(rc==SSH_AUTH_AGAIN)return 0; // retain password until real completion
      wipeSecret(q->password,sizeof q->password);
      if(rc!=SSH_AUTH_SUCCESS){snprintf(q->result.message,sizeof q->result.message,"SSH password authentication failed (code %d)",rc);return -1;}
      publishSshPhase(q,SSH_PHASE_CHANNEL);return 0;
    }
    case SSH_PHASE_CHANNEL:{
      if(!q->channel)q->channel=ssh_channel_new(q->session);
      if(!q->channel){strlcpy(q->result.message,"SSH channel allocation failed",sizeof q->result.message);return -1;}
      int rc=ssh_channel_open_session(q->channel);
      if(rc==SSH_AGAIN)return 0;
      if(rc!=SSH_OK){snprintf(q->result.message,sizeof q->result.message,"SSH channel open failed: %.90s",ssh_get_error(q->session));return -1;}
      publishSshPhase(q,SSH_PHASE_PTY);return 0;
    }
    case SSH_PHASE_PTY:{
      int rc=ssh_channel_request_pty_size(q->channel,"xterm",COLS,q->terminal.rows);
      if(rc==SSH_AGAIN)return 0;
      if(rc!=SSH_OK){snprintf(q->result.message,sizeof q->result.message,"SSH PTY request failed: %.90s",ssh_get_error(q->session));return -1;}
      publishSshPhase(q,SSH_PHASE_SHELL);return 0;
    }
    case SSH_PHASE_SHELL:{
      int rc=ssh_channel_request_shell(q->channel);
      if(rc==SSH_AGAIN)return 0;
      if(rc!=SSH_OK){snprintf(q->result.message,sizeof q->result.message,"SSH shell request failed: %.90s",ssh_get_error(q->session));return -1;}
      publishSshPhase(q,SSH_PHASE_MONITOR);return 0;
    }
    case SSH_PHASE_MONITOR:{
      // Allocate/attach once, even if the final RAM sample needs time to
      // settle. All further rounds continue servicing the original shell.
      if(!q->event){
        ssh_event event=ssh_event_new();
        if(!event||ssh_event_add_session(event,q->session)!=SSH_OK){
          if(event)ssh_event_free(event);
          strlcpy(q->result.message,"SSH session monitor allocation failed",sizeof q->result.message);return -1;
        }
        q->event=event;
      }
      SshHeapSample heap;heap.capture();
      if(heap.internal<SSH_SECOND_KEEP_FREE||heap.largest<SSH_SECOND_KEEP_BLOCK){
        // Never wait through critical pressure: the earlier guard above
        // still aborts below 2048 free / 768 largest. Modest short-lived
        // fragmentation may recover within this bounded window.
        if((uint32_t)(millis()-q->phaseAt)<SSH_SECOND_SETTLE_MS)return 0;
        snprintf(q->result.message,sizeof q->result.message,"SSH RAM low after shell: free %u block %u; earlier retained",heap.internal,heap.largest);return -1;
      }
      ESP3270_LOGF("SSH #%d shell reserve: free=%u/%u largest=%u/%u\n",
        q->slot+1,heap.internal,SSH_SECOND_KEEP_FREE,heap.largest,SSH_SECOND_KEEP_BLOCK);
      q->opened=millis();q->lastExt=q->lastIdle=micros()-8000U;
      q->lastTxAt=micros()-80000U;q->escapeQuiet=false;q->rxPaused=false;
      publishSshPhase(q,SSH_PHASE_ONLINE);
      if(sshStackFloor()<SSH_SECOND_STACK_CRITICAL){
        snprintf(q->result.message,sizeof q->result.message,"SSH stack reserve low: %u; earlier shell retained",sshStackFloor());return -1;
      }
      q->result.passed=true;return 1;
    }
    default:strlcpy(q->result.message,"Invalid SSH login phase",sizeof q->result.message);return -1;
  }
}
static void finishWorkerSsh(void* request,const char* reason){
  SshSlotContext* q=static_cast<SshSlotContext*>(request);
  if(reason)strlcpy(q->result.message,reason,sizeof q->result.message);
#if ESP3270_SSH_EVENT_RX
  q->eventMode=q->eventCopy=false; // callback remains valid until channel free
#endif
  if(q->event){ssh_event_remove_session(q->event,q->session);ssh_event_free(q->event);q->event=nullptr;}
  if(q->channel){
    ssh_set_blocking(q->session,0);
    if(ssh_channel_is_open(q->channel)){ssh_channel_send_eof(q->channel);ssh_channel_close(q->channel);}
    ssh_channel_free(q->channel);q->channel=nullptr;
  }
  if(q->session){ssh_set_blocking(q->session,0);ssh_disconnect(q->session);ssh_free(q->session);q->session=nullptr;}
  wipeSecret(q->password,sizeof q->password);
  for(char* p=q->result.message;*p;++p)if((unsigned char)*p<32||(unsigned char)*p>126)*p=' ';
  ESP3270_LOGF("SSH #%d: %s\n",q->slot+1,q->result.message);
  __atomic_store_n(&q->state,SSH_SLOT_DONE,__ATOMIC_RELEASE); // final access
}
// Return a close reason or null. All libssh objects and stream queues are
// explicitly addressed and serviced in bounded, round-robin slices.
static const char* serviceWorkerSsh(void* request,uint8_t* buf,bool& madeProgress,bool readyGate){
  SshSlotContext* q=static_cast<SshSlotContext*>(request);
  ssh_session session=q->session;ssh_channel channel=q->channel;ssh_event event=q->event;
  if(__atomic_load_n(&q->stop,__ATOMIC_ACQUIRE))return "SSH disconnected";
  bool ioError=false;
#if ESP3270_SSH_EVENT_RX
      const bool eventMode=sshConfigureEventMode(q,readyGate);
      const uint32_t eventBefore=q->eventTotal;
      if(eventMode)q->eventBudget=SSH_RX_ROUND_BYTES;
#endif
      bool progress = false,wrote=false,sentEscape=false;
      const bool inputPending=q->terminal.tx.used()!=0;
      const uint32_t txNow=micros();
      // A standalone Escape is deliberately not combined with nearby input
      // or cursor-status replies. These gaps are nonblocking and affect
      // only this session; no key or reply is reordered or discarded.
      if(q->escapeQuiet&&(uint32_t)(txNow-q->lastTxAt)>=60000U)q->escapeQuiet=false;
      if(inputPending&&!q->escapeQuiet&&ssh_channel_is_open(channel)){
        uint32_t want=ssh_channel_window_size(channel);
        if(want>SSH_TX_CHUNK)want=SSH_TX_CHUNK;
        bool standaloneEscape=false;
        uint32_t n=q->terminal.tx.peek(buf,want,&standaloneEscape);
        if(n&&(!standaloneEscape||(uint32_t)(txNow-q->lastTxAt)>=25000U)){
          int w=ssh_channel_write(channel,buf,n);
          if(w>0&&uint32_t(w)<=n){
            q->terminal.tx.consume(w);progress=wrote=true;q->lastTxAt=micros();
            if(standaloneEscape){
              q->escapeQuiet=true;sentEscape=true;
            }
          }else if(w!=SSH_AGAIN&&w!=0)return "SSH shell I/O error";
        }
      }
      // Receive classes share a soft time budget. A libssh call can run
      // past it, but do not stack another expensive class behind it.
      // Resume from the next attempted class, not always stdout. This
      // guarantees progress for extended data and protocol polling too.
      const uint32_t rxRoundStart=micros();
      const bool closingAtStart=!ssh_is_connected(session)||ssh_channel_is_eof(channel)||!ssh_channel_is_open(channel);
      const bool preserveOrder=sentEscape||closingAtStart;
      const unsigned firstPhase=preserveOrder?0U:q->rxPhase;
      bool attempted=false,stdoutTried=false,extTried=false;
#if ESP3270_SSH_EVENT_RX
      if(eventMode){
        if(closingAtStart)q->eventPending|=3;
        const unsigned startStream=q->eventNextStream;
        bool fallbackTried=false;
        // Drain any pending channel bytes; periodically check both
        // streams even if no callback has fired. One bounded read per
        // ordinary round, both on closure before publishing final EOF.
        for(unsigned i=0;i<2&&q->eventBudget&&sshRxAllowed(q->terminal.rx,q->rxPaused);++i){
          const unsigned stream=(startStream+i)&1U;
          if(!(q->eventPending&(1U<<stream))&&
             (uint32_t)(micros()-q->eventFallbackAt[stream])<50000U)continue;
          q->eventNextStream=stream^1U;
          if(stream)extTried=true;else stdoutTried=true;
          fallbackTried=true;
          const int r=sshEventFallback(q,buf,stream);
          if(r<0){ioError=true;break;}
          if(r>0)progress=true;
          if(!closingAtStart)break;
        }
        // A single event pump services all network traffic and invokes
        // the registered callback. Do not do a separate socket select.
        // Busy rounds still give WiFi/other tasks a real tick yield.
        if(!ioError&&!closingAtStart&&q->eventBudget&&sshRxAllowed(q->terminal.rx,q->rxPaused)&&
           (!fallbackTried||(uint32_t)(micros()-rxRoundStart)<SSH_RX_ROUND_US)){
          const int rc=ssh_event_dopoll(event,0);
          if(rc==SSH_ERROR)ioError=true;
        }
        if(q->eventTotal!=eventBefore)progress=true;
      }else
#endif
      for(unsigned step=0;step<3&&!ioError&&sshRxAllowed(q->terminal.rx,q->rxPaused);++step){
        if(!preserveOrder&&attempted&&(uint32_t)(micros()-rxRoundStart)>=SSH_RX_ROUND_US){
          break;
        }
        const unsigned phase=(firstPhase+step)%3U;
        const uint32_t now=micros();
        if(phase==0U){
          // Avoid repeated empty libssh reads when its socket has nothing
          // queued. Never gate a buffered-data hint, first read, key, EOF,
          // resumed flow-control read, or the periodic safety probe.
          bool readDue=!readyGate||preserveOrder||inputPending||wrote||q->escapeQuiet||
            q->terminal.tx.used()!=0||q->rxStreaming||q->rxDrainPending||
            (uint32_t)(now-q->lastStdoutAt)>=SSH_RX_FALLBACK_US;
          if(!readDue){
            readDue=sshSocketMayRead(session);
          }
          if(!readDue)continue;
          const uint32_t drainStart=micros();
          attempted=stdoutTried=true;q->rxPhase=1;
          q->lastStdoutAt=drainStart;
          q->rxDrainPending=false;q->rxStreaming=false;
          const unsigned chunk=readyGate?SSH_IO_SCRATCH:SSH_RX_SHARED_CHUNK;
          for(unsigned remaining=SSH_RX_ROUND_BYTES;remaining&&sshRxAllowed(q->terminal.rx,q->rxPaused);){
            const unsigned limit=remaining<chunk?remaining:chunk;
            int r=sshReadIntoRing(q->terminal.rx,channel,buf,0,limit);
            if(r<0){ioError=true;break;}
            if(!r)break;
            progress=q->rxStreaming=true;
            remaining-=(unsigned)r;
            if((unsigned)r<limit)break; // short read is not EOF
            if(!inputPending&&!q->escapeQuiet&&q->terminal.tx.used())break;
            const uint32_t afterRead=micros();
            if((uint32_t)(afterRead-drainStart)>=2500U||
               (!preserveOrder&&(uint32_t)(afterRead-rxRoundStart)>=SSH_RX_ROUND_US))break;
          }
        }else if(phase==1U){
          const uint32_t extInterval=(readyGate||q->rxStreaming)?24000U:8000U;
          if(!closingAtStart&&(uint32_t)(now-q->lastExt)<extInterval&&
             !ssh_channel_is_eof(channel)&&ssh_channel_is_open(channel))continue;
          attempted=extTried=true;q->rxPhase=2;q->lastExt=now;
          int r=sshReadIntoRing(q->terminal.rx,channel,buf,1,SSH_RX_SHARED_CHUNK);
          if(r<0)ioError=true;
          else if(r>0){
            progress=true;
          }
          // Even an empty stderr read may process a stdout packet.
          // Unconditionally allow the next stdout read.
          q->rxDrainPending=true;
        }else{
          const bool urgent=inputPending||wrote||q->escapeQuiet||q->terminal.tx.used()!=0;
          if(!sentEscape&&(uint32_t)(now-q->lastIdle)<(urgent?2000U:12000U))continue;
          attempted=true;q->rxPhase=0;q->lastIdle=now;
          const int pollResult=ssh_event_dopoll(event,0);
          if(pollResult==SSH_ERROR)ioError=true;
          else if(pollResult==SSH_OK){
            // Event processing can move bytes from the socket into libssh.
            q->rxDrainPending=true;
            if(readyGate)progress=true;
          }
        }
      }

  if(ioError)return "SSH shell I/O error";
  madeProgress|=progress;
  // A poll can discover EOF/CLOSE with final data still buffered. If
  // closure appeared mid-round, let the next round drain both streams in
  // their original order before reporting disconnect.
  if(!progress&&!q->rxPaused&&closingAtStart&&stdoutTried&&extTried&&
     (!ssh_is_connected(session)||ssh_channel_is_eof(channel)||!ssh_channel_is_open(channel)))
    return "SSH shell closed by server/network";
  return nullptr;
}
static void sshSessionWorker(void*) {
  SshSlotContext* live[SESSION_SLOTS]={}; // worker only
  SshSlotContext* pending=nullptr; // worker only, nonblocking second login
  bool activeTls=sshTlsAtLaunch,tlsInherited=sshTlsAtLaunch;
  uint32_t lastDualSample=millis(),lowSince=0,fragmentedSince=0;
  bool reserveWarning=false;
  bool low=false,fragmented=false;
  unsigned busyRounds=0;uint32_t lastSleep=micros();
  int first=0;uint8_t* const buf=sshWorkerScratch; // CPU-only PSRAM scratch
  while(true){
    bool progress=false;
    if(sshLaunchReady&&xSemaphoreTake(sshLaunchReady,0)==pdTRUE){
      SshSlotContext* request=sshLaunchRequest;sshLaunchRequest=nullptr;
      if(request){
        const int slot=request->slot;
        if(request->secondSsh)pending=request;
        else if(openWorkerSsh(request)){
          live[slot]=request;
          __atomic_store_n(&request->state,SSH_SLOT_ONLINE,__ATOMIC_RELEASE);
        }else finishWorkerSsh(request,nullptr);
      }
    }
    int liveBefore=0;for(int i=0;i<SESSION_SLOTS;i++)if(live[i])++liveBefore;
    const bool readyGate=ESP3270_SSH_RX_READY_GATE&&liveBefore==1&&!pending&&!activeTls;
    for(int j=0;j<SESSION_SLOTS;j++){
      int i=(first+j)%SESSION_SLOTS;SshSlotContext* q=live[i];
      if(!q)continue;
      const char* why=serviceWorkerSsh(q,buf,progress,readyGate);
      if(why){live[i]=nullptr;finishWorkerSsh(q,why);}
    }
    first=(first+1)%SESSION_SLOTS;
    if(pending){
      int rc=advanceSecondSsh(pending);
      if(rc!=0){
        SshSlotContext* q=pending;pending=nullptr;
        if(rc>0){live[q->slot]=q;__atomic_store_n(&q->state,SSH_SLOT_ONLINE,__ATOMIC_RELEASE);}
        else finishWorkerSsh(q,nullptr);
      }
    }
    int count=0;for(int i=0;i<SESSION_SLOTS;i++)if(live[i])count++;
    bool park=false;
    activeTls=serviceLentTlsOnSshWorker(activeTls,count==0&&!pending,park);
    if(park)break; // completion already published; TLS sockets remain intact
    if(!activeTls)tlsInherited=false;
    const uint32_t now=millis();
    if((activeTls&&count)||count==2){
      if((uint32_t)(now-lastDualSample)>=(count==2?(low?50U:200U):10000U)){
        lastDualSample=now;SshHeapSample heap;heap.capture();
        bool critical=heap.internal<2048U||heap.largest<(count==2?768U:1024U);
        if(count==2){
          // Log once on entering/leaving a caution band, not on every poll.
          if(!reserveWarning&&(heap.internal<6144U||heap.largest<3072U)){
            reserveWarning=true;
            ESP3270_LOGF("SSH+SSH RAM caution: free=%u block=%u\n",heap.internal,heap.largest);
          }else if(reserveWarning&&heap.internal>=8192U&&heap.largest>=4096U){
            reserveWarning=false;
            ESP3270_LOGF("SSH+SSH RAM recovered: free=%u block=%u\n",heap.internal,heap.largest);
          }
          if(heap.internal<3072U||heap.largest<1536U){
            if(!low){low=true;lowSince=now;}
            if(heap.largest<1024U){
              if(!fragmented){fragmented=true;fragmentedSince=now;}
              if((uint32_t)(now-fragmentedSince)>=150U)critical=true;
            }else fragmented=false;
            if((uint32_t)(now-lowSince)>=3000U)critical=true;
          }else low=fragmented=false;
        }else low=fragmented=false;
        if(critical){
          if(count==2){
            int newer=(uint32_t)(now-live[0]->opened)<=(uint32_t)(now-live[1]->opened)?0:1;
            SshSlotContext* q=live[newer];live[newer]=nullptr;
            ESP3270_LOGF("SSH #%d RAM recovery: free=%u block=%u; earlier SSH retained\n",
              q->slot+1,heap.internal,heap.largest);
            finishWorkerSsh(q,"Low SSH+SSH RAM; earlier SSH retained");
          }else if(tlsInherited){
            for(int i=0;i<SESSION_SLOTS;i++)if(live[i]){
              SshSlotContext* q=live[i];live[i]=nullptr;
              finishWorkerSsh(q,"Low TLS+SSH RAM; SSH closed to retain TLS");
            }
          }else{
            for(int i=0;i<SESSION_SLOTS;i++)if(tlsSockets[i])closeWorkerTlsSlot(i);
            activeTls=false;ESP3270_LOGL("TLS+SSH low internal memory; closing newly opened TLS to retain SSH");
          }
        }
      }
    }
    if(count!=2)low=fragmented=reserveWarning=false;
    if(!count&&!pending&&__atomic_load_n(&sshStopWorker,__ATOMIC_ACQUIRE))break;
    if(progress&&++busyRounds<2&&(uint32_t)(micros()-lastSleep)<2000U)taskYIELD();
    else{
      busyRounds=0;
      // Under sustained RX, second login, or shared TLS work, preserve
      // the old real tick yield. A key wakes an idle SSH-only worker.
      if(!progress&&count&&!pending&&!activeTls){
        bool urgent=false;
        for(int i=0;i<SESSION_SLOTS;i++){
          if(live[i]&&(live[i]->terminal.tx.used()||live[i]->escapeQuiet)){
            urgent=true;break;
          }
        }
        const TickType_t idleTicks=pdMS_TO_TICKS(4);
        ulTaskNotifyTake(pdTRUE,urgent?1:(idleTicks?idleTicks:1));
      }else vTaskDelay(1);
      lastSleep=micros();
    }
  }
  // PARK completion was supplied to the TLS queue. Non-shared workers
  // signal their own retirement; a single shared worker owns all handles.
  if(!sshSharesTlsWorker)xSemaphoreGive(sshWorkerDone);
  vTaskDelete(nullptr);
}

#endif

// Main loop, never during the blocking SSH handshake. If normal task
// creation fails after PARK, the unowned TLS socket must be closed rather
// than silently left live (or used on a different core without ownership).
static bool restoreTlsAfterSsh(){
  if(!tlsLentToSsh)return true;
  if(tlsWorkerHandle){
    if(!tlsSharedReady||!parkTlsWorker()){
      // Keep the existing task as the TLS owner if it could not be parked.
      // In this unusual path a subsequent SSH attempt will be refused.
      ESP3270_LOGL("TLS worker restore: park failed; retained existing owner");
      return false;
    }
  }
  TnSlot* restoredOwner=tlsOwner;
  tlsLentToSsh=false;tlsSharedReady=false;tlsOwner=nullptr;
  if(!restoredOwner||!restoredOwner->tlsAlive)return true;
  TnContextScope restoreView(restoredOwner);
  // A disconnect requested during the handoff must not revive the slot.
  if(!tnOccupied(tnIndex())){
    TlsJob stop(TJOB_STOP,tnIndex());executeTlsJob(&stop);
    discardTlsAsyncBytes(tnIndex());tlsSocketAlive=false;
    return true;
  }
  if(ensureTlsWorker()){
    ESP3270_LOGL("TLS worker restored; existing pinned TLS connection retained");
    return true;
  }
  // No worker can touch the TLS object now. A stop only closes/frees the
  // transport; no handshake or application data is sent from the main loop.
  TlsJob stop(TJOB_STOP,tnIndex());executeTlsJob(&stop);
  discardTlsAsyncBytes(tnIndex());
  tlsSocketAlive=false;sessionUp=false;sessionWanted=false;kbLocked=true;
  setStatus("OFFLINE");menuDirty=true;
  if(!menuMode&&!foregroundSsh&&tn==tnView)openMenu();
  ESP3270_LOGL("TLS worker restore failed; TLS connection closed safely");
  return false;
}
static void failSshLaunch(const char* reason) {
  wipeSecret(sshAuthPassword,sizeof sshAuthPassword);
  strlcpy(sshResult.message,reason,sizeof sshResult.message);
  // No submitted request reaches this helper. During second admission a
  // live first shell and its shared TLS ownership must be left untouched.
  if(sshSlotReserved(sshRequestedSlot)&&!sshJobPending&&!sshSlotUsable(sshRequestedSlot)){
    // Only a freshly allocated QUEUED slot with no worker owning it.
    if(!sshWorkerBusy)releaseSshSlotContext(sshRequestedSlot);
  }
  if(!sshWorkerBusy)setSshHeapPreference(false);
  bool restored=sshWorkerBusy?true:restoreTlsAfterSsh();
  mstate=M_CONN;snprintf(mmsg,sizeof mmsg,"%.71s",restored?reason:"SSH failed; TLS worker restore failed");
  ESP3270_LOGF("SSH: %s\n",mmsg);menuDirty=true;
}
static void startSshJob(uint8_t job) {
  if (sshJobPending || (job!=SSH_JOB_TRUST&&job!=SSH_JOB_AUTH)){wipeSecret(sshAuthPassword,sizeof sshAuthPassword);return;}
  const bool second=sshWorkerBusy&&sshSessionUsable();
  if(sshWorkerBusy&&!second){wipeSecret(sshAuthPassword,sizeof sshAuthPassword);return;}
  TnSlot* owner=occupiedTls();
  TnContextScope preserve(owner?owner:(firstOccupiedTn()?firstOccupiedTn():tnView));
  sshJobMode = job;
  mstate = M_SSH_AUTH_WAIT;
  if(!sessionSlotFree(sshRequestedSlot)||anyPendingTn()||!allActiveTnInPsram()){
    failSshLaunch("Selected slot unavailable, pending 3270, or PSRAM unavailable");return;
  }
#if ESP3270_ENABLE_SSH
  const bool dualTcp = sessionUp && sessionWanted && !cfgTls && client == &plainClient;
  const bool dualTls = sessionUp && sessionWanted && cfgTls &&
                       tlsSocketAlive && tlsWorkerHandle && !tlsLentToSsh && tlsPsramAllocator;
  const bool dual = dualTcp||dualTls;
  if(!second){
    sshTlsAtLaunch=dualTls;
    sshSharesTlsWorker=dualTls||(job==SSH_JOB_AUTH&&havePsram&&tlsPsramAllocator);
    if(tlsLentToSsh){wipeSecret(sshAuthPassword,sizeof sshAuthPassword);snprintf(mmsg,sizeof mmsg,"TLS owner recovery pending; reboot before SSH");mstate=M_CONN;return;}
  }
  if (tnActiveCount() && !dual) {
    failSshLaunch("3270 not ready for multi mode (TLS needs PSRAM allocator)");return;
  }
  const char* host = sshAuthProfile.host;
  const uint16_t port = sshAuthProfile.port;
  if (WiFi.status() != WL_CONNECTED || !validSshHost(host) || !port || !validSshUser(sshAuthProfile.user)) {
    failSshLaunch("SSH requires WiFi, valid host and login username"); return;
  }
  if (job == SSH_JOB_AUTH) {
    // Re-read the NVS pin immediately before starting the worker. A missing,
    // edited or malformed record cannot be bypassed by the password screen.
    char verified[80];
    if (readSshPin(host, port, verified) != 1 || strcmp(verified, sshAuthExpected)) {
      failSshLaunch("SSH host key pin unavailable or changed - refused"); return;
    }
  }
  if(second){
    // SSH + SSH never coexists with a 3270 session (two-slot limit).
    if(!havePsram||!tlsPsramAllocator){
      failSshLaunch("Two SSH sessions require PSRAM crypto allocator");return;
    }
    if(sshStackFloor()<SSH_SECOND_STACK_ENTRY){
      char why[100];snprintf(why,sizeof why,"Second SSH stack reserve low: %u/%u",
        sshStackFloor(),SSH_SECOND_STACK_ENTRY);failSshLaunch(why);return;
    }
    // An idle WiFi allocation/packet burst can be temporary. Drain the
    // first SSH parser for at most 250 ms and reclaim only inactive TN
    // allocations before judging the unchanged RAM gate.
    if(!sshEntryHeadroom()){
      releaseInactiveTnSlots();
      for(int i=0;i<10&&!sshEntryHeadroom();i++){
        serviceSshTerminal(false);delay(25);
      }
    }
    if(!sshEntryHeadroom()){
      char why[100];snprintf(why,sizeof why,"Second SSH RAM low: free %u/%u block %u/%u",
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),SSH_SECOND_ENTRY_FREE,
        (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),SSH_SECOND_ENTRY_BLOCK);
      failSshLaunch(why);return;
    }
    ESP3270_LOGF("Second SSH preflight: free=%u/%u largest=%u/%u stack-free=%u/%u\n",
      (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),SSH_SECOND_ENTRY_FREE,
      (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),SSH_SECOND_ENTRY_BLOCK,
      sshStackFloor(),SSH_SECOND_STACK_ENTRY);
    if(!allocateSshSlotContext(sshRequestedSlot,job)){failSshLaunch("Second SSH PSRAM allocation failed");return;}
    SshSlotContext* q=sshSlots[sshRequestedSlot];q->dual=true;q->secondSsh=true;
    wipeSecret(sshAuthPassword,sizeof sshAuthPassword);
    if(!sshLaunchReady){
      releaseSshSlotContext(sshRequestedSlot);failSshLaunch("SSH request queue unavailable");return;
    }
    sshJobPending=true;
    sshLaunchRequest=q;
    if(xSemaphoreGive(sshLaunchReady)!=pdTRUE){
      sshLaunchRequest=nullptr;sshJobPending=false;
      releaseSshSlotContext(sshRequestedSlot);failSshLaunch("SSH request queue busy");return;
    }
    ESP3270_LOGF("SSH #%d: second login queued\n",sshRequestedSlot+1);
    return;
  }
  if(!ensureSshWorkerScratch()){
    failSshLaunch("SSH PSRAM scratch allocation failed");return;
  }
  sshResult = SshSessionResult{};
  strlcpy(sshResult.host, host, sizeof sshResult.host);
  sshResult.port = port;
  SSH_TRACEF("SSH before memory recovery: internal=%u largest=%u PSRAM=%u\n",
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
    (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
  // Free unused slot allocations and purely optional paint caches. Active
  // screen/record contents survive; exact paint caches can be rebuilt in PSRAM.
  releaseInactiveTnSlots();
  {
    TnContextScope savedContext(tn);
    for(int i=0;i<SESSION_SLOTS;i++)if(tnOccupied(i)){
      tn=&tnSlots[i];
      if(paintedGlyph||paintedStyle)releasePaintCache();
    }
  }
  // Do not reset a live TN3270 record, including a partial IAC record.
  // Ensure full PSRAM receive capacity *before* considering a worker handoff.
  if(dual){
    if(!screenInPsram||recLen>REC_MAX){
      failSshLaunch("Dual mode needs PSRAM screen/receive buffers");return;
    }
    uint8_t* external=(uint8_t*)heap_caps_realloc(rec,REC_MAX,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
    if(!external){failSshLaunch("Could not retain 3270 receive buffer in PSRAM");return;}
    rec=external;recCapacity=REC_MAX;
    SSH_TRACEF("SSH dual mode: retained %s receive buffer (%d bytes, partial=%d) in PSRAM\n",dualTls?"TLS":"TCP",recCapacity,recLen);
  }else releaseRecord();
  if(dualTls){
    if(!parkTlsWorker()){failSshLaunch("Could not park TLS worker; existing TLS retained");return;}
    tlsOwner=tn;
    tlsLentToSsh=true;tlsSharedReady=false;
    ESP3270_LOGL("TLS worker parked without closing the pinned TLS socket");
  }else if(!retireIdleTlsWorkerForSsh()){
    failSshLaunch("Could not retire idle TLS worker safely");return;
  }
  releasePaintCache(); // purely visual cache; parser state is unaffected
  SshHeapSample before;
  before.capture(); before.log("before task (after memory recovery)");
  const unsigned stackBytes=chooseSshWorkerStack(havePsram,tlsPsramAllocator);
  const unsigned requiredFree=stackBytes+SSH_WORKER_HEAP_RESERVE+(dualTls?4096U:dualTcp?2048U:0U);
  // The contiguous allocation is the worker stack; task metadata and
  // other allocations also have the separate 8192-byte aggregate reserve.
  // Retain ample alignment/allocator padding without rejecting e.g. a
  // 17396-byte block for a 16384-byte stack by a mere 12 bytes.
  const unsigned requiredLargest=stackBytes+(stackBytes==SSH_PSRAM_STACK?768U:1024U);
  if(before.largest<requiredLargest||before.internal<requiredFree){
    delay(250); // allow the FreeRTOS idle task and TCP buffers extra time
    before.capture();before.log("after extra worker reclamation");
  }
  SSH_TRACEF("SSH preflight: stack=%u free=%u/%u largest=%u/%u (actual/required)\n",
    stackBytes,before.internal,requiredFree,before.largest,requiredLargest);
  if(before.largest<requiredLargest||before.internal<requiredFree){
    char reason[100];
    snprintf(reason,sizeof reason,"SSH RAM low before launch: free %u/%u, block %u/%u",
      before.internal,requiredFree,before.largest,requiredLargest);
    failSshLaunch(reason);return;
  }
  if(!sshWorkerDone)sshWorkerDone=xSemaphoreCreateBinary();
  if(!sshLaunchReady)sshLaunchReady=xSemaphoreCreateBinary();
  if(!sshWorkerDone||!sshLaunchReady){failSshLaunch("Could not allocate SSH worker semaphores");return;}
  xSemaphoreTake(sshLaunchReady,0);sshLaunchRequest=nullptr;
  if(!allocateSshSlotContext(sshRequestedSlot,job)){
    failSshLaunch("SSH requires PSRAM; terminal allocation failed");return;
  }
  SshSlotContext* q=sshSlots[sshRequestedSlot];q->dual=dual;q->inheritedTls=dualTls;
  wipeSecret(sshAuthPassword,sizeof sshAuthPassword);
  if(sshSharesTlsWorker&&!ensureTlsQueue()){
    failSshLaunch("Could not allocate shared TLS request queue");return;
  }
  if(sshSharesTlsWorker&&!dualTls){
    // SSH-first: no TLS socket yet, but keep the worker available for
    // future TLS requests. No second task stack will be allocated.
    tlsOwner=nullptr;tlsLentToSsh=true;tlsSharedReady=false;
  }
  xSemaphoreTake(sshWorkerDone,0);
  __atomic_store_n(&sshStopWorker,false,__ATOMIC_RELEASE);
#if defined(FABGLIB_VIDEO_CPUINTENSIVE_TASKS_CORE)
  const int displayCore = FABGLIB_VIDEO_CPUINTENSIVE_TASKS_CORE;
#else
  const int displayCore = xPortGetCoreID();
#endif
#if CONFIG_FREERTOS_UNICORE
  const int workerCore = displayCore;
#else
  const int workerCore = displayCore == 0 ? 1 : 0;
#endif
  setSshHeapPreference(true); // before any libssh allocation on the worker
  sshWorkerStackBytes=stackBytes;
  __atomic_store_n(&sshWorkerStackWatermark,(uint32_t)stackBytes,__ATOMIC_RELEASE);
  sshWorkerBusy=true;sshWorkerRecovering=false;sshJobPending=true;
  sshLaunchRequest=q;xSemaphoreGive(sshLaunchReady);
  sshInputWakeTask=nullptr;
  if (xTaskCreatePinnedToCore(sshSessionWorker, sshSharesTlsWorker?"3270secure":"3270ssh", stackBytes,
                              nullptr, 2, sshSharesTlsWorker?&tlsWorkerHandle:&sshInputWakeTask, workerCore) != pdPASS) {
    xSemaphoreTake(sshLaunchReady,0);sshLaunchRequest=nullptr;
    sshInputWakeTask=nullptr;
    sshWorkerBusy=false;sshJobPending=false;
    if(sshSharesTlsWorker)tlsWorkerHandle=nullptr;
    failSshLaunch("Unable to start SSH worker task"); return;
  }
  if(sshSharesTlsWorker)sshInputWakeTask=tlsWorkerHandle;
  ESP3270_LOGF("SSH worker: stack=%u, scratch=%u PSRAM, mbedTLS=%s\n",
    stackBytes,SSH_IO_SCRATCH,tlsPsramAllocator?"PSRAM-first":"SDK default");
  SSH_TRACEF("SSH worker cores: display=%d worker=%d\n",displayCore,workerCore);
#else
  failSshLaunch("SSH disabled at compile time (ESP3270_ENABLE_SSH=0)");
#endif
}

static void requestSshDisconnect(int slot){
  if(!sshSlotUsable(slot))return;
  SshSlotContext* q=sshSlots[slot];q->stopping=true;
  __atomic_store_n(&q->stop,true,__ATOMIC_RELEASE);
  if(foregroundSsh&&sshSlot==slot&&!menuMode)openMenu();
  if(menuMode&&mstate==M_CONN){menuDirty=true;snprintf(mmsg,sizeof mmsg,"Closing SSH session %d...",slot+1);}
  sshStatusDirty=true;markAllSlotOia();
}
// Main/display task only, after the key-probe job has closed its socket.
static void promptSshPassword();
static bool acceptNewSshPin(){
  sshAuthExpected[0]=0;
  if(sshJobMode!=SSH_JOB_TRUST||!sshResult.passed||
     strcmp(sshResult.host,sshAuthProfile.host)||sshResult.port!=sshAuthProfile.port||
     !validSshFingerprint(sshResult.fingerprint))return false;
  // saveSshPin refuses any existing record (even a corrupt/colliding one)
  // and verifies the new record by reading it back. Never replace a pin here.
  if(!saveSshPin(sshAuthProfile.host,sshAuthProfile.port,sshResult.fingerprint))return false;
  if(readSshPin(sshAuthProfile.host,sshAuthProfile.port,sshAuthExpected)!=1||
     strcmp(sshAuthExpected,sshResult.fingerprint)){
    sshAuthExpected[0]=0;return false;
  }
  return true;
}
static void serviceSshWorker(){
  if(!sshWorkerBusy)return;
  TnContextScope preserve((tlsLentToSsh&&tlsOwner)?tlsOwner:tnView);
  bool launchCompleted=false,trustReady=false,launchCancelled=false;
  if(pendingSecondSsh()){
    SshSlotContext* q=sshSlots[sshRequestedSlot];
    if(!q->cancelled&&__atomic_load_n(&q->state,__ATOMIC_ACQUIRE)==SSH_SLOT_QUEUED&&(uint32_t)(millis()-q->queuedAt)>=55000U)
      cancelSecondSsh("Login timed out; cancelling");
  }
  for(int i=0;i<SESSION_SLOTS;i++)if(sshSlotReserved(i)){
    SshSlotContext* q=sshSlots[i];
    const int state=__atomic_load_n(&q->state,__ATOMIC_ACQUIRE);
    if(state==SSH_SLOT_ONLINE&&!q->online&&q->cancelled){
      // The timeout/cancel raced shell completion: close it without displaying.
      q->stopping=true;__atomic_store_n(&q->stop,true,__ATOMIC_RELEASE);
    }else if(state==SSH_SLOT_ONLINE&&!q->online){
      q->online=true;sshJobPending=false;
      tnSlots[i].lastCloseCause=TN_CLOSE_NONE;
      const SshProfile& p=q->terminal.profile;
      rememberSlot(i,SLOT_RECALL_SSH,p.name,p.host,p.port);
      if(tlsLentToSsh){
        tlsSharedReady=true;
        if(tlsOwner&&tlsOwner->tlsAlive&&!tnOccupied(int(tlsOwner-tnSlots))){
          TnContextScope closing(tlsOwner);netStop();
        }
      }
      mstate=M_CONN;sshSlot=i;beginSshTerminal();markAllSlotOia();
    }
    if(state==SSH_SLOT_DONE){
      const bool wasOnline=q->online;
      if(!wasOnline&&i==sshRequestedSlot&&sshJobPending){
        sshResult=q->result;sshJobPending=false;launchCompleted=true;launchCancelled=q->cancelled;
        trustReady=!q->cancelled&&q->job==SSH_JOB_TRUST&&q->result.passed&&validSshFingerprint(q->result.fingerprint);
      }
      if(wasOnline&&!q->stopping){
        const bool wifiLost=WiFi.status()!=WL_CONNECTED;
        tnSlots[i].lastCloseCause=wifiLost?TN_CLOSE_WIFI:TN_CLOSE_SSH_ENDED;
        if(wifiLost)queueWifiRecovery(i);
      }
      if(wasOnline&&foregroundSsh&&sshSlot==i&&!menuMode)openMenu();
      if(wasOnline&&menuMode&&mstate==M_CONN)snprintf(mmsg,sizeof mmsg,"SSH #%d: %.57s",i+1,q->result.message);
      releaseSshSlotContext(i);
      if(wasOnline){
        ESP3270_LOGF("SSH #%d slot released: internal=%u largest=%u PSRAM free=%u\n",i+1,
          (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
          (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
          (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT));
      }
      sshStatusDirty=true;menuDirty=true;markAllSlotOia();
    }else if(q->online&&!q->stopping&&WiFi.status()!=WL_CONNECTED){
      tnSlots[i].lastCloseCause=TN_CLOSE_WIFI;
      queueWifiRecovery(i);requestSshDisconnect(i);
    }
  }
  bool any=false;for(int i=0;i<SESSION_SLOTS;i++)if(sshSlotReserved(i))any=true;
  if(!any){
    // No libssh resources or live slot memory remain. Only this main-loop
    // decision retires the task, so a second launch cannot race task exit.
    sshWorkerRecovering=true;
    // No live/queued slot can enqueue now. Stop publishing the notification
    // target before a PARK or task deletion can invalidate its handle.
    sshInputWakeTask=nullptr;
    if(tlsLentToSsh){
      tlsSharedReady=true;
      if(!restoreTlsAfterSsh()){
        trustReady=false;sshResult.passed=false;
        strlcpy(sshResult.message,"TLS worker restore failed; see Serial",sizeof sshResult.message);
      }
    }else{
      __atomic_store_n(&sshStopWorker,true,__ATOMIC_RELEASE);
      xSemaphoreTake(sshWorkerDone,portMAX_DELAY);
      delay(150);
    }
    setSshHeapPreference(false); // all SSH library objects have been released
    sshWorkerRecovering=false;sshWorkerBusy=false;menuDirty=true;
  }
  if(launchCompleted){
    if(trustReady){
      if(acceptNewSshPin()){
        ESP3270_LOGL("SSH: first-use host key accepted and saved");
        promptSshPassword(); // authentication still uses a fresh exchange and checks the pin
      }else{
        wipeSecret(sshAuthProfile.user,sizeof sshAuthProfile.user);
        mstate=M_CONN;snprintf(mmsg,sizeof mmsg,"Could not save SSH key - refused");
      }
    }
    else if(!launchCancelled|| (menuMode&&mstate==M_CONN)){
      if(!launchCancelled)mstate=M_CONN;
      snprintf(mmsg,sizeof mmsg,"%.71s",sshResult.message);
    }
    menuDirty=true;
  }
  if(!sshSlotUsable(sshSlot)&&!foregroundSsh){
    for(int i=0;i<SESSION_SLOTS;i++)if(sshSlotUsable(i)){sshSlot=i;break;}
  }
}

static void mline(int row, const char* s, Color fg = Color::White, Color bg = Color::Black) {
  // In a monochrome theme, all bars/selection backgrounds use its ink
  // with black lettering for contrast. Ordinary text uses ink on black.
  if(cfgTheme!=THEME_IBM){
    bg=themeColor(bg);fg=bg==Color::Black?themeColor(fg):Color::Black;
  }
  char b[COLS + 1];
  snprintf(b, sizeof b, " %-*s", COLS - 1, s);
  if(menuSurfaceValid&&menuMode&&!saverActive&&row>=0&&row<25){
    const uint32_t bit=1UL<<row;menuRowsSeen|=bit;
    uint32_t hash=2166136261U;
    for(int i=0;i<COLS;i++)hash=(hash^uint8_t(b[i]))*16777619U;
    hash=(hash^uint8_t(fg))*16777619U;hash=(hash^uint8_t(bg))*16777619U;
    if((menuRowsValid&bit)&&menuRowHash[row]==hash)return;
    menuRowHash[row]=hash;menuRowsValid|=bit;
  }
  canvas.setPenColor(fg);
  canvas.setBrushColor(bg);
  int y = VGA_Y0 + row * CELL_H;
  if (CELL_H > curFontH) canvas.fillRectangle(0, y, COLS * CELL_W - 1, y + CELL_H - 1);
  canvas.drawText(0, y + glyphOff, b);
}

// ---- WiFi scan (non-blocking) ----
static void scanFailed(const char* why) {
  ESP3270_LOGF("WiFi scan failed: %s (heap %u, largest block %u)\n", why,
                (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
  snprintf(mmsg, sizeof mmsg, "Scan failed: %s (free heap %uK)", why, (unsigned)(ESP.getFreeHeap() / 1024));
  WiFi.scanDelete();
  mstate = M_WIFI; menuDirty = true;
}

// Apply the radio policy before association, never during a live session.
// Disable modem sleep for interactive latency and request HT20 for stability.
static void configureWifiRadio() {
  if (!WiFi.setSleep(false)) ESP3270_LOGL("WiFi: could not disable power saving");
#if ESP3270_WIFI_HT20
  const esp_err_t rc = esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW_HT20);
  if (rc == ESP_OK) {
    ESP3270_LOGL("WiFi: station HT20 configured (20 MHz)");
  } else {
    // Keep connection attempts working even if the driver rejects the policy.
    ESP3270_LOGF("WiFi: station HT20 configuration failed: %s\n", esp_err_to_name(rc));
  }
#endif
}

// Stop the radio completely and start it again: the same clean state as boot.
static void restartWifiDriver() {
  ESP3270_LOGL("WiFi: restarting driver");
  WiFi.disconnect(true);
  delay(150);
  WiFi.mode(WIFI_OFF);
  delay(300);
  WiFi.mode(WIFI_STA);
  configureWifiRadio();
  delay(400);
}

static void beginScan() {
  WiFi.mode(WIFI_STA);
  if (WiFi.status() != WL_CONNECTED && scanStage == 0) restartWifiDriver();   // start from a clean radio: a half-finished connect attempt aborts scans
  WiFi.scanDelete();
  ESP3270_LOGF("WiFi scan: starting (mode %d, status %d, dwell %u ms, free heap %u)\n",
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
  ESP3270_LOGF("rescue: esp_wifi_scan_get_ap_num -> %s, %u networks\n", esp_err_to_name(e1), (unsigned)cnt);
  if (e1 != ESP_OK || cnt == 0) return false;
  if (cnt > 40) cnt = 40;
  wifi_ap_record_t* r = (wifi_ap_record_t*)malloc(cnt * sizeof(wifi_ap_record_t));
  if (!r) { ESP3270_LOGL("rescue: out of memory"); return false; }
  uint16_t m = cnt;
  esp_err_t e2 = esp_wifi_scan_get_ap_records(&m, r);
  ESP3270_LOGF("rescue: esp_wifi_scan_get_ap_records -> %s, %u records\n", esp_err_to_name(e2), (unsigned)m);
  if (e2 != ESP_OK) { free(r); return false; }
  scanCount = 0; scanRaw = m;
  for (int i = 0; i < (int)m; i++) {
    ESP3270_LOGF("  [%d] \"%s\" rssi %d ch %d\n", i, (const char*)r[i].ssid, (int)r[i].rssi, (int)r[i].primary);
    addScanEntry((const char*)r[i].ssid, r[i].rssi, r[i].authmode == WIFI_AUTH_OPEN);
  }
  free(r);
  sortScan();
  lsel = 0;
  mstate = M_SCAN; menuDirty = true;
  return scanCount > 0;
}

static void collectScan(int n) {
  ESP3270_LOGF("WiFi scan: %d networks\n", n);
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

static void clearLoginEditor(){
  wipeSecret(loginEdit,sizeof(LoginRecord));wipeSecret(tbuf,sizeof tbuf);tlen=0;tshow=false;
}
static void openLoginEditor(int index){
  if(!profileShortcutsAllowed(index))return;
  clearLoginEditor();
  SlotRecall id{};
  if(!loginIdentity(index,id))return;
  // Existing secrets are not prefilled into the editor.
  loginEdit->magic=LOGIN_MAGIC;loginEdit->identity=id;
  loginEdit->layout=id.kind==SLOT_RECALL_SSH?LOGIN_NATIVE_SSH:LOGIN_TAB;
  if(id.kind!=SLOT_RECALL_SSH){
    LoginRecord previous{};
    if(loadLogin(id,previous)==1&&(previous.layout==LOGIN_ENTER||previous.layout==LOGIN_SEPARATE))
      loginEdit->layout=LOGIN_ENTER;
    wipeSecret(&previous,sizeof previous);
  }
  mstate=M_LOGIN_SETUP;
}
static void beginSshProfileEdit(int idx) {
  if (!sshProfilesValid) { snprintf(mmsg, sizeof mmsg, "SSH profile storage invalid; not overwritten"); return; }
  if (idx < 0 && sshProfiles.count >= MAX_SSH_PROFILES) {
    snprintf(mmsg, sizeof mmsg, "SSH profile list full"); return;
  }
  if (idx >= sshProfiles.count) return;
  sshEditIndex = idx;
  pendAuto=idx>=0&&profileAutoConnect(connCount+idx);
  memset(&sshEditProfile, 0, sizeof sshEditProfile);
  sshEditProfile.port = 22;
  if (idx >= 0) sshEditProfile = sshProfiles.entries[idx];
  startText(TG_SSH_NAME, "SSH connection name:", sshEditProfile.name, 23, false);
}

static void commitSshProfileEdit() {
  if(!adminAccessAllowed())return;
  if (!validSshProfileFields(sshEditProfile.name, sshEditProfile.host, sshEditProfile.port)) {
    snprintf(mmsg, sizeof mmsg, "Invalid SSH profile"); return;
  }
  SshProfileStore next = sshProfiles;
  int idx = sshEditIndex;
  if (idx < 0) {
    if (next.count >= MAX_SSH_PROFILES) return;
    idx = next.count++;
  }
  if (idx >= next.count) return;
  if(sshEditIndex>=0){
    const SshProfile& old=sshProfiles.entries[idx];
    if(strcmp(old.name,sshEditProfile.name)||strcasecmp(old.host,sshEditProfile.host)||old.port!=sshEditProfile.port){
      if(!forgetProfileLogin(connCount+idx)){snprintf(mmsg,sizeof mmsg,"Could not remove old Auto-login; edit cancelled");return;}
    }
  }
  next.entries[idx] = sshEditProfile;
  if (!saveSshProfiles(&next)) {
    snprintf(mmsg, sizeof mmsg, "Could not save SSH profile; retry"); return;
  }
  sshProfileSelect = idx; csel = connCount + idx;
  if(!setProfileAutoConnect(csel,pendAuto))snprintf(mmsg,sizeof mmsg,"SSH saved; Auto-connect setting could not be saved");
  else snprintf(mmsg,sizeof mmsg,"Saved SSH connection - Auto-connect %s",pendAuto?"ON":"OFF");
  profileEditorReturn();
}

static void deleteSelectedSshProfile() {
  if(!adminAccessAllowed())return;
  if (sshProfileSelect < 0 || sshProfileSelect >= sshProfiles.count) return;
  if(!forgetProfileLogin(connCount+sshProfileSelect)){snprintf(mmsg,sizeof mmsg,"Could not remove Auto-login; delete cancelled");return;}
  SshProfileStore next = sshProfiles;
  for (int i = sshProfileSelect; i + 1 < next.count; ++i) next.entries[i] = next.entries[i+1];
  --next.count;
  memset(&next.entries[next.count], 0, sizeof next.entries[0]);
  if (saveSshProfiles(&next)) {
    if (sshProfileSelect > 0 && sshProfileSelect >= sshProfiles.count) --sshProfileSelect;
    csel = connCount + sshProfileSelect;
    setProfileAutoConnect(-1,false); // cleanup only; orphan identity cannot match
    snprintf(mmsg, sizeof mmsg, "SSH profile deleted (host key retained)");
  } else snprintf(mmsg, sizeof mmsg, "Could not delete SSH profile");
}

static void promptSshPassword() {
  wipeSecret(sshAuthPassword, sizeof sshAuthPassword);
  wipeSecret(tbuf, sizeof tbuf);
  if(sshAutoLoginRequested){
    sshAutoLoginRequested=false; // no automatic retry
    SlotRecall id{};id.magic=SLOT_RECALL_MAGIC;id.kind=SLOT_RECALL_SSH;id.port=sshAuthProfile.port;
    strlcpy(id.name,sshAuthProfile.name,sizeof id.name);strlcpy(id.host,sshAuthProfile.host,sizeof id.host);
    LoginRecord q{};
    bool ok=loadLogin(id,q)==1&&!strcmp(q.username,sshAuthProfile.user);
    if(ok)strlcpy(sshAuthPassword,q.password,sizeof sshAuthPassword);
    wipeSecret(&q,sizeof q);
    if(ok){startSshJob(SSH_JOB_AUTH);return;}
  }
  startText(TG_SSH_PASSWORD, "SSH password (masked; manual login):", "", 64, true);
}
static void continueSshLogin(){
  const int pin=readSshPin(sshAuthProfile.host,sshAuthProfile.port,sshAuthExpected);
  if(pin<0){
    sshAutoLoginRequested=false;
    wipeSecret(sshAuthProfile.user,sizeof sshAuthProfile.user);
    mstate=M_CONN;snprintf(mmsg,sizeof mmsg,"Invalid SSH pin - connection refused");
  }else if(pin==0)startSshJob(SSH_JOB_TRUST);
  else promptSshPassword();
}
static void connectSshProfileInSlot(int idx,int requested) {
#if ESP3270_ENABLE_SSH
  if (!sshProfilesValid || idx < 0 || idx >= sshProfiles.count) return;
  // Saved profiles identify servers, not accounts. A free slot can open
  // another login to the very same server/profile; live slots resume via
  // the two session rows rather than this new-login action.
  if(sshJobPending||(sshWorkerBusy&&!sshSessionUsable())){snprintf(mmsg,sizeof mmsg,"Wait for SSH worker");return;}
  const SshProfile& p=sshProfiles.entries[idx];
  int slot=chooseSessionSlot(requested,SLOT_RECALL_SSH,p.name,p.host,p.port);
  if(slot<0){snprintf(mmsg,sizeof mmsg,"No free session slot (maximum two)");return;}
  if(anyPendingTn()){snprintf(mmsg,sizeof mmsg,"Wait for pending 3270 connection to finish");return;}
  TnSlot* existingTls=occupiedTls();
  if(existingTls&&(!existingTls->tlsAlive||!tlsWorkerHandle||!tlsPsramAllocator||tlsLentToSsh)){
    snprintf(mmsg,sizeof mmsg,"TLS + SSH needs live TLS and PSRAM allocator");return;
  }
  if(!allActiveTnInPsram()){snprintf(mmsg,sizeof mmsg,"Multiple sessions require PSRAM screen storage");return;}
  if (WiFi.status() != WL_CONNECTED) { snprintf(mmsg, sizeof mmsg, "Connect WiFi before opening SSH"); return; }
  sshRequestedSlot=slot;
  sshAuthProfile = sshProfiles.entries[idx];
  wipeSecret(sshAuthProfile.user,sizeof sshAuthProfile.user);
  wipeSecret(sshAuthPassword,sizeof sshAuthPassword);
  wipeSecret(sshAuthExpected,sizeof sshAuthExpected);
  wipeSecret(tbuf,sizeof tbuf);
  sshAutoLoginRequested=false;
  SlotRecall id{};LoginRecord q{};
  if(loginIdentity(connCount+idx,id)&&loadLogin(id,q)==1){
    strlcpy(sshAuthProfile.user,q.username,sizeof sshAuthProfile.user);
    sshAutoLoginRequested=true;
  }
  wipeSecret(&q,sizeof q);
  if(sshAutoLoginRequested)continueSshLogin();
  else startText(TG_SSH_USER,"SSH login as (username):","",32,false);
#else
  (void)idx;(void)requested;
  snprintf(mmsg, sizeof mmsg, "SSH disabled at compile time");
#endif
}

static void beginEdit(int idx) {
  if (idx < 0 && connCount >= MAXCONN) {
    snprintf(mmsg, sizeof mmsg, "Connection list is full (max %d) - delete one first", MAXCONN);
    return;
  }
  editIdx = idx;
  pendAuto=idx>=0&&profileAutoConnect(idx);
  if (idx >= 0) {
    strlcpy(pendName, saved[idx].name, sizeof pendName);
    strlcpy(pendHost, saved[idx].host, sizeof pendHost);
    pendPort = saved[idx].port; pendTls = saved[idx].tls;
  } else { pendName[0] = 0; pendHost[0] = 0; pendPort = 3270; pendTls = false; }
  startText(TG_CNAME, "Connection name:", pendName, 20, false);
}

// ---- WiFi connect from the menu ----
static void startConnect() {
  if(sshWorkerBusy||tnActiveCount()){mstate=M_CONN;snprintf(mmsg,sizeof mmsg,"Disconnect all sessions before changing WiFi");return;}
  netStop(); sessionUp = false; sessionWanted = false;
  WiFi.disconnect();
  delay(100);
  configureWifiRadio();
  WiFi.begin(pendSsid, pendPass[0] ? pendPass : nullptr);
  connStart = millis();
  mstate = M_CONNECTING;
}

// ---- open / close ----
static void openMenu() {
  adminClearTransient(); // keep authenticated privileges, not password input
  if(menuMode&&(mstate==M_LOGIN_SETUP||mstate==M_LOGIN_SAVE||
      (mstate==M_TEXT&&ttarget>=TG_LOGIN_USER)))clearLoginEditor();
  if(!menuMode){
    lastForegroundSsh=foregroundSsh;
    int slot=foregroundSsh?sshSlot:int(tnView-tnSlots);
    if(slot>=0&&slot<SESSION_SLOTS)csel=sessionRowSelection(slot);
  }
  if(!saverActive)setSshImmediateDrawing(false);
  foregroundSsh=false;
  menuMode = true; menuDirty = true;
  if(!saverActive)applyFont(true);
  mstate = M_CONN;
  csel=clampConnectionSelection(csel);
  profileFromSettings=false;
}

static void openWifiMenu() {
  setSshImmediateDrawing(false);
  foregroundSsh=false;
  menuMode = true; menuDirty = true;
  applyFont(true);
  wifiFromSettings=false;
  if(adminEnabled){requestSettings(true);return;}
  mstate = M_WIFI; msel = 0;
}
// Preserve the direct first-boot WiFi path; only Settings and W use this
// parent. The existing restriction on changing WiFi with live sessions remains.
static void enterWifiSettings() {
  if(!adminAccessAllowed()){requestSettings(true);return;}
  if(sshWorkerBusy||tnActiveCount()){
    snprintf(mmsg,sizeof mmsg,"Disconnect all sessions before changing WiFi");
    return;
  }
  wifiFromSettings=true;
  settingsSelect=SET_ROW_WIFI;
  csel=connectionProfileCount()+C_MENU_SETTINGS;
  mstate=M_WIFI;msel=0;
}
static void leaveWifiSettings() {
  mstate=wifiFromSettings?M_SETTINGS:M_CONN;
  wifiFromSettings=false;
  if(mstate==M_CONN)adminClearTransient();
}

// ---- Admin Settings gate ----
static bool adminProtectedState() {
  const bool connectionEditor=mstate==M_ADD_TYPE||
    mstate==M_TLS_MODE||mstate==M_TLS_FORGET||mstate==M_SSH_AUTO||
    (mstate==M_TEXT&&(ttarget==TG_CNAME||ttarget==TG_CHOST||ttarget==TG_CPORT||
      ttarget==TG_SSH_NAME||ttarget==TG_SSH_PROFILE_HOST||ttarget==TG_SSH_PROFILE_PORT));
  return mstate==M_SETTINGS||mstate==M_SAVER||mstate==M_WIFI||mstate==M_BACKUP||
    mstate==M_SCAN||mstate==M_SCANNING||mstate==M_CONNECTING||
    mstate==M_DELETE_PICK||mstate==M_DELCONF||mstate==M_SSH_DELETE||connectionEditor||
    (mstate==M_TEXT&&(ttarget==TG_PASS||ttarget==TG_SSID||ttarget==TG_SAVER_TEXT));
}
static void adminToManager() {
  adminClearTransient();wifiFromSettings=false;profileFromSettings=false;mstate=M_CONN;menuDirty=true;
}
static void profileEditorReturn(){
  if(profileFromSettings){
    profileFromSettings=false;
    csel=connectionProfileCount()+C_MENU_SETTINGS;
    if(adminAccessAllowed()){mstate=M_SETTINGS;menuDirty=true;}
    else adminToManager();
  }else mstate=M_CONN;
}
static void adminToSettings() {
  const bool saver=passwordForSaver;
  adminClearEditor();
  if(!adminAccessAllowed()){adminToManager();return;}
  mstate=saver?M_SAVER:M_SETTINGS;menuDirty=true;
}
static void adminFinishEntry(bool directWifi) {
  csel=connectionProfileCount()+C_MENU_SETTINGS;
  settingsSelect=SET_ROW_ADD;mstate=M_SETTINGS;menuDirty=true;
  if(directWifi)enterWifiSettings();
}
static void requestSettings(bool directWifi) {
  if(directWifi&&(sshWorkerBusy||tnActiveCount())){
    snprintf(mmsg,sizeof mmsg,"Disconnect all sessions before changing WiFi");
    return;
  }
  adminClearTransient();profileFromSettings=false;passwordForSaver=false;passwordMsg[0]=0;
  csel=connectionProfileCount()+C_MENU_SETTINGS;
  if(adminAccessAllowed()){adminFinishEntry(directWifi);return;}
  adminLock();
  adminDirectWifi=directWifi;adminPhase=ADMIN_UNLOCK;
  mstate=M_ADMIN;menuDirty=true;
  if(!adminRecordValid)snprintf(passwordMsg,sizeof passwordMsg,"Admin record invalid; erase flash and reflash to recover");
}
static void adminGuard() {
  if(saverActive)return; // physical keyboard/display is owned by saver
  if(!adminAccessAllowed()&&menuMode&&(mstate==M_LOGIN_SETUP||mstate==M_LOGIN_SAVE||
      mstate==M_SSH_FORGET||(mstate==M_TEXT&&ttarget>=TG_LOGIN_USER))){
    clearLoginEditor();adminToManager();return;
  }
  if(!menuMode||(!adminProtectedState()&&mstate!=M_ADMIN)){
    adminClearTransient();profileFromSettings=false;return;
  }
  if(!adminAccessAllowed()){
    if(adminProtectedState())requestSettings(false);
    else if(adminPhase!=ADMIN_UNLOCK||passwordForSaver)adminToManager();
  }
}
// Reset Security deliberately revokes only local authorization. No NVS
// erase, host disconnect, password change or credential reset occurs here.
static void resetAdminSecurity() {
  if(!resetSecurityAvailable())return;
  adminLock();
  adminToManager();
  adminGuard(); // reject any stale protected editor
  csel=connectionProfileCount()+C_MENU_SETTINGS; // Reset Security row is now gone
  snprintf(mmsg,sizeof mmsg,"Security locked; enter Settings password to unlock");
}
static void adminOpenOptions(bool saver) {
  if(!adminAccessAllowed()){requestSettings(false);return;}
  adminClearEditor();adminSelect=0;passwordForSaver=saver;passwordMsg[0]=0;
  adminPhase=passwordEnabled()?ADMIN_OPTIONS:ADMIN_NEW;
  mstate=M_ADMIN;menuDirty=true;
}
static bool adminRetryBlocked() {
  uint32_t& until=passwordRetry();
  if(!until)return false;
  if((int32_t)(millis()-until)<0)return true;
  until=0;return false;
}
static void adminCancel() {
  if(saverPrompt)return; // no bypass by Esc, Alt+Tab, or menu hotkey
  if(adminPhase==ADMIN_UNLOCK)adminToManager();
  else adminToSettings();
}
static void adminSubmit() {
  if(adminWorking||adminPhase==ADMIN_OPTIONS)return;
  if(adminRetryBlocked()){adminClearInput();snprintf(passwordMsg,sizeof passwordMsg,"Wait before trying again");return;}
  if(adminInputLen<ADMIN_MIN_LENGTH){
    adminClearInput();snprintf(passwordMsg,sizeof passwordMsg,"Password must be 8 to 64 characters");return;
  }
  if(adminPhase==ADMIN_NEW){
    if(!adminAccessAllowed()){adminToManager();return;}
    adminCandidate={};adminCandidate.magic=ADMIN_MAGIC;adminCandidate.rounds=ADMIN_ROUNDS;
    esp_fill_random(adminCandidate.salt,sizeof adminCandidate.salt);
  }
  const bool writing=adminPhase==ADMIN_NEW||adminPhase==ADMIN_REPEAT;
  if(!writing&&!passwordValid()){
    adminClearInput();snprintf(passwordMsg,sizeof passwordMsg,"Password record invalid; erase flash and reflash to recover");return;
  }
  const AdminRecord& record=writing?adminCandidate:passwordStored();
  // Both older admin and older saver verifiers must be checked before upgrade.
  // Retain the entered password only for this one successful unlock migration.
  passwordStartedAt=millis();
  if(adminPhase==ADMIN_UNLOCK&&record.rounds!=ADMIN_ROUNDS){
    adminLegacyLen=adminInputLen;
    memcpy(adminLegacyInput,adminInput,adminInputLen+1);
  }
  const bool fast=record.rounds==ADMIN_ROUNDS;
  if(!adminBeginKdf(record.salt,record.rounds)){
    wipeSecret(adminLegacyInput,sizeof adminLegacyInput);adminLegacyLen=0;
    snprintf(passwordMsg,sizeof passwordMsg,"Not enough memory or crypto unavailable; try again");
  }
  menuDirty=true;saverPromptDirty=true;
  // Start the short check immediately on Enter. If the slice budget is
  // reached, the ordinary main-loop service continues it without blocking.
  if(fast&&adminWorking)adminTick();
}
static void adminKey(const fabgl::VirtualKeyItem& k,bool enter,bool hot) {
  if(k.vk==VK_ESCAPE||hot){
    if(saverPrompt){if(!adminWorking){adminClearInput();passwordMsg[0]=0;}}
    else adminCancel();
    return;
  }
  if(adminWorking)return;
  if(adminPhase==ADMIN_OPTIONS){
    if(k.vk==VK_UP)adminSelect=(adminSelect+2)%3;
    else if(k.vk==VK_DOWN)adminSelect=(adminSelect+1)%3;
    else if(enter){
      if(adminSelect==2)adminToSettings();
      else {adminClearInput();adminPhase=adminSelect==0?ADMIN_VERIFY_OFF:ADMIN_VERIFY_CHANGE;}
    }
    return;
  }
  if(enter){
    saverBlockedKey=int(k.vk);saverBlockedAt=millis();
    adminSubmit();return;
  }
  if(k.vk==VK_BACKSPACE){if(adminInputLen)adminInput[--adminInputLen]=0;return;}
  if(!k.CTRL&&!KALT(k)&&k.ASCII>=0x20&&k.ASCII<0x7f&&adminInputLen<ADMIN_MAX_LENGTH){
    adminInput[adminInputLen++]=k.ASCII;adminInput[adminInputLen]=0;
  }
}
static void adminStoreFailure() {
  passwordLoad(passwordForSaver);adminLock();adminToManager();
  snprintf(mmsg,sizeof mmsg,"Password storage not confirmed; review lock status");
}
static void adminCompleteUnlock(bool migrationOk) {
  // Timing only; never log any password, salt or verifier.
  ESP3270_LOGF("Local %s password unlock: %lu ms%s\n",passwordForSaver?"saver":"admin",
               (unsigned long)(millis()-passwordStartedAt),migrationOk?"":" (upgrade not saved)");
  if(saverPrompt){
    saverRetryUntil=0;adminClearEditor();saverRestore();return;
  }
  if(passwordForSaver||!adminRecordValid){adminLock();adminToManager();return;}
  adminUnlocked=true;adminRetryUntil=0;adminClearEditor();
  adminFinishEntry(adminDirectWifi);
  snprintf(mmsg,sizeof mmsg,migrationOk?"Administrator unlocked; Reset Security will relock":
    "Administrator unlocked; password speed upgrade not saved");
}
static void adminTick() {
  if(!adminWorking||(!(saverActive&&saverPrompt)&&(!menuMode||mstate!=M_ADMIN)))return;
  const int rc=adminKdfSlice();
  if(rc==0){
    if((uint32_t)(millis()-adminRedrawAt)>=200U){adminRedrawAt=millis();menuDirty=true;saverPromptDirty=true;}
    return;
  }
  menuDirty=true;saverPromptDirty=true;
  if(adminMigrating){
    if(rc<0){adminCompleteUnlock(false);return;}
    memcpy(adminCandidate.verifier,adminDigest,sizeof adminDigest);
    adminStopWork();
    // The old verifier was already authenticated. A failed optional
    // migration must not leave a saver prompt stuck or disable protection.
    const bool saved=adminWriteRecord(passwordForSaver,true,&adminCandidate);
    adminCompleteUnlock(saved);return;
  }
  if(rc<0){
    adminStopWork();wipeSecret(adminLegacyInput,sizeof adminLegacyInput);adminLegacyLen=0;
    snprintf(passwordMsg,sizeof passwordMsg,"Password processing failed; try again");return;
  }
  if(adminPhase==ADMIN_NEW){
    memcpy(adminCandidate.verifier,adminDigest,sizeof adminDigest);
    adminStopWork();adminPhase=ADMIN_REPEAT;
    snprintf(passwordMsg,sizeof passwordMsg,"Enter the same new password again");
    return;
  }
  const bool same=adminEqual(adminDigest,adminPhase==ADMIN_REPEAT?adminCandidate.verifier:passwordStored().verifier,sizeof adminDigest);
  adminStopWork();
  if(!same){
    wipeSecret(adminLegacyInput,sizeof adminLegacyInput);adminLegacyLen=0;
    if(adminPhase==ADMIN_REPEAT){
      wipeSecret(&adminCandidate,sizeof adminCandidate);adminPhase=ADMIN_NEW;
      snprintf(passwordMsg,sizeof passwordMsg,"Passwords differ; start again");
    }else{
      passwordRetry()=millis()+3000U;
      snprintf(passwordMsg,sizeof passwordMsg,"Incorrect password. Wait 3 seconds before retrying");
    }
    return;
  }
  if(adminPhase==ADMIN_REPEAT){
    if(!adminWriteRecord(passwordForSaver,true,&adminCandidate)){adminStoreFailure();return;}
    if(!passwordForSaver)adminUnlocked=true;
    adminToSettings();
    snprintf(mmsg,sizeof mmsg,"%s password ON",passwordForSaver?"Screen saver":"Admin");
  }else if(adminPhase==ADMIN_UNLOCK){
    if(adminLegacyLen){
      adminCandidate={};adminCandidate.magic=ADMIN_MAGIC;adminCandidate.rounds=ADMIN_ROUNDS;
      esp_fill_random(adminCandidate.salt,sizeof adminCandidate.salt);
      adminInputLen=adminLegacyLen;memcpy(adminInput,adminLegacyInput,adminLegacyLen+1);
      wipeSecret(adminLegacyInput,sizeof adminLegacyInput);adminLegacyLen=0;
      adminMigrating=true;
      snprintf(passwordMsg,sizeof passwordMsg,"Upgrading password verifier (one time)");
      if(!adminBeginKdf(adminCandidate.salt,adminCandidate.rounds))adminCompleteUnlock(false);
      return;
    }
    adminCompleteUnlock(true);
  }else if(adminPhase==ADMIN_VERIFY_OFF){
    if(!adminWriteRecord(passwordForSaver,false,nullptr)){adminStoreFailure();return;}
    if(!passwordForSaver)adminUnlocked=false;
    adminToSettings();
    snprintf(mmsg,sizeof mmsg,"%s password OFF",passwordForSaver?"Screen saver":"Admin");
  }else if(adminPhase==ADMIN_VERIFY_CHANGE){
    passwordRetry()=0;adminPhase=ADMIN_NEW;
    snprintf(passwordMsg,sizeof passwordMsg,"Enter a new password");
  }
}

static void show3270Session() {
  if(!tnOccupied(tnIndex())||!chb)return;
  tnView=tn;
  flushSettings();
  if(sshWorkerBusy||tnActiveCount()>1)ensureDualPaintCache();
  setSshImmediateDrawing(false);
  foregroundSsh=false;lastForegroundSsh=false;
  menuMode = false;
  mmsg[0] = 0;
  if(saverActive)return;
  layoutFonts(); // the selected slot may have a different model/row count
  applyFont(false);
  canvas.setBrushColor(Color::Black); canvas.clear();
  invalidateRows();
  cursorOn = true;
  markAll();
}
static void resumeSlot(int slot){
  if(!slotLive(slot))return;
  if(sshSlotUsable(slot)){sshSlot=slot;showSshSession();return;}
  tn=&tnSlots[slot];show3270Session();
}
static void closeMenu(){
  if(lastForegroundSsh&&sshSlotUsable(sshSlot)){showSshSession();return;}
  if(tnOccupied(int(tnView-tnSlots))){tn=tnView;show3270Session();return;}
  for(int i=0;i<SESSION_SLOTS;i++)if(slotLive(i)){resumeSlot(i);return;}
}
static void cycleSessions(){
  int from=(foregroundSsh|| (menuMode&&lastForegroundSsh))?sshSlot:int(tnView-tnSlots);
  for(int i=1;i<=SESSION_SLOTS;i++){
    int slot=(from+i+SESSION_SLOTS)%SESSION_SLOTS;
    if(slotLive(slot)){
      if(menuMode||slot!=from)resumeSlot(slot);
      return;
    }
  }
}
// Alt+Tab is the only direct session-switch shortcut.
static bool routeSessionKey(const VirtualKeyItem& k){
  if(menuMode&&mstate!=M_CONN)return false;
  if(menuMode&&sshWorkerBusy&&!sshSessionUsable())return false;
  if(KALT(k)&&k.vk==VK_TAB){cycleSessions();return true;}
  // Retired session shortcuts are ignored, not sent to a remote host.
  // Unmodified F1..F12 and the Alt+1/2/3 PA keys remain unchanged.
  if(KALT(k)&&((k.vk>=VK_F1&&k.vk<=VK_F3)||k.vk==VK_F10||k.vk==VK_F11))return true;
  if(!menuMode&&foregroundSsh){
    if((KALT(k)&&k.vk==VK_F12)||(k.CTRL&&KALT(k)&&k.vk==VK_W)){
      openMenu();
    }else if(sshSlotUsable(sshSlot))sshTerminalKey(k);
    return true;
  }
  return false;
}

// Extra plain TCP sockets do not need another crypto task or internal
// screen/record buffers. v4.0.1 used a 12 KiB/4 KiB entry gate even when
// the TLS+SSH pair was already stable with substantially less free RAM.
// Keep the conservative entry and post-connect reserves. Once established,
// tolerate transient packet/driver allocations; sustained shortage or a
// critical reserve still releases the newest extra TCP, not TLS or SSH.
// Never change the TLS/SSH task stack sizes or their own runtime guards.
constexpr unsigned EXTRA_TCP_SCRATCH=1460U; // TCP-sized read to release pbufs
static uint8_t* extraTcpScratch=nullptr; // main-loop only, PSRAM only
static bool extraTcpPressure=false;
static bool ensureExtraTcpScratch(){
  if(extraTcpScratch)return true;
  extraTcpScratch=(uint8_t*)heap_caps_malloc(EXTRA_TCP_SCRATCH,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
  return extraTcpScratch!=nullptr;
}
constexpr unsigned EXTRA_TCP_ENTRY_FREE=6144U;
constexpr unsigned EXTRA_TCP_ENTRY_BLOCK=2560U;
constexpr unsigned EXTRA_TCP_KEEP_FREE=4096U;
constexpr unsigned EXTRA_TCP_KEEP_BLOCK=2048U;
constexpr unsigned EXTRA_TCP_LIVE_FREE=3072U;
constexpr unsigned EXTRA_TCP_LIVE_BLOCK=1536U;
constexpr unsigned EXTRA_TCP_CRITICAL_FREE=2048U;
constexpr unsigned EXTRA_TCP_CRITICAL_BLOCK=1024U;
constexpr unsigned EXTRA_TCP_HARD_BLOCK=768U;
constexpr uint32_t EXTRA_TCP_LOW_GRACE_MS=3000U;
constexpr uint32_t EXTRA_TCP_CRITICAL_GRACE_MS=150U;
constexpr uint32_t EXTRA_TCP_SAMPLE_MS=200U;
constexpr uint32_t EXTRA_TCP_PRESSURE_SAMPLE_MS=50U;
enum { TCP_RESERVE_OK, TCP_RESERVE_LOW, TCP_RESERVE_RECOVERED,
       TCP_RESERVE_SUSTAINED, TCP_RESERVE_CRITICAL, TCP_RESERVE_FRAGMENTED };
struct TcpReserveWatch {
  bool low=false,fragmented=false;
  uint32_t lowSince=0,fragmentedSince=0;
  unsigned lowSamples=0;
  void reset(){low=fragmented=false;lowSince=fragmentedSince=0;lowSamples=0;}
  int sample(uint32_t now,unsigned freeBytes,unsigned largest){
    // Total free RAM is still an immediate emergency below 2 KiB. A severely
    // fragmented heap (<768 contiguous bytes) is also never given a grace.
    if(freeBytes<EXTRA_TCP_CRITICAL_FREE||largest<EXTRA_TCP_HARD_BLOCK)
      return TCP_RESERVE_CRITICAL;
    if(freeBytes>=EXTRA_TCP_LIVE_FREE&&largest>=EXTRA_TCP_LIVE_BLOCK){
      bool recovered=low||fragmented;reset();
      return recovered?TCP_RESERVE_RECOVERED:TCP_RESERVE_OK;
    }
    // Count all low samples so repeated fragmentation spikes cannot
    // indefinitely restart the original sustained-low timer.
    bool first=!low;
    if(first){low=true;lowSince=now;lowSamples=1;}
    else if(lowSamples<4)lowSamples++;
    if(lowSamples>=4&&(uint32_t)(now-lowSince)>=EXTRA_TCP_LOW_GRACE_MS)
      return TCP_RESERVE_SUSTAINED;
    if(largest<EXTRA_TCP_CRITICAL_BLOCK){
      if(!fragmented){
        fragmented=true;fragmentedSince=now;return TCP_RESERVE_FRAGMENTED;
      }
      if((uint32_t)(now-fragmentedSince)>=EXTRA_TCP_CRITICAL_GRACE_MS)
        return TCP_RESERVE_CRITICAL;
    }else fragmented=false;
    return first?TCP_RESERVE_LOW:TCP_RESERVE_OK;
  }
};
static void slotHeap(unsigned& freeBytes,unsigned& largest){
  freeBytes=(unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
  largest=(unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
}
static bool slotHeapAdmission(bool extraTcp,bool secure){
  unsigned f=0,b=0;slotHeap(f,b);
  const bool reverseTls=secure&&canStartTlsWithSsh();
  const bool secondTls=secure&&!reverseTls&&anyTlsAlive();
  const unsigned needF=reverseTls?SSH_FIRST_TLS_ENTRY_FREE:extraTcp?EXTRA_TCP_ENTRY_FREE:secondTls?DUAL_TLS_ENTRY_FREE:10000U;
  const unsigned needB=reverseTls?SSH_FIRST_TLS_ENTRY_BLOCK:extraTcp?EXTRA_TCP_ENTRY_BLOCK:secondTls?DUAL_TLS_ENTRY_BLOCK:4096U;
  // Reclaim unused allocations without touching occupied sockets, active
  // records, or TLS/SSH task stacks. Allow brief WiFi/lwIP allocation
  // bursts to settle, continuing to drain SSH data while waiting.
  if((extraTcp||reverseTls)&&(f<needF||b<needB)){
    if(reverseTls)ESP3270_LOGF("TLS+SSH RAM recovery: initial free=%u block=%u\n",f,b);
    releaseInactiveTnSlots();
    const unsigned attempts=reverseTls?SSH_TLS_PREFLIGHT_WAIT_MS/25U:6U;
    for(unsigned attempt=0;attempt<attempts;attempt++){
      slotHeap(f,b);
      if(f>=needF&&b>=needB)break;
      if(sshSessionUsable())serviceSshTerminal(false);
      delay(25);
    }
    slotHeap(f,b);
  }
  ESP3270_LOGF("Slot preflight: %s%s internal=%u/%u largest=%u/%u (actual/required)\n",
    secure?"TLS":"TCP",(extraTcp||reverseTls)?"+SSH":secondTls?"+TLS":"",f,needF,b,needB);
  if(f>=needF&&b>=needB)return true;
  snprintf(mmsg,sizeof mmsg,"Slot RAM low: free %u/%u, block %u/%u",f,needF,b,needB);
  return false;
}
static void connectToSlot(int idx,int requested) {
  if (!cfgSsid[0]) {
    snprintf(mmsg, sizeof mmsg, "Set up WiFi first");
    wifiFromSettings=false;
    if(adminEnabled)requestSettings(true);
    else {mstate=M_WIFI;msel=0;}
    return;
  }
  if (idx < 0 || idx >= connCount) return;
  const SavedConn& p=saved[idx];
  // Selecting a saved profile requests a NEW session. A matching live
  // connection does not monopolize the endpoint; numbered slot rows resume.
  // chooseSessionSlot still enforces the two-slot limit, including pending
  // connects, and retains the normal heap/pin/transport checks.
  TnSlot* existingTls=occupiedTls();
  if(p.tls&&existingTls){
    if(!existingTls->up||!existingTls->tlsAlive){snprintf(mmsg,sizeof mmsg,"Wait for first TLS connection");return;}
    if(!havePsram||!tlsPsramAllocator){snprintf(mmsg,sizeof mmsg,"Two TLS sessions need PSRAM TLS allocator");return;}
  }
  if(p.tls&&(sshWorkerBusy||tlsLentToSsh)&&!canStartTlsWithSsh()){
    snprintf(mmsg,sizeof mmsg,"TLS + SSH needs shared worker, PSRAM and idle TLS socket");return;
  }
  if(sshWorkerBusy&&!sshSessionUsable()){snprintf(mmsg,sizeof mmsg,"Wait for SSH worker to finish");return;}
  int slot=chooseSessionSlot(requested,p.tls?SLOT_RECALL_TLS:SLOT_RECALL_TCP,p.name,p.host,p.port);
  if(slot<0){snprintf(mmsg,sizeof mmsg,"No free session slot (maximum two)");return;}
  const bool extraTcp=!p.tls&&sshSessionUsable();
  const bool multi=tnActiveCount()>0||sshSessionUsable();
  if(multi&&(!havePsram||!allActiveTnInPsram())){
    snprintf(mmsg,sizeof mmsg,"Additional sessions require PSRAM screen storage");return;
  }
  if(multi&&!slotHeapAdmission(extraTcp,p.tls))return;
  if(extraTcp&&!ensureExtraTcpScratch()){
    snprintf(mmsg,sizeof mmsg,"Cannot allocate PSRAM TCP receive scratch");return;
  }
  // Before claiming a new slot, provision its external screen. The existing
  // front session is left intact on allocation or flash-save failure.
  TnSlot* old=tn;
  tn=&tnSlots[slot];
  if(!ensureSlotScreen(multi)){
    tn=old;snprintf(mmsg,sizeof mmsg,"Cannot allocate screen for new session");return;
  }
  if(multi){
    uint8_t* p=(uint8_t*)heap_caps_realloc(rec,REC_MAX,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
    if(!p){tn=old;snprintf(mmsg,sizeof mmsg,"Cannot allocate PSRAM receive buffer");return;}
    rec=p;recCapacity=REC_MAX;
  }
  ESP3270_LOGF("Host selection: index=%d TLS=%d VGA=%dx%d\n",
    idx, (int)saved[idx].tls, display.getViewPortWidth(), display.getViewPortHeight());
  if (prefs.getChar("last", -1) != idx) {
    bool savedLast = prefs.putChar("last", (int8_t)idx) != 0;
    if (!savedLast || prefs.getChar("last", -1) != idx) {
      snprintf(mmsg, sizeof mmsg, "Could not save selected host - retry");
      tn=old;openMenu();
      return;
    }
  }
  lastConn = idx;
  // Free slot has no live transport. Reset only its own protocol state.
  cancelTnLogin();
  client=&plainClient;plainClient.stop();sessionUp=false;
  tn->addedWithSsh=extraTcp;
  tn->lastCloseCause=TN_CLOSE_NONE;tn->lastBackgroundPoll=0;
  recLen=0;recOverflow=recAllocationFailed=false;
  oiaMsg[0]=0;flashOn=false;netProbed=false;
  strlcpy(cfgHost, saved[idx].host, sizeof cfgHost);
  cfgPort = saved[idx].port; cfgTls = saved[idx].tls;
  tlsSocketAlive=false;tlsPollingIdle=false;tlsEmptyPollAt=0;
  strlcpy(curConnName, saved[idx].name, sizeof curConnName);
  sessionWanted = true;
  netLastTry = 0; wifiRetryMs = 15000;
  char msg[120];
  snprintf(msg, sizeof msg, "Connecting %s to %s (%s:%u)...", cfgTls ? "TLS" : "TCP", curConnName, cfgHost, (unsigned)cfgPort);
  setScreenRows(cfgRows);
  clearBuffer(); cur = 0; kbLocked = true; insertMode = false;
  putText(0, 0, msg);
  show3270Session();
}

static void connectTo(int idx){connectToSlot(idx,-1);}

static void disconnectSlot(int slot){
  if(!slotLive(slot))return;
  if(sshSlotUsable(slot)){tnSlots[slot].lastCloseCause=TN_CLOSE_USER;requestSshDisconnect(slot);return;}
  TnContextScope preserve(&tnSlots[slot]);
  tn->lastCloseCause=TN_CLOSE_USER;
  netStop();sessionUp=false;sessionWanted=false;
  kbLocked=true;setStatus("OFFLINE");
  snprintf(mmsg,sizeof mmsg,"Session %d disconnected",slot+1);
  menuDirty=true;sshStatusDirty=true;markAllSlotOia();
}

// Common editor/selection entry points for both stored profile types.
static void beginAddConnection() {
  if(!adminAccessAllowed()){requestSettings(false);return;}
  profileFromSettings=true;
  addTypeSelect = 0;
  mstate = M_ADD_TYPE;
}
static bool sshAddAvailable() {
  return ESP3270_ENABLE_SSH && sshProfilesValid && sshProfiles.count < MAX_SSH_PROFILES;
}
static void editConnectionSelection(int index) {
  if(!profileShortcutsAllowed(index))return;
  if (index >= 0 && index < connCount) beginEdit(index);
  else if (isSshSelection(index)) beginSshProfileEdit(index - connCount);
}
static void deleteConnectionSelection(int index) {
  if(!profileFromSettings||(!adminAccessAllowed()))return;
  if(index >= 0 && index < connCount){delIdx=index;mstate=M_DELCONF;}
  else if(isSshSelection(index)){sshProfileSelect=index-connCount;mstate=M_SSH_DELETE;}
}
static void connectConnectionSelection(int index) {
  if(index >= 0 && index < connCount) connectTo(index);
  else if(isSshSelection(index)){
    sshProfileSelect=index-connCount;connectSshProfileInSlot(sshProfileSelect,-1);
  }
}

// A single startup plan is armed on a clean boot. It waits for WiFi and
// starts no more than two enabled profiles in list order, one at a time.
// TLS/SSH pin verification remains enforced; Auto-login is independent.
// On failure/cancellation or manual terminal use, stop the remaining plan.
static int startupPlan[SESSION_SLOTS]={},startupCount=0,startupNext=0,startupBefore=0;
static bool startupWaiting=false;
static void cancelStartupPlan(){
  startupCount=startupNext=0;startupWaiting=false;
}
static int startupLiveCount(){
  int n=sshOnlineCount();for(int i=0;i<SESSION_SLOTS;i++)if(tnSlots[i].up)++n;
  return n;
}
static void armStartupPlan(){
  cancelStartupPlan();
  for(int i=0;i<connectionProfileCount()&&startupCount<SESSION_SLOTS;i++){
    if(!ESP3270_ENABLE_SSH&&isSshSelection(i))continue;
    SlotRecall q{};
    if(profileAutoConnect(i)&&startupIdentity(i,q)&&startupProfileIndex(q)==i)
      startupPlan[startupCount++]=i;
  }
  if(startupCount)snprintf(mmsg,sizeof mmsg,"Auto-connect waiting for WiFi (any key cancels)");
}
static void serviceStartupPlan(){
  if(!startupCount||saverActive)return;
  if(startupWaiting){
    if(anyPendingTn()||sshJobPending||(sshWorkerBusy&&!sshSessionUsable())||
       (menuMode&&mstate!=M_CONN))return;
    // A refused or cancelled login must not trigger more startup attempts.
    if(startupLiveCount()<=startupBefore){cancelStartupPlan();return;}
    startupWaiting=false;
  }
  if(startupNext>=startupCount){cancelStartupPlan();return;}
  if(WiFi.status()!=WL_CONNECTED||anyPendingTn()||sshJobPending||
     (menuMode&&mstate!=M_CONN))return;
  int idx=startupPlan[startupNext++];
  if(!profileAutoConnect(idx)){cancelStartupPlan();return;}
  startupBefore=startupLiveCount();
  if(!menuMode)openMenu(); // SSH password/trust dialogs need the menu surface
  mmsg[0]=0;menuDirty=true;
  startupWaiting=true;
  connectConnectionSelection(idx);
}

// Reconnect by saved endpoint identity, not a profile's old list index.
static void reconnectSlot(int slot){
  if(!sessionSlotFree(slot)){snprintf(mmsg,sizeof mmsg,"Session %d still closing or busy",slot+1);return;}
  int index=slotRecallProfile(slot);
  if(index<0){
    if(validSlotRecall(slot))snprintf(mmsg,sizeof mmsg,"Last profile edited/deleted - select saved connection");
    else snprintf(mmsg,sizeof mmsg,"Session %d is empty - select saved connection",slot+1);
    return;
  }
  if(index<connCount)connectToSlot(index,slot);
  else{
    sshProfileSelect=index-connCount;
    connectSshProfileInSlot(sshProfileSelect,slot);
  }
}

// Automatic recovery is a UI/slot scheduling operation only. All connections
// still use the existing admission limits, fresh negotiation and pin checks.
static void serviceRecovery(){
  if(!cfgAutoRecover)return;
  if(!recoveryMask&&recoveryWaiting<0&&!recoverySuppressed)return;
  const uint32_t now=millis();
  if(WiFi.status()!=WL_CONNECTED){recoveryOnlineAt=0;return;}
  recoverySuppressed=false;
  if(recoveryWaiting>=0){
    const int i=recoveryWaiting;
    if(tnSlots[i].up&&tnSlots[i].loginPhase)return;
    if(!slotLive(i)&&(tnOccupied(i)||sshSlotReserved(i)||sshJobPending||
       (menuMode&&mstate==M_TEXT&&(ttarget==TG_SSH_USER||ttarget==TG_SSH_PASSWORD))))return;
    // Attempt has finished, successfully or not. Never loop on rejected
    // logins, TLS pin mismatch, insufficient RAM, or host failure.
    recoveryWaiting=-1;recoveryOnlineAt=now;
    if(!recoveryMask){recoveryLaunched=false;return;}
  }
  if(!recoveryMask||saverActive||startupCount||sshJobPending||anyPendingTn()||
     (sshWorkerBusy&&!sshSessionUsable())||(menuMode&&mstate!=M_CONN)||
     (!menuMode&&!recoveryLaunched))return;
  if(!recoveryOnlineAt){recoveryOnlineAt=now?now:1;return;}
  if((uint32_t)(now-recoveryOnlineAt)<3000U)return;
  for(int i=0;i<SESSION_SLOTS;i++)if(recoveryQueued(i)){
    if(slotLive(i)){recoveryMask&=uint8_t(~(1U<<i));menuDirty=true;continue;}
    if(!sessionSlotFree(i))continue;
    recoveryMask&=uint8_t(~(1U<<i));menuDirty=true;
    if(slotRecallProfile(i)<0)continue;
    if(!menuMode)openMenu();
    recoveryWaiting=i;recoveryLaunched=true;recoveryOnlineAt=now;
    snprintf(mmsg,sizeof mmsg,"Recovering session %d after WiFi outage",i+1);
    ESP3270_LOGF("WiFi recovery: opening slot %d once\n",i+1);
    reconnectSlot(i);
    return;
  }
}

// ---- idle screen saver (main/UI task only) ----
// Small procedural animations: no extra framebuffer, task or dynamic allocation.
// Moving text and clock share the same bounded animation and ROM glyphs.
constexpr int SAVER_RAIN_COLS=40,SAVER_RAIN_ROW_H=16;
struct SaverRainColumn { int8_t head; uint8_t length; };
static SaverRainColumn saverRain[SAVER_RAIN_COLS];
static uint8_t saverRainNext=0;
static uint32_t saverNextFrame=0,saverRandomState=0x7ac12f39U;
static int saverTextX=0,saverTextY=0,saverTextDX=2,saverTextDY=1;
static int saverTextW=0,saverTextH=0,saverTextScale=2;
constexpr uint32_t SAVER_MOVING_FRAME_MS=90U; // 2px horizontal and 1px vertical per frame

static uint32_t saverRandom() {
  uint32_t x=saverRandomState;
  x^=x<<13;x^=x>>17;x^=x<<5;
  saverRandomState=x?x:0x7ac12f39U;
  return saverRandomState;
}
static void saverRainReset(int column) {
  saverRain[column].head=-int8_t(1+saverRandom()%24U);
  saverRain[column].length=uint8_t(6+saverRandom()%14U);
}
static void saverDrawText(const char* text) {
  // Draw horizontal runs from the existing 8x16 glyphs, combining equal
  // adjacent rows to reduce primitive calls. No raw VGA memory writes.
  const int scale=saverTextScale;
  canvas.setBrushColor(Color::BrightCyan);
  for(int i=0;text[i];i++){
    const uint8_t* glyph=ibm3483_16+uint8_t(text[i])*16;
    const int x=saverTextX+i*8*scale;
    for(int row=0;row<16;){
      const uint8_t bits=glyph[row];
      int end=row+1;
      while(end<16&&glyph[end]==bits)++end;
      if(bits){
        for(int col=0;col<8;){
          if(!(bits&(0x80U>>col))){++col;continue;}
          const int first=col;
          do{++col;}while(col<8&&(bits&(0x80U>>col)));
          canvas.fillRectangle(x+first*scale,saverTextY+row*scale,
                               x+col*scale-1,saverTextY+end*scale-1);
        }
      }
      row=end;
    }
  }
}
// Text and clock use the same diagonal motion at the same frame rate.
// Clock letters retain the larger scale when space permits. No dynamic
// allocation, raw framebuffer access or changes to the host session.
static void saverMovingFrame(const char* text,int maxScale,bool initial){
  const int w=canvas.getWidth(),h=canvas.getHeight();
  const int baseW=int(strlen(text))*8;
  const int scale=baseW>0?min(maxScale,min(w/baseW,h/16)):0;
  if(scale<1)return;
  const int width=baseW*scale,height=16*scale;
  const int maxX=w-width,maxY=h-height;
  const bool reset=initial||saverTextW!=width||saverTextH!=height||
    saverTextScale!=scale||saverTextX>maxX||saverTextY>maxY;
  if(!initial&&saverTextW>0&&saverTextH>0&&saverTextX<w&&saverTextY<h){
    canvas.setBrushColor(Color::Black);
    canvas.fillRectangle(saverTextX,saverTextY,
      min(w-1,saverTextX+saverTextW-1),min(h-1,saverTextY+saverTextH-1));
  }
  if(reset){
    saverTextW=width;saverTextH=height;saverTextScale=scale;
    saverTextX=maxX/2;saverTextY=maxY/2;
    saverTextDX=2;saverTextDY=1;
  }else{
    int x=saverTextX+saverTextDX,y=saverTextY+saverTextDY;
    if(x<0||x>maxX){saverTextDX=-saverTextDX;x=x<0?0:maxX;}
    if(y<0||y>maxY){saverTextDY=-saverTextDY;y=y<0?0:maxY;}
    saverTextX=x;saverTextY=y;
  }
  saverDrawText(text);
  renderPen=renderBrush=-1;
}
static bool saverMayStart(bool preview) {
  if(startupCount||sshJobPending||anyPendingTn()||(sshWorkerBusy&&!sshSessionUsable()))return false;
  for(int i=0;i<SESSION_SLOTS;i++)
    if(tnOccupied(i)&&tnSlots[i].loginPhase)return false;
  if(menuMode)
    return preview?mstate==M_SAVER:(mstate==M_CONN||mstate==M_WIFI||mstate==M_SAVER||mstate==M_SETTINGS||
                                  mstate==M_SYSTEM_INFO||mstate==M_HELP);
  return foregroundSsh?sshSlotUsable(sshSlot):(tnView&&tnView->up);
}
static void saverStart() {
  // The screen saver owns only display/keyboard access. It neither revokes
  // nor grants administrator authorization and need not change the menu.
  adminClearEditor();passwordForSaver=false;saverPrompt=false;saverPromptDirty=false;
  saverActive=true;menuSurfaceValid=false;
  // As for interactive SSH, render on the main task; no animation work on
  // the WiFi/crypto worker. Old menu primitives are not submitted again.
  setSshImmediateDrawing(true);
  canvas.setBrushColor(Color::Black);canvas.clear();
  renderPen=renderBrush=-1;
  saverRandomState^=micros();if(!saverRandomState)saverRandomState=0x7ac12f39U;
  saverNextFrame=millis();
  if(cfgSaverStyle==SAVER_TEXT||cfgSaverStyle==SAVER_CLOCK){
    const bool clock=cfgSaverStyle==SAVER_CLOCK;
    saverMovingFrame(clock?clockTimeHms:cfgSaverText,clock?5:2,true);
    saverNextFrame=millis()+SAVER_MOVING_FRAME_MS;
  }else if(cfgSaverStyle==SAVER_MATRIX){
    saverRainNext=0;
    for(int i=0;i<SAVER_RAIN_COLS;i++)saverRainReset(i);
  }
}
static void saverRestore() {
  saverActive=false;saverPrompt=false;saverPromptDirty=false;
  // Retire the independent password editor, leaving adminUnlocked untouched.
  adminClearEditor();passwordForSaver=false;passwordMsg[0]=0;saverLastInputAt=millis();
  tn=tnView;
  // Repaint the actual current UI, not a frozen snapshot. A peer may have
  // updated its display or closed its socket while the saver was running.
  if(menuMode){
    setSshImmediateDrawing(false);applyFont(true);menuDirty=true;
  }else if(foregroundSsh&&sshSlotUsable(sshSlot))showSshSession();
  else if(!foregroundSsh&&tnView&&tnView->up)show3270Session();
  else openMenu();
  renderPen=renderBrush=-1;
}
static void saverMatrixGlyph(int x,int row,int rows,fabgl::Color color) {
  if(row<0||row>=rows)return;
  static const char glyphs[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ@#$%*+-=?!";
  char b[2]={glyphs[saverRandom()%(sizeof glyphs-1)],0};
  canvas.setPenColor(color);
  canvas.drawText(x,row*SAVER_RAIN_ROW_H,b);
}
static void saverAnimate() {
  if(cfgSaverStyle==SAVER_BLANK)return;
  const uint32_t now=millis();
  if((int32_t)(now-saverNextFrame)<0)return;
  // A remote disconnect may have switched the UI back to its menu font;
  // reassert the saver drawing mode, but never change the logical session.
  setSshImmediateDrawing(true);
  if(cfgSaverStyle==SAVER_TEXT||cfgSaverStyle==SAVER_CLOCK){
    saverNextFrame=now+SAVER_MOVING_FRAME_MS;
    const bool clock=cfgSaverStyle==SAVER_CLOCK;
    saverMovingFrame(clock?clockTimeHms:cfgSaverText,clock?5:2,false);
  }else{
    saverNextFrame=now+22U; // at most five small streams per UI pass
    canvas.selectFont(&fabgl::FONT_8x16);
    canvas.setBrushColor(Color::Black);
    const int rows=canvas.getHeight()/SAVER_RAIN_ROW_H;
    const int cols=min(SAVER_RAIN_COLS,canvas.getWidth()/16);
    if(cols<1||rows<1)return;
    if(saverRainNext>=cols)saverRainNext=0;
    for(int i=0;i<5&&i<cols;i++){
      const int index=saverRainNext;
      saverRainNext=(index+1)%cols;
      SaverRainColumn& stream=saverRain[index];
      const int x=index*16;
      const int tail=stream.head-stream.length;
      if(tail>=0&&tail<rows)
        canvas.fillRectangle(x,tail*SAVER_RAIN_ROW_H,x+7,(tail+1)*SAVER_RAIN_ROW_H-1);
      saverMatrixGlyph(x,stream.head,rows,Color::BrightGreen);
      ++stream.head;
      saverMatrixGlyph(x,stream.head,rows,Color::BrightWhite);
      if(stream.head>=rows+stream.length)saverRainReset(index);
    }
  }
  renderPen=renderBrush=-1;
}
static void saverDrawPrompt() {
  setSshImmediateDrawing(true);
  canvas.selectFont(&fabgl::FONT_8x16);
  canvas.setBrushColor(Color::Black);canvas.clear();
  canvas.setPenColor(Color::BrightWhite);
  canvas.drawText(24,40,"ESP3270  /  SCREEN LOCKED");
  canvas.setPenColor(Color::BrightCyan);
  canvas.drawText(24,104,"Enter your screen saver password to resume.");
  char b[80];
  if(adminWorking)snprintf(b,sizeof b,(adminMigrating||adminRounds>ADMIN_ROUNDS)?"Upgrading password (one time)... %u%%":"Checking password... %u%%",(unsigned)(adminDone*100U/adminRounds));
  else {
    char mask[ADMIN_MAX_LENGTH+2];memset(mask,'*',adminInputLen);mask[adminInputLen]='_';mask[adminInputLen+1]=0;
    snprintf(b,sizeof b,"> %s",mask);
  }
  canvas.setPenColor(Color::BrightGreen);canvas.drawText(24,152,b);
  canvas.setPenColor(Color::BrightYellow);
  if(!saverRecordValid)canvas.drawText(24,216,"Password record invalid. Erase flash and reflash to recover.");
  else if(passwordMsg[0])canvas.drawText(24,216,passwordMsg);
  canvas.setPenColor(Color::White);
  canvas.drawText(24,280,"Enter: unlock   Backspace: edit   Esc: clear");
  renderPen=renderBrush=-1;saverPromptDirty=false;
}
static void saverWakeKey(const fabgl::VirtualKeyItem& k) {
  if(!k.down)return;
  if(!saverPrompt){
    saverBlockedKey=int(k.vk);saverBlockedAt=millis();
    if(!saverPasswordEnabled){saverRestore();return;}
    adminClearEditor();passwordForSaver=true;adminPhase=ADMIN_UNLOCK;
    passwordMsg[0]=0;saverPrompt=true;saverPromptDirty=true;return;
  }
  if(!adminWorking)passwordMsg[0]=0;
  const bool enter=k.vk==VK_RETURN||k.vk==VK_KP_ENTER;
  adminKey(k,enter,KALT(k)&&k.vk==VK_F12);saverPromptDirty=true;
}
static void saverService() {
  if(saverActive){
    if(saverPrompt){adminTick();if(saverActive&&saverPromptDirty)saverDrawPrompt();}
    else saverAnimate();
    return;
  }
  if(!cfgSaverOn)return;
  const uint32_t now=millis();
  if(saverBlockedKey>=0&&(uint32_t)(now-saverBlockedAt)>=1500U)saverBlockedKey=-1;
  // Restart the idle clock while authenticating or submitting auto-login,
  // scanning/connecting WiFi or editing credentials. Only human input,
  // not ordinary host traffic, otherwise resets the inactivity clock.
  if(saverBlockedKey>=0||!saverMayStart(false)){saverLastInputAt=now;return;}
  if((uint32_t)(now-saverLastInputAt)>=uint32_t(cfgSaverMinutes)*60000UL)saverStart();
}

// ---- portable non-secret configuration backup ----
// All fields are byte-sized; no compiler padding, pointers, native bools or
// stored usernames. Version and CRC make damaged/truncated input fail closed.
// CRC is corruption detection, not authentication; an admin must confirm on VGA.
constexpr int BACKUP_PROFILES=MAXCONN+MAX_SSH_PROFILES;
struct BackupProfile {
  uint8_t kind,automatic,port[2];
  char name[24],host[64];
};
struct ConfigBackup {
  uint8_t magic[4],count;
  uint8_t rows,font,theme,alarm,click,clickMs,clickVol,bellVol,recover;
  uint8_t freq[2],saver[2];
  char text[SAVER_TEXT_MAX+1];
  BackupProfile profiles[BACKUP_PROFILES];
  uint8_t crc[4];
};
static_assert(sizeof(BackupProfile)==92&&sizeof(ConfigBackup)==1527,"CFG1 byte layout");
static const char BACKUP_PREFIX[]="ESP3270CFG1:";
static const char BACKUP_LOCAL_KEY[]="cfg_snapshot",BACKUP_PENDING_KEY[]="cfg_pending";
static ConfigBackup* backupBuffer=nullptr;
static int backupSelect=0;
enum { BACKUP_OPTIONS,BACKUP_RECEIVING,BACKUP_CONFIRM };
static uint8_t backupPhase=BACKUP_OPTIONS;
static unsigned backupRxPos=0;
static uint32_t backupRxAt=0;
static bool backupSerialStarted=false;
// Explicit declarations prevent Arduino from placing a prototype ahead of
// the custom byte-record types.
static bool backupValid(const ConfigBackup& b);
static void backupCapture(ConfigBackup& b);
static bool backupRead(const char* key,ConfigBackup& b);
static bool backupWrite(const char* key,ConfigBackup& b);
static bool backupApply(const ConfigBackup& b);

static uint16_t backupGet16(const uint8_t* p){return uint16_t(p[0])|(uint16_t(p[1])<<8);}
static void backupSet16(uint8_t* p,uint16_t v){p[0]=uint8_t(v);p[1]=uint8_t(v>>8);}
static uint32_t backupGet32(const uint8_t* p){
  return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);
}
static void backupSet32(uint8_t* p,uint32_t v){for(int i=0;i<4;i++)p[i]=uint8_t(v>>(i*8));}
static uint32_t backupCrc(const void* ptr,size_t n){
  const uint8_t* p=static_cast<const uint8_t*>(ptr);uint32_t c=0xffffffffU;
  while(n--){c^=*p++;for(int i=0;i<8;i++)c=(c>>1)^((c&1U)?0xedb88320U:0U);}
  return ~c;
}
static bool backupValid(const ConfigBackup& b){
  if(memcmp(b.magic,"ECF1",4)||b.count>BACKUP_PROFILES||
     backupGet32(b.crc)!=backupCrc(&b,sizeof b-sizeof b.crc))return false;
  const uint16_t hz=backupGet16(b.freq),sp=backupGet16(b.saver),minutes=sp&0x7ffU;
  if((b.rows!=24&&b.rows!=32&&b.rows!=43)||b.font>2||b.theme>=THEME_COUNT||
     b.alarm>1||b.click>1||b.recover>1||b.clickMs<2||b.clickMs>20||
     b.clickVol>100||b.bellVol>100||hz<100||hz>2000||
     (sp&0xc000U)||minutes<1||minutes>1439||((sp>>11)&3U)>=SAVER_STYLE_COUNT||
     !memchr(b.text,0,sizeof b.text)||!saverTextValid(b.text))return false;
  int tnCount=0,sshCount=0,automatic=0;
  for(unsigned i=0;i<b.count;i++){
    const BackupProfile& p=b.profiles[i];
    if(p.kind<SLOT_RECALL_TCP||p.kind>SLOT_RECALL_SSH||p.automatic>1||
       !memchr(p.name,0,sizeof p.name)||!memchr(p.host,0,sizeof p.host)||
       !validSshProfileFields(p.name,p.host,backupGet16(p.port)))return false;
    if(p.kind==SLOT_RECALL_SSH)++sshCount;
    else{if(sshCount)return false;++tnCount;}
    automatic+=p.automatic;
    if(tnCount>MAXCONN||sshCount>MAX_SSH_PROFILES||automatic>SESSION_SLOTS)return false;
  }
  return true;
}
static void backupCapture(ConfigBackup& b){
  memset(&b,0,sizeof b);memcpy(b.magic,"ECF1",4);
  b.rows=uint8_t(cfgRows);b.font=cfgFont;b.theme=cfgTheme;
  b.alarm=uint8_t(cfgAlarm);b.click=cfgKeyClick;b.clickMs=cfgKeyClickMs;
  b.clickVol=cfgKeyClickVolume;b.bellVol=cfgBellVolume;b.recover=cfgAutoRecover;
  backupSet16(b.freq,cfgKeyClickHz);backupSet16(b.saver,saverPackConfig());
  strlcpy(b.text,cfgSaverText,sizeof b.text);
  b.count=uint8_t(connectionProfileCount());
  for(int i=0;i<b.count;i++){
    BackupProfile& p=b.profiles[i];SlotRecall q{};
    if(!startupIdentity(i,q))continue;
    p.kind=q.kind;
    p.automatic=profileAutoConnect(i)&&startupProfileIndex(q)==i;
    backupSet16(p.port,q.port);
    strlcpy(p.name,q.name,sizeof p.name);strlcpy(p.host,q.host,sizeof p.host);
  }
  backupSet32(b.crc,backupCrc(&b,sizeof b-sizeof b.crc));
}
static bool backupRead(const char* key,ConfigBackup& b){
  return prefs.getBytesLength(key)==sizeof b&&prefs.getBytes(key,&b,sizeof b)==sizeof b&&backupValid(b);
}
static bool backupWrite(const char* key,ConfigBackup& b){
  if(!backupValid(b))return false;
  const uint32_t crc=backupGet32(b.crc);
  if(prefs.putBytes(key,&b,sizeof b)!=sizeof b)return false;
  return backupRead(key,b)&&backupGet32(b.crc)==crc;
}
static bool backupMemory(){
  if(backupBuffer)return true;
  void* p=havePsram?heap_caps_malloc(sizeof(ConfigBackup),MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT):nullptr;
  if(!p)p=heap_caps_malloc(sizeof(ConfigBackup),MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
  if(!p)return false;
  backupBuffer=static_cast<ConfigBackup*>(p);memset(backupBuffer,0,sizeof *backupBuffer);return true;
}
static void backupRelease(){
  if(backupBuffer){heap_caps_free(backupBuffer);backupBuffer=nullptr;}
  backupPhase=BACKUP_OPTIONS;backupRxPos=0;
}
// Journal application runs ONLY at startup, before normal config loading or
// network startup. If power fails between any writes, the whole validated
// snapshot is reapplied on next boot. A failed write blocks all connections.
static bool backupApply(const ConfigBackup& b){
  if(!backupValid(b))return false;
  connCount=0;lastConn=-1;
  memset(saved,0,sizeof(SavedConn)*MAXCONN);
  memset(&sshProfiles,0,sizeof sshProfiles);sshProfiles.magic=SSH_PROFILE_MAGIC;
  *startupProfiles=StartupProfiles{};
  unsigned autoCount=0;
  for(unsigned i=0;i<b.count;i++){
    const BackupProfile& p=b.profiles[i];
    if(p.kind==SLOT_RECALL_SSH){
      SshProfile& dst=sshProfiles.entries[sshProfiles.count++];
      strlcpy(dst.name,p.name,sizeof dst.name);strlcpy(dst.host,p.host,sizeof dst.host);
      dst.port=backupGet16(p.port);
    }else{
      SavedConn& dst=saved[connCount++];
      strlcpy(dst.name,p.name,sizeof dst.name);strlcpy(dst.host,p.host,sizeof dst.host);
      dst.port=backupGet16(p.port);dst.tls=p.kind==SLOT_RECALL_TLS;
    }
    if(p.automatic){
      SlotRecall& q=startupProfiles->entries[autoCount++];
      q.magic=SLOT_RECALL_MAGIC;q.kind=p.kind;q.port=backupGet16(p.port);
      strlcpy(q.name,p.name,sizeof q.name);strlcpy(q.host,p.host,sizeof q.host);
    }
  }
  // The old profile format remains intact. Do not touch the WiFi or password
  // namespaces, hostname-based TLS/SSH pins, saved logins, or slot history.
  if(!saveConns()||prefs.putBytes("ssh_profiles",&sshProfiles,sizeof sshProfiles)!=sizeof sshProfiles||
     prefs.putBytes("auto_profiles",startupProfiles,sizeof *startupProfiles)!=sizeof *startupProfiles||
     !prefs.putChar("last",-1)||!prefs.putBool("seed_v216",true)||!prefs.putBool("seed_v30",true))return false;
  if(!prefs.putUChar("rows",b.rows)||!prefs.putUChar("termfont",b.font)||
     !prefs.putUChar("theme",b.theme)||!prefs.putUChar("alarm",b.alarm)||
     !prefs.putBool("keyclick",b.click!=0)||!prefs.putUChar("kcdur",b.clickMs)||
     !prefs.putUChar("kcv",b.clickVol)||!prefs.putUChar("bellv",b.bellVol)||
     !prefs.putUShort("kcfreq",backupGet16(b.freq))||!prefs.putBool("recover",b.recover!=0)||
     !prefs.putUShort("saver",backupGet16(b.saver))||!prefs.putString("savtext",b.text)||
     !prefs.putBool("kc_migrated",true))return false;
  return true;
}
// 0: none; 1: complete (skip first startup plan); -1: fail closed, retry boot.
static int applyPendingBackup(){
  if(!prefs.isKey(BACKUP_PENDING_KEY))return 0;
  if(!backupMemory())return -1;
  const bool ok=backupRead(BACKUP_PENDING_KEY,*backupBuffer)&&backupApply(*backupBuffer)&&prefs.remove(BACKUP_PENDING_KEY);
  backupRelease();
  ESP3270_LOGF("Configuration restore: %s\n",ok?"completed":"incomplete - network blocked");
  return ok?1:-1;
}
static bool backupIdle(){
  return !sshWorkerBusy&&!sshJobPending&&!startupCount&&sessionSlotFree(0)&&sessionSlotFree(1);
}
static void openBackupMenu(){
  if(!adminAccessAllowed())return;
  if(!backupIdle()){snprintf(mmsg,sizeof mmsg,"Disconnect both sessions before configuration backup");return;}
  if(settingsPending)flushSettings();
  if(settingsPending){snprintf(mmsg,sizeof mmsg,"Save settings first; flash write failed");return;}
  if(!backupMemory()){snprintf(mmsg,sizeof mmsg,"Not enough memory for backup");return;}
  backupSelect=0;backupPhase=BACKUP_OPTIONS;mstate=M_BACKUP;
}
static void backupSerialOpen(){
  if(backupSerialStarted)return;
#if !ESP3270_SERIAL_DEBUG
  Serial.begin(115200);
#endif
  backupSerialStarted=true;
}
static void backupExport(){
  backupSerialOpen();
  Serial.println("Copy the entire following line (no other log messages):");
  Serial.print(BACKUP_PREFIX);
  const char hex[]="0123456789ABCDEF";
  const uint8_t* p=reinterpret_cast<const uint8_t*>(backupBuffer);
  char block[64];
  for(size_t i=0;i<sizeof(ConfigBackup);){
    size_t n=0;
    while(i<sizeof(ConfigBackup)&&n<sizeof block){
      const uint8_t v=p[i++];block[n++]=hex[v>>4];block[n++]=hex[v&15];
    }
    Serial.write(reinterpret_cast<const uint8_t*>(block),n);
  }
  Serial.println();
}
static int backupHex(int c){
  if(c>='0'&&c<='9')return c-'0';
  if(c>='A'&&c<='F')return c-'A'+10;
  if(c>='a'&&c<='f')return c-'a'+10;
  return -1;
}
static void backupStartImport(){
  backupSerialOpen();
  for(int i=0;i<4096&&Serial.available();i++)Serial.read();
  backupRxPos=0;backupRxAt=millis();backupPhase=BACKUP_RECEIVING;
  memset(backupBuffer,0,sizeof *backupBuffer);
}
// Return 0: need more, 1: complete valid image, -1: malformed line.
// Fixed-size incremental decoder; no String growth or serial blocking read.
static int backupFeed(int c){
  constexpr unsigned prefixLen=sizeof(BACKUP_PREFIX)-1;
  constexpr unsigned total=prefixLen+2*sizeof(ConfigBackup);
  if(c=='\r'||c=='\n'){
    if(!backupRxPos)return 0;
    return backupRxPos==total&&backupValid(*backupBuffer)?1:-1;
  }
  if(backupRxPos>=total)return -1;
  if(backupRxPos<prefixLen){
    if(c!=BACKUP_PREFIX[backupRxPos])return -1;
  }else{
    const int v=backupHex(c);if(v<0)return -1;
    const unsigned offset=backupRxPos-prefixLen;
    uint8_t* p=reinterpret_cast<uint8_t*>(backupBuffer);
    if(offset&1U)p[offset/2]|=uint8_t(v);
    else p[offset/2]=uint8_t(v<<4);
  }
  ++backupRxPos;return 0;
}
static void serviceBackupMenu(){
  if(mstate!=M_BACKUP||!adminAccessAllowed()){
    if(backupBuffer)backupRelease();
    return;
  }
  if(!backupBuffer||backupPhase!=BACKUP_RECEIVING)return;
  if(!backupIdle()){backupRelease();mstate=M_SETTINGS;menuDirty=true;return;}
  for(int i=0;i<256&&Serial.available();i++){
    const int c=Serial.read();if(c<0)break;
    backupRxAt=millis();
    const int result=backupFeed(c);
    if(result){
      backupPhase=result>0?BACKUP_CONFIRM:BACKUP_OPTIONS;
      snprintf(mmsg,sizeof mmsg,result>0?"Backup validated - confirm restore with Y":"Invalid backup line or checksum - nothing changed");
      menuDirty=true;return;
    }
  }
  if((uint32_t)(millis()-backupRxAt)>=120000U){
    backupPhase=BACKUP_OPTIONS;menuDirty=true;
    snprintf(mmsg,sizeof mmsg,"Serial import timed out; select Import again");
  }
}
static void drawBackupMenu(){
  if(backupPhase==BACKUP_RECEIVING){
    mline(3,"USB SERIAL IMPORT",Color::BrightCyan);
    mline(5,"Open Serial Monitor at 115200 baud.");
    mline(6,"Paste the complete ESP3270CFG1: line and send with Newline.");
    mline(8,"Waiting for backup data (2 minute inactivity timeout)...");
    mline(10,"No configuration is written until checksum validation and confirmation.");
    mline(22,"Esc: Cancel");return;
  }
  if(backupPhase==BACKUP_CONFIRM&&backupBuffer){
    char b[80];snprintf(b,sizeof b,"Restore %u saved connection profiles and ordinary preferences?",(unsigned)backupBuffer->count);
    mline(4,b,Color::BrightYellow);
    mline(6,"This replaces the current connection list and display/audio/saver settings.");
    mline(8,"WiFi settings, passwords, logins and trusted server keys stay unchanged.");
    mline(10,"Auto-connect preferences are restored; first boot remains manual.");
    mline(12,"A confirmed restore saves a journal and restarts the board.");
    mline(22,"Y: Restore and reboot   Esc: Cancel");return;
  }
  mline(3,prefs.isKey(BACKUP_LOCAL_KEY)?"Local snapshot: PRESENT":"Local snapshot: NONE",Color::Cyan);
  static const char* const choices[]={"Save / replace local snapshot","Restore local snapshot","Export to USB Serial",
    "Import from USB Serial","Back to Settings"};
  for(int i=0;i<5;i++)mline(5+i*2,choices[i],i==backupSelect?Color::Black:Color::White,
    i==backupSelect?Color::BrightGreen:Color::Black);
  mline(16,"Local snapshot survives normal reboots, not a full flash erase.",Color::Cyan);
  mline(17,"Serial export is portable; save the one-line record on your computer.",Color::Cyan);
  mline(18,"Profiles, auto-connect, recovery, display, audio and saver preferences.",Color::Cyan);
  mline(19,"No WiFi data, passwords, saved logins or trusted keys in backup.",Color::Cyan);
  mline(22,"Up/Down: select   Enter: choose   Esc: Settings");
}
static void backupMenuKey(const fabgl::VirtualKeyItem& k,bool enter,bool hot){
  if(!adminAccessAllowed()||!backupBuffer||!backupIdle()){
    backupRelease();mstate=M_SETTINGS;return;
  }
  if(k.vk==VK_ESCAPE||hot){
    if(backupPhase!=BACKUP_OPTIONS){backupPhase=BACKUP_OPTIONS;backupRxPos=0;}
    else{backupRelease();mstate=M_SETTINGS;}
    return;
  }
  if(backupPhase==BACKUP_RECEIVING)return;
  if(backupPhase==BACKUP_CONFIRM){
    if(k.ASCII=='y'||k.ASCII=='Y'){
      if(!backupWrite(BACKUP_PENDING_KEY,*backupBuffer)){
        snprintf(mmsg,sizeof mmsg,"Unable to verify restore journal; nothing applied yet");
        // If a journal was created, keep the device offline until boot checks
        // it. The affirmative restore request already authorizes its contents.
        if(prefs.isKey(BACKUP_PENDING_KEY)){backupRelease();mstate=M_RESTORE_BLOCKED;}
        else backupPhase=BACKUP_OPTIONS;
        return;
      }
      backupRelease();ESP.restart();
    }
    return;
  }
  if(k.vk==VK_UP)backupSelect=(backupSelect+4)%5;
  else if(k.vk==VK_DOWN)backupSelect=(backupSelect+1)%5;
  else if(enter){
    switch(backupSelect){
      case 0:case 2:
        if(!sshProfilesValid){snprintf(mmsg,sizeof mmsg,"SSH profile store invalid; backup refused");break;}
        backupCapture(*backupBuffer);
        if(!backupValid(*backupBuffer)){snprintf(mmsg,sizeof mmsg,"Saved settings or profiles invalid; backup refused");break;}
        if(backupSelect==0)snprintf(mmsg,sizeof mmsg,backupWrite(BACKUP_LOCAL_KEY,*backupBuffer)?
          "Local snapshot saved and verified":"Could not save/verify local snapshot (flash space?)");
        else{backupExport();snprintf(mmsg,sizeof mmsg,"Export sent to Serial Monitor at 115200 baud");}
        break;
      case 1:
        if(backupRead(BACKUP_LOCAL_KEY,*backupBuffer))backupPhase=BACKUP_CONFIRM;
        else snprintf(mmsg,sizeof mmsg,"No valid local snapshot found");
        break;
      case 3:backupStartImport();break;
      case 4:backupRelease();mstate=M_SETTINGS;break;
    }
  }
}

// ---- drawing ----
static void itemLabel(int i, char* out, size_t n) {
  const int profiles=connectionProfileCount();
  if (i >= 0 && i < profiles) {
    const bool ssh=isSshSelection(i);
    const char* name=ssh?sshProfiles.entries[i-connCount].name:saved[i].name;
    const char* endpoint=ssh?sshProfiles.entries[i-connCount].host:saved[i].host;
    unsigned port=ssh?sshProfiles.entries[i-connCount].port:saved[i].port;
    const char* type=ssh?"SSH":(saved[i].tls?"3270/TLS":"3270/TCP");
    char host[24];
    if(strlen(endpoint)<sizeof host)strlcpy(host,endpoint,sizeof host);
    else snprintf(host,sizeof host,"%.20s...",endpoint);
    snprintf(out,n,"%2d  %-20.20s %-23.23s %5u  %-8s %4s %5s",i+1,name,host,port,type,profileAutoConnect(i)?"ON":"OFF",profileAutoLogin(i)?"ON":"OFF");
    return;
  }
  switch(connectionMenuAction(i)){
    case C_MENU_SETTINGS: snprintf(out,n,"[ Settings ]%s",adminEnabled?
      (adminAccessAllowed()?"  (admin unlocked)":"  (password protected)"):"");break;
    case C_MENU_RESET_SECURITY:
      if(resetSecurityAvailable())snprintf(out,n,"[ Reset Security ]");
      else out[0]=0;
      break;
    case C_MENU_SYSTEM_INFO:snprintf(out,n,"[ System Information ]");break;
    case C_MENU_HELP:snprintf(out,n,"[ Help / About ESP3270 ]");break;
    default:out[0]=0;break;
  }
}

static void settingsLabel(int i,char* out,size_t n,bool wup){
  switch(i){
    case SET_ROW_WIFI:snprintf(out,n,"%-22s %s >","WiFi settings",wup?"Connected":cfgSsid[0]?"Offline":"Not set up");break;
    case SET_ROW_RECOVERY:snprintf(out,n,"%-22s %s","WiFi recovery",cfgAutoRecover?"ON":"OFF");break;
    case SET_ROW_BACKUP:snprintf(out,n,"Configuration backup >");break;
    case SET_ROW_SIZE:snprintf(out,n,"%-22s %d rows x 80 (%s)","Screen size",cfgRows,cfgRows==43?"3278-4":cfgRows==32?"3278-3":"3278-2");break;
    case SET_ROW_FONT:snprintf(out,n,"%-22s %s","Display font",fontName());break;
    case SET_ROW_THEME:snprintf(out,n,"%-22s %s","Display theme",themeName());break;
    case SET_ROW_CLOCK:snprintf(out,n,"%-22s %s","Clock time zone",clockZones[cfgClockZone].label);break;
    case SET_ROW_CLOCK_FORMAT:snprintf(out,n,"%-22s %s","Clock format",cfgClock12Hour?"12-hour (AM/PM)":"24-hour");break;
    case SET_ROW_ALARM:snprintf(out,n,"%-22s %s   Volume: %u%%","Alarm bell",cfgAlarm?"Flash screen":"Bell",(unsigned)cfgBellVolume);break;
    case SET_ROW_CLICK:snprintf(out,n,"%-22s %s   Volume: %u%%","Key click",cfgKeyClick?"ON":"OFF",(unsigned)cfgKeyClickVolume);break;
    case SET_ROW_FREQ:snprintf(out,n,"%-22s %u Hz","Click frequency",(unsigned)cfgKeyClickHz);break;
    case SET_ROW_DURATION:snprintf(out,n,"%-22s %u ms","Click duration",(unsigned)cfgKeyClickMs);break;
    case SET_ROW_SAVER:snprintf(out,n,"%-22s %s   %02uh %02um   %s >","Screen saver",cfgSaverOn?"ON":"OFF",
                  (unsigned)(cfgSaverMinutes/60),(unsigned)(cfgSaverMinutes%60),saverStyleName());break;
    case SET_ROW_ADMIN:snprintf(out,n,"%-22s %s >","Admin password",adminEnabled?"ON":"OFF");break;
    case SET_ROW_ADD:snprintf(out,n,"Add connection >");break;
    case SET_ROW_DELETE:snprintf(out,n,"Delete connection >");break;
    case SET_ROW_BACK:snprintf(out,n,"Back to connection manager");break;
    default:out[0]=0;break;
  }
}

static Color connectionLabelColor(int i) {
  if(i<0||i>=connectionProfileCount())return Color::BrightYellow;
  if(isSshSelection(i))return Color::BrightMagenta;
  return saved[i].tls?Color::BrightCyan:Color::White;
}
// Shared read-only menu telemetry. No network requests or additional tasks;
// poll RSSI at most once every two seconds and never from the terminal painter.
static uint32_t uiSampleAt=0,uiFooterAt=0;
static bool uiWifiOnline=false;
static int uiRssi=0;
static char uiIp[16]="-";
static void sampleMenuNetwork(){
  const bool online=WiFi.status()==WL_CONNECTED;
  const uint32_t now=millis();
  if(uiSampleAt&&online==uiWifiOnline&&(uint32_t)(now-uiSampleAt)<2000U)return;
  uiSampleAt=now?now:1;uiWifiOnline=online;
  if(online){
    IPAddress ip=WiFi.localIP();
    snprintf(uiIp,sizeof uiIp,"%u.%u.%u.%u",(unsigned)ip[0],(unsigned)ip[1],(unsigned)ip[2],(unsigned)ip[3]);
    uiRssi=WiFi.RSSI();
  }else{strlcpy(uiIp,"-",sizeof uiIp);uiRssi=0;}
}
static void formatUptime(char* out,size_t n){
  const uint64_t sec=(uint64_t)esp_timer_get_time()/1000000ULL;
  snprintf(out,n,"%lud %02u:%02u:%02u",(unsigned long)(sec/86400ULL),
    (unsigned)(sec/3600ULL%24),(unsigned)(sec/60ULL%60),(unsigned)(sec%60));
}
static bool telemetryMenu(){
  return mstate==M_CONN||mstate==M_SETTINGS||mstate==M_SYSTEM_INFO||mstate==M_HELP;
}
static void drawUiFooter(){
  sampleMenuNetwork();char b[80],up[24];formatUptime(up,sizeof up);
  if(uiWifiOnline)snprintf(b,sizeof b,"WiFi %d dBm %-15s UP %s Version " ESP3270_VERSION_TEXT "%s",uiRssi,uiIp,up,settingsSaveFailed?"  SAVE FAILED":"");
  else snprintf(b,sizeof b,"WiFi %-12s UP %s Version " ESP3270_VERSION_TEXT "%s",cfgSsid[0]?"OFFLINE":"NOT SET UP",up,settingsSaveFailed?"  SAVE FAILED":"");
  mline(24,b,Color::BrightWhite,Color::Blue);uiFooterAt=millis();
}
// Read-only slot projection. No allocation, network I/O or worker-owned
// cryptographic state is inspected. Pointers stay valid for this draw call.
struct SlotPresentation {
  const char* state="EMPTY";
  const char* kind="-";
  const char* name="-";
  const char* host=nullptr;
  uint16_t port=0;
  int rows=0;
  Color color=Color::Cyan;
};
static void describeSlot(int i,SlotPresentation& d);
static void describeSlot(int i,SlotPresentation& d){
  d=SlotPresentation{};
  if(sshSlotReserved(i)){
    const SshSlotContext* q=sshSlots[i];
    const SshProfile& p=q->terminal.profile;
    d.kind="SSH";d.name=p.name;d.host=p.host;d.port=p.port;
    d.state=q->stopping?"CLOSING":sshSlotUsable(i)?"ONLINE":"PENDING";
    d.color=sshSlotUsable(i)?Color::BrightGreen:Color::BrightYellow;
    d.rows=q->terminal.rows;
  }else if(tnOccupied(i)){
    const TnSlot& q=tnSlots[i];
    d.kind=q.secure?"TLS":"TCP";d.name=q.name;d.host=q.host;d.port=q.port;
    d.state=q.up?"ONLINE":"PENDING";
    d.color=q.up?Color::BrightGreen:Color::BrightYellow;d.rows=q.rows;
  }else if(tlsOwnerHeld(i)){
    d.kind="TLS";d.state="CLOSING";d.color=Color::BrightYellow;
  }else if(validSlotRecall(i)){
    const SlotRecall& q=slotRecall[i];
    d.kind=q.kind==SLOT_RECALL_SSH?"SSH":q.kind==SLOT_RECALL_TLS?"TLS":"TCP";
    d.name=q.name;d.host=q.host;d.port=q.port;
    d.state=recoveryQueued(i)?"RECONNECT":slotRecallProfile(i)>=0?"OFFLINE":"NO PROFILE";
    if(recoveryQueued(i)||tnSlots[i].lastCloseCause>TN_CLOSE_USER)d.color=Color::BrightYellow;
  }
}
static const char* resetReasonName(int reason){
  switch(reason){
    case ESP_RST_POWERON:return "Power-on";
    case ESP_RST_EXT:return "External reset";
    case ESP_RST_SW:return "Software restart";
    case ESP_RST_PANIC:return "Crash";
    case ESP_RST_INT_WDT:return "Interrupt watchdog";
    case ESP_RST_TASK_WDT:return "Task watchdog";
    case ESP_RST_WDT:return "Watchdog";
    case ESP_RST_DEEPSLEEP:return "Deep sleep";
    case ESP_RST_BROWNOUT:return "Brownout";
    case ESP_RST_SDIO:return "SDIO";
    default:return "Unknown";
  }
}
static void drawSystemSlots(){
  char b[80],ep[72];
  for(int i=0;i<SESSION_SLOTS;++i){
    SlotPresentation d;describeSlot(i,d);
    int row=4+i*8;
    snprintf(b,sizeof b,"SESSION %d   %-4s   %s",i+1,d.kind,d.state);
    mline(row,b,d.color);
    snprintf(b,sizeof b,"%-11s %.24s","Profile",d.name);mline(row+1,b);
    if(d.host&&d.host[0])formatEndpoint(ep,sizeof ep,d.host,d.port);
    else strlcpy(ep,"-",sizeof ep);
    // Show the complete endpoint (64 byte hostname + port) on its own line.
    mline(row+2,ep);
    if(d.rows)snprintf(b,sizeof b,"%-11s 80 x %d","Terminal",d.rows);
    else snprintf(b,sizeof b,"%-11s -","Terminal");
    mline(row+3,b);
    const char* why=tnCloseReason(tnSlots[i].lastCloseCause);
    snprintf(b,sizeof b,"%-11s %s","Last close",why[0]?why:"-");
    mline(row+4,b);
    if(sessionSlotFree(i)&&validSlotRecall(i))
      mline(row+5,slotRecallProfile(i)>=0?"Saved profile available for reconnect":"Original saved profile missing or changed",Color::Cyan);
    else mline(row+5,"");
  }
  mline(20,"Last-close information is for this boot; offline recalls keep the endpoint.",Color::Cyan);
}
static void drawSystemValues(){
  sampleMenuNetwork();char b[80],up[24];formatUptime(up,sizeof up);
  snprintf(b,sizeof b,"ESP3270 by Centar | Version " ESP3270_VERSION_TEXT " | Build " ESP3270_BUILD_TEXT " | %s",systemInfoPage?"2/2":"1/2");
  mline(2,b,Color::BrightCyan);
  if(systemInfoPage){drawSystemSlots();}
  else {
    snprintf(b,sizeof b,"%-22s %s","SSH support",ESP3270_ENABLE_SSH?"Enabled":"Disabled");mline(3,b);
    snprintf(b,sizeof b,"%-22s %s | %s","Uptime",up,resetReasonName((int)esp_reset_reason()));mline(4,b);
    mline(5,"MEMORY",Color::BrightCyan);
    snprintf(b,sizeof b,"%-22s %lu bytes","Internal RAM free",(unsigned long)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));mline(6,b);
    snprintf(b,sizeof b,"%-22s %lu bytes","Largest internal block",(unsigned long)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));mline(7,b);
    snprintf(b,sizeof b,"%-22s %lu bytes","Minimum internal free",(unsigned long)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));mline(8,b);
    snprintf(b,sizeof b,"%-22s %lu bytes","DMA RAM free",(unsigned long)heap_caps_get_free_size(MALLOC_CAP_DMA));mline(9,b);
    snprintf(b,sizeof b,"%-22s %lu / %lu bytes","PSRAM free / total",(unsigned long)heap_caps_get_free_size(MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT),(unsigned long)ESP.getPsramSize());mline(10,b);
    mline(11,"NETWORK",Color::BrightCyan);
    snprintf(b,sizeof b,"%-22s %s","WiFi",uiWifiOnline?"CONNECTED":cfgSsid[0]?"OFFLINE":"NOT SET UP");mline(12,b);
    snprintf(b,sizeof b,"%-22s %.32s","Network",cfgSsid[0]?cfgSsid:"-");mline(13,b);
    snprintf(b,sizeof b,"%-22s %s","IP address",uiIp);mline(14,b);
    if(uiWifiOnline)snprintf(b,sizeof b,"%-22s %d dBm   Channel %d","Signal",uiRssi,(int)WiFi.channel());
    else snprintf(b,sizeof b,"%-22s -","Signal");
    mline(15,b);
    mline(16,"SESSIONS & DISPLAY",Color::BrightCyan);
    int used=0,live=0;
    for(int i=0;i<SESSION_SLOTS;i++){if(!sessionSlotFree(i))++used;if(slotLive(i))++live;}
    snprintf(b,sizeof b,"%-22s %d live, %d/%d occupied","Sessions",live,used,SESSION_SLOTS);mline(17,b);
    snprintf(b,sizeof b,"%-22s %d TCP/TLS   %d SSH","Saved profiles",connCount,connectionProfileCount()-connCount);mline(18,b);
    snprintf(b,sizeof b,"%-22s %dx%d   80x%d next 3270 connection","Display",display.getViewPortWidth(),display.getViewPortHeight(),cfgRows);mline(19,b);
    snprintf(b,sizeof b,"%-22s %s / %s","Font / theme",fontName(),themeName());mline(20,b);
  }
  mline(22,"Left/Right or PgUp/PgDn: page   Enter/Esc: return");
}
// A permanent action occupies its own row; only saved profiles scroll.
constexpr int MANAGER_PROFILE_START=6,MANAGER_PROFILE_VISIBLE=11,MANAGER_ACTION_START=17;
static int managerFirstProfile(int selection,int profiles){
  const int last=max(0,profiles-MANAGER_PROFILE_VISIBLE);
  if(selection>=profiles)return last;
  return min(last,max(0,selection-MANAGER_PROFILE_VISIBLE+1));
}
static void drawMenu() {
  menuDirty = false;
  const Color selFg = Color::Black, selBg = Color::BrightGreen;
  char b[110];
  const bool cache=telemetryMenu();
  if(!cache||!menuSurfaceValid||menuSurfaceState!=mstate||menuSurfaceTheme!=cfgTheme){
    canvas.setBrushColor(Color::Black);canvas.clear();menuRowsValid=0;
  }
  menuSurfaceValid=cache;menuSurfaceState=mstate;menuSurfaceTheme=cfgTheme;menuRowsSeen=0;
  if(mstate==M_CONN){
    int used=0;for(int i=0;i<SESSION_SLOTS;i++)if(!sessionSlotFree(i))used++;
    snprintf(b,sizeof b,"ESP3270 / CONNECTION MANAGER     ADMIN:%-8s    %d/%d SLOTS IN USE",adminStatus(),used,SESSION_SLOTS);
    mline(0,b,Color::BrightWhite,Color::Blue);
  }else mline(0, mstate == M_DELETE_PICK || mstate == M_DELCONF ? "ESP3270   /   DELETE CONNECTION" :
           mstate == M_ADD_TYPE ? "ESP3270   /   ADD CONNECTION" :
           mstate == M_SAVER || (mstate==M_TEXT&&ttarget==TG_SAVER_TEXT) ? "ESP3270   /   SCREEN SAVER" :
           mstate == M_BACKUP ? "ESP3270   /   CONFIGURATION BACKUP" :
           mstate == M_RESTORE_BLOCKED ? (configStoreReady?"ESP3270   /   RESTORE INCOMPLETE":"ESP3270   /   CONFIGURATION STORAGE ERROR") :
           mstate == M_SYSTEM_INFO ? "ESP3270   /   SYSTEM INFORMATION" :
           mstate == M_HELP ? "ESP3270   /   HELP & ABOUT" :
           mstate == M_SETTINGS ? "ESP3270   /   SETTINGS" :
           mstate == M_ADMIN ? (passwordForSaver?"ESP3270   /   SCREEN SAVER PASSWORD":"ESP3270   /   ADMIN PASSWORD") :
           mstate == M_WIFI ? "ESP3270   /   WIFI SETTINGS" :
           (mstate == M_SSH_AUTO || (mstate >= M_SSH_AUTH_WAIT && mstate <= M_SSH_FORGET)) ? "ESP3270   /   SSH CONNECTION" : "ESP3270   /   SETUP",
        Color::BrightWhite, Color::Blue);

  bool wup = (WiFi.status() == WL_CONNECTED);

  switch (mstate) {
    case M_DELETE_PICK: {
      const int profiles=connectionProfileCount(), visible=17;
      mline(2,"Select the connection to delete",Color::BrightYellow);
      snprintf(b,sizeof b,"%2s  %-20s %-23s %5s  %-8s %4s %5s","No","Connection","Hostname","Port","Type","Auto","Login");
      mline(4,b,Color::BrightWhite,Color::Blue);
      int first=csel>=visible?csel-visible+1:0;
      for(int i=first;i<profiles&&i<first+visible;i++){
        itemLabel(i,b,sizeof b);const bool sel=i==csel;
        mline(5+i-first,b,sel?selFg:connectionLabelColor(i),sel?selBg:Color::Black);
      }
      mline(22,"Up/Down: select   Enter: delete this one   Esc: Settings");
      break;
    }
    case M_CONN: {
      const int profiles=connectionProfileCount();
      csel=clampConnectionSelection(csel);
      const int first=managerFirstProfile(csel,profiles);
      const int shown=min(MANAGER_PROFILE_VISIBLE,profiles-first);
      snprintf(b,sizeof b,"ACTIVE SESSIONS                                      PROFILES %d-%d OF %d",
        shown?first+1:0,first+shown,profiles);mline(1,b,Color::BrightCyan);
      mline(2,"Slot Type Connection           Address                            Status",Color::BrightWhite,Color::Blue);
      for(int i=0;i<SESSION_SLOTS;i++){
        SlotPresentation d;describeSlot(i,d);
        char ep[34]="-";if(d.host&&d.host[0])formatEndpoint(ep,sizeof ep,d.host,d.port);
        snprintf(b,sizeof b,"#%d   %-4s %-20.20s %-34s %s",i+1,d.kind,d.name,ep,d.state);
        const bool sel=csel==sessionRowSelection(i);
        mline(3+i,b,sel?selFg:d.color,sel?selBg:Color::Black);
      }
      snprintf(b,sizeof b,"%2s  %-20s %-23s %5s  %-8s %4s %5s","No","Saved connection","Hostname","Port","Type","Auto","Login");
      mline(5,b,Color::BrightWhite,Color::Blue);
      for(int i=0;i<shown;i++){
        const int index=first+i;itemLabel(index,b,sizeof b);const bool sel=index==csel;
        mline(MANAGER_PROFILE_START+i,b,sel?selFg:connectionLabelColor(index),sel?selBg:Color::Black);
      }
      if(!profiles)mline(MANAGER_PROFILE_START,"No saved connections. Use Settings to add one.",Color::Cyan);
      for(int i=profiles;i<connectionMenuCount();i++){
        itemLabel(i,b,sizeof b);const bool sel=i==csel;
        mline(MANAGER_ACTION_START+i-profiles,b,sel?selFg:Color::BrightCyan,sel?selBg:Color::Black);
      }
      if(recoveryMask)mline(21,"WiFi recovery queued. Press any key to cancel remaining attempts.",Color::BrightYellow);
      else if(csel>=0&&csel<profiles){
        const bool ssh=isSshSelection(csel);
        const char* host=ssh?sshProfiles.entries[csel-connCount].host:saved[csel].host;
        unsigned port=ssh?sshProfiles.entries[csel-connCount].port:saved[csel].port;
        snprintf(b,sizeof b,"Host: %s:%u",host,port);mline(21,b,Color::Cyan);
      }else if(csel<0)mline(21,"Numbered slots remember their last successful connection.",Color::Cyan);
      else mline(21,"Alt+Tab switches sessions from the manager or terminal.",Color::Cyan);
      mline(22,connectionManagerHint(csel));
      if(settingsSaveFailed&&!mmsg[0])mline(23,"Settings not saved to flash; retrying. Do not power off.",Color::BrightRed);
      else if(!sshProfilesValid&&!mmsg[0])mline(23,"SSH profile storage invalid; existing records protected.",Color::BrightRed);
      else if(sshUsernameCleanupFailed&&!mmsg[0])mline(23,"Old SSH username cleanup failed; reboot to retry.",Color::BrightRed);
      break;
    }
    case M_SETTINGS: {
      static const char* const hints[SET_ROW_COUNT]={
        "Enter adds a 3270 TCP, TLS or SSH connection.",
        "Enter selects a saved connection to delete.",
        "Enter toggles automatic slot recovery after WiFi loss.",
        "Disconnect active sessions before changing WiFi.",
        "Enter cycles the model for your next connection.",
        "Enter or Left/Right changes the display font.",
        "Enter or Left/Right changes the menu/3270 theme (not SSH).",
        "Enter or Left/Right changes time zone; clock syncs using internet time.",
        "Enter or Left/Right toggles 12/24-hour format for both clocks.",
        "Enter opens timeout, display style and preview.",
        "Enter changes alarm mode; Left/Right adjusts bell volume.",
        "Enter toggles key click; Left/Right adjusts its volume.",
        "Left/Right adjusts frequency and previews the click.",
        "Left/Right adjusts duration and previews the click.",
        "Enter manages Settings password protection.",
        "Enter opens configuration backup and restore (disconnect sessions first).",
        "Enter or Esc returns to the connection manager (admin stays unlocked)."
      };
      static const uint8_t rows[SET_ROW_COUNT]={2,3,4,5,7,8,9,10,11,12,14,15,16,17,19,20,21};
      mline(1,"CONNECTIONS & NETWORK",Color::BrightCyan);
      if(!mmsg[0])mline(23,hints[settingsSelect],Color::Cyan);
      mline(6,"DISPLAY & CLOCK",Color::BrightCyan);
      mline(13,"AUDIO",Color::BrightCyan);
      mline(18,"SECURITY & CONFIGURATION",Color::BrightCyan);
      for(int i=0;i<SET_ROW_COUNT;i++){
        settingsLabel(i,b,sizeof b,wup);
        const bool sel=settingsSelect==i;
        mline(rows[i],b,sel?selFg:Color::White,sel?selBg:Color::Black);
      }
      mline(22,"Up/Down: select   Enter: open/change   Left/Right: adjust   Esc: back");
      break;
    }
    case M_BACKUP:
      drawBackupMenu();break;
    case M_RESTORE_BLOCKED:
      mline(4,configStoreReady?"Configuration restore could not be completed.":"Configuration flash storage could not be opened.",Color::BrightYellow);
      mline(6,"Host connections are blocked until a successful reboot.");
      mline(8,configStoreReady?"The restore journal is retained. Press Enter to retry by rebooting.":
        "Existing records have not been deliberately erased. Press Enter to reboot.");
      mline(10,"If it repeatedly fails, keep the external backup before erasing flash.");
      mline(22,"Enter: reboot and retry");break;
    case M_SYSTEM_INFO:
      drawSystemValues();break;
    case M_HELP:
      snprintf(b,sizeof b,"ESP3270 Version " ESP3270_VERSION_TEXT "  |  %s  |  Page %d/%d",
        helpPage==0?"CONNECTION MANAGER":helpPage==1?"3270 KEYBOARD":"SSH & SECURITY",helpPage+1,HELP_PAGES);
      mline(2,b,Color::BrightCyan);
      if(helpPage==0){
        mline(4,"Alt+F12              Open the manager from either terminal");
        mline(5,"Alt+Tab              Switch between live sessions");
        mline(6,"Up / Down            Select a slot, saved profile or action");
        mline(7,"Enter                Resume, reconnect, open or select");
        mline(8,"Backspace            Disconnect selected numbered slot");
        mline(9,"Escape               Resume last available terminal");
        mline(11,"Saved profile shortcuts (when administrator access is allowed)",Color::BrightCyan);
        mline(12,"E                    Edit selected connection");
        mline(13,"U                    Toggle auto-connect at startup");
        mline(14,"L                    Configure automatic login");
        mline(15,"R                    Forget selected SSH host key");
        mline(16,"W                    Open protected WiFi settings");
        mline(18,"Add/delete profiles under Settings. Slots keep their last successful host.");
        mline(19,"Optional WiFi recovery reconnects lost slots once; any key cancels.");
        mline(20,"Backup/restore is under Settings; USB export excludes all secrets.");
        mline(21,"System Information: overview and per-slot status; Left/Right switches.");
      }else if(helpPage==1){
        mline(4,"F1-F12 / Shift+F1-F12      PF1-PF12 / PF13-PF24");
        mline(5,"Enter / Right Ctrl        ENTER AID");
        mline(6,"Left Ctrl                 RESET / unlock keyboard");
        mline(7,"Escape                    CLEAR AID");
        mline(8,"Alt+1 / Alt+2 / Alt+3      PA1 / PA2 / PA3");
        mline(9,"PgUp / PgDn               PF7 / PF8");
        mline(10,"Shift+PgUp / Shift+PgDn   PF19 / PF20");
        mline(11,"Tab / Shift+Tab           Next / previous unprotected field");
        mline(12,"Home / End                First input field / erase EOF");
        mline(13,"Insert / Delete           Insert toggle / delete character");
        mline(14,"Arrow keys                Move cursor");
        mline(16,"3270 automatic login supports:",Color::BrightCyan);
        mline(17,"1. Username, Tab, password, Enter");
        mline(18,"2. Username, Enter, password, Enter");
        mline(20,"The host still controls all PF keys and its login screen.");
      }else{
        mline(4,"SSH: use normal shell keys, Ctrl+C, Tab and function keys.");
        mline(5,"Escape is sent to the shell, including Hercules console toggle.");
        mline(6,"Alt+F12 opens manager; Alt+Tab switches sessions.");
        mline(7,"Display themes do not modify SSH ANSI colors.");
        mline(9,"LOCAL SECURITY",Color::BrightCyan);
        mline(10,"Admin password, if enabled, locks Settings and E/U/L/R shortcuts.");
        mline(11,"Unlock Settings, then Esc back to allow changes.");
        mline(12,"Reset Security relocks administration without closing sessions.");
        mline(13,"Screen saver password is independent and does not reset admin access.");
        mline(15,"Connection security",Color::BrightCyan);
        mline(16,"TCP is unencrypted. TLS/SSH trust first use, then pin server identity.");
        mline(17,"First-use identity is not independently verified. Saved logins: local flash.");
        mline(19,"ESP3270 by Centar  |  TTGO VGA32 / ESP32");
        mline(20,"640x480 VGA  |  Two independent protocol sessions");
      }
      mline(22,"Left/Right or PgUp/PgDn: page   Enter: next   Esc/F1: return");
      break;
    case M_ADMIN: {
      if(adminPhase==ADMIN_OPTIONS){
        mline(3,passwordForSaver?"Screen saver password protection is ON":"Settings password protection is ON",Color::BrightCyan);
        const char* choices[3]={"Turn password protection OFF","Change password",passwordForSaver?"Back to Screen saver":"Back to Settings"};
        for(int i=0;i<3;i++)mline(6+i*2,choices[i],i==adminSelect?selFg:Color::White,i==adminSelect?selBg:Color::Black);
        mline(15,"Changing or disabling requires the current password.",Color::Cyan);
        mline(22,"Up/Down: select   Enter: choose   Esc: back");
        break;
      }
      if(adminPhase==ADMIN_UNLOCK)mline(3,"Settings locked. Enter admin password.",Color::BrightCyan);
      else if(adminPhase==ADMIN_NEW)mline(3,passwordForSaver?"Enter new screen saver password (8-64 characters)":"Enter new admin password (8-64 characters)",Color::BrightCyan);
      else if(adminPhase==ADMIN_REPEAT)mline(3,"Re-enter the new admin password",Color::BrightCyan);
      else mline(3,passwordForSaver?"Enter current screen saver password to continue":"Enter current admin password to continue",Color::BrightCyan);
      if(adminWorking){
        snprintf(b,sizeof b,(adminMigrating||adminRounds>ADMIN_ROUNDS)?"Checking older password... %u%%":"Processing password... %u%%",(unsigned)(adminDone*100U/adminRounds));
        mline(6,b,Color::BrightYellow);
      }else{
        char mask[ADMIN_MAX_LENGTH+3];memset(mask,'*',adminInputLen);mask[adminInputLen]='_';mask[adminInputLen+1]=0;
        snprintf(b,sizeof b,"> %s",mask);mline(6,b,Color::BrightGreen);
      }
      if(!passwordValid()&&passwordEnabled())mline(13,"Password record invalid. Erase flash and reflash to recover.",Color::BrightRed);
      else if(adminPhase==ADMIN_NEW||adminPhase==ADMIN_REPEAT){
        mline(13,"Forgotten password: erase all flash and reflash.",Color::BrightYellow);
        mline(14,"Recovery erases all saved connections and preferences.",Color::BrightYellow);
      }
      mline(22,"Enter: continue   Backspace: edit   Esc: cancel");
      break;
    }
    case M_SAVER: {
      mline(3,"Keyboard idle display protection",Color::BrightCyan);
      for(int i=0;i<SAVER_ROW_COUNT;i++){
        switch(i){
          case SAVER_ROW_ON:snprintf(b,sizeof b,"Screen saver       : %s",cfgSaverOn?"ON":"OFF");break;
          case SAVER_ROW_HOURS:snprintf(b,sizeof b,"Idle hours         : %02u",(unsigned)(cfgSaverMinutes/60));break;
          case SAVER_ROW_MINUTES:snprintf(b,sizeof b,"Idle minutes       : %02u",(unsigned)(cfgSaverMinutes%60));break;
          case SAVER_ROW_STYLE:snprintf(b,sizeof b,"Display style      : %s",saverStyleName());break;
          case SAVER_ROW_TEXT:snprintf(b,sizeof b,"Moving text        : %s >",cfgSaverText);break;
          case SAVER_ROW_PASSWORD:snprintf(b,sizeof b,"Screen saver password: %s >",saverPasswordEnabled?"ON":"OFF");break;
          case SAVER_ROW_PREVIEW:snprintf(b,sizeof b,"Preview selected style");break;
          case SAVER_ROW_BACK:snprintf(b,sizeof b,"Back to Settings");break;
        }
        mline(4+i*2,b,saverSelect==i?selFg:Color::White,saverSelect==i?selBg:Color::Black);
      }
      mline(19,"Timeout: 1 minute to 23 hours 59 minutes. Changes are saved.",Color::Cyan);
      mline(20,saverPasswordEnabled?"Sessions stay connected; wake requires the screen saver password.":"Sessions stay connected; a key restores the current screen.",Color::Cyan);
      mline(21,"Screen saver does not change administrator access.",Color::Cyan);
      mline(22,"Up/Down: select   Left/Right or Enter: change   Esc: back");
      break;
    }
    case M_ADD_TYPE: {
      mline(3,"Select the connection type",Color::BrightCyan);
      mline(6,"3270   - Mainframe terminal (TCP or TLS)",addTypeSelect==0?selFg:Color::White,addTypeSelect==0?selBg:Color::Black);
      mline(8,"SSH    - Interactive ANSI color shell",addTypeSelect==1?selFg:Color::BrightMagenta,addTypeSelect==1?selBg:Color::Black);
      snprintf(b,sizeof b,"3270 profiles: %d/%d   SSH profiles: %d/%d",connCount,MAXCONN,sshProfiles.count,MAX_SSH_PROFILES);
      mline(12,b,Color::Cyan);
      if(!sshAddAvailable())mline(14,"SSH unavailable, storage invalid, or all SSH profile slots used.",Color::BrightYellow);
      mline(22,"Up/Down: select   Enter: continue   Esc: cancel");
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
      const char* it[3] = {"Scan for WiFi networks", "Forget saved WiFi network", wifiFromSettings?"Back to Settings":"Back to connections"};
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
      if(ttarget==TG_SAVER_TEXT)mline(3,"Up to 32 printable characters. Clear text to restore ESP3270.",Color::Cyan);
      if (ttarget == TG_PASS) { snprintf(b, sizeof b, "Network: %s", pendSsid); mline(3, b, Color::BrightCyan); }
      if (ttarget == TG_SSH_USER || ttarget == TG_SSH_PASSWORD) {
        char endpoint[44]; formatEndpoint(endpoint, sizeof endpoint, sshAuthProfile.host, sshAuthProfile.port);
        if(ttarget==TG_SSH_USER)snprintf(b,sizeof b,"SSH: %s",endpoint);
        else snprintf(b,sizeof b,"SSH: %-20.20s %s",sshAuthProfile.user,endpoint);
        mline(3,b,Color::BrightCyan);
      }
      if(ttarget>=TG_LOGIN_USER){
        snprintf(b,sizeof b,"Auto-login: %.23s (%s)",loginEdit->identity.name,
          loginEdit->identity.kind==SLOT_RECALL_SSH?"SSH":loginEdit->identity.kind==SLOT_RECALL_TLS?"TLS":"TCP");
        mline(3,b,Color::BrightCyan);
      }
      if (ttarget == TG_CHOST || ttarget == TG_CPORT) { snprintf(b, sizeof b, "Name: %s", pendName); mline(3, b, Color::BrightCyan); }
      char disp[80]; int n = 0;
      for (int i = 0; i < tlen && n < 74; i++) disp[n++] = (tpass && !tshow) ? '*' : tbuf[i];
      disp[n++] = '_'; disp[n] = 0;
      snprintf(b, sizeof b, "> %s", disp);
      mline(5, b, Color::BrightGreen);
      mline(22, ttarget == TG_LOGIN_PASSWORD ? "Enter: Continue (masked)   Esc: Cancel" :
        ttarget == TG_SSH_PASSWORD ? "Enter: Authenticate   Esc: Cancel" :
        ttarget==TG_SSH_USER?"Enter: Continue   Esc: Cancel":
        tpass ? "Enter: OK   Esc: back   F2: show/hide password" : "Enter: OK   Esc: cancel");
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
    case M_LOGIN_SETUP: {
      snprintf(b,sizeof b,"Auto-login: %.23s",loginEdit->identity.name);mline(2,b,Color::BrightCyan);
      snprintf(b,sizeof b,"Endpoint: %.48s:%u",loginEdit->identity.host,(unsigned)loginEdit->identity.port);mline(3,b);
      snprintf(b,sizeof b,"Auto-login: %s",profileAutoLogin(csel)?"ON":"OFF");mline(5,b,Color::BrightGreen);
      if(loginEdit->identity.kind==SLOT_RECALL_SSH)mline(8,"E or Enter: set username and password (enable / replace)");
      else{
        mline(7,"Select login format (1/2 or Up/Down), then Enter to set credentials.");
        mline(8,"1  Username TAB Password ENTER",loginEdit->layout==LOGIN_TAB?selFg:Color::White,
              loginEdit->layout==LOGIN_TAB?selBg:Color::Black);
        mline(9,"2  Username ENTER Password ENTER",loginEdit->layout==LOGIN_ENTER?selFg:Color::White,
              loginEdit->layout==LOGIN_ENTER?selBg:Color::Black);
        mline(11,"Uses the host's focused fields; requires a hidden password field.");
        mline(12,"The selected method is applied only after saving.");
      }
      mline(10,"D: disable Auto-login and remove saved credentials");
      mline(13,"Passwords are stored in device flash; physical access is a risk.",Color::BrightYellow);
      if(loginEdit->identity.kind==SLOT_RECALL_TCP)mline(14,"WARNING: TCP sends credentials without encryption.",Color::BrightRed);
      mline(16,"Auto-connect is separate (U in connection manager).");
      mline(22,"Esc: return to connection manager");break;
    }
    case M_LOGIN_SAVE:
      mline(3,"Enable Auto-login for this profile?",Color::BrightCyan);
      snprintf(b,sizeof b,"Username / input: %.32s",loginEdit->username);mline(5,b);
      mline(6,"Password: (hidden)");
      if(loginEdit->identity.kind!=SLOT_RECALL_SSH)mline(8,loginMethodName(loginEdit->layout),Color::BrightCyan);
      mline(14,"Stored in device flash. Anyone with physical access may recover it.",Color::BrightYellow);
      if(loginEdit->identity.kind==SLOT_RECALL_TCP)mline(15,"TCP does not encrypt login credentials.",Color::BrightRed);
      mline(22,"Y: save and enable   Esc: cancel");break;
    case M_TLS_MODE:
      snprintf(b, sizeof b, "Host: %s:%u", pendHost, (unsigned)pendPort);
      mline(2, b, Color::BrightCyan);
      snprintf(b, sizeof b, "Transport: %s", pendTls ? "TLS (certificate pinning)" : "Plain TCP (unencrypted)");
      mline(5, b, Color::BrightGreen);
      snprintf(b,sizeof b,"Auto-connect at startup: %s",pendAuto?"ON":"OFF");
      mline(7,b,pendAuto?Color::BrightGreen:Color::Cyan);
      mline(10,"T or Left/Right: toggle TLS    U: toggle Auto-connect");
      if (pendTls) mline(12,"R: forget remembered certificate (for certificate renewal)",Color::BrightYellow);
      mline(22,"Enter: save   Esc: cancel");
      break;
    case M_SSH_AUTO:
      snprintf(b,sizeof b,"SSH: %.48s:%u",sshEditProfile.host,(unsigned)sshEditProfile.port);
      mline(2,b,Color::BrightCyan);
      snprintf(b,sizeof b,"Auto-connect at startup: %s",pendAuto?"ON":"OFF");
      mline(5,b,pendAuto?Color::BrightGreen:Color::Cyan);
      mline(8,"Auto-login: select the saved connection and press L to configure.");
      mline(22,"U or Left/Right: toggle Auto-connect   Enter: save   Esc: cancel");
      break;
    case M_TLS_FORGET:
      snprintf(b, sizeof b, "Forget certificate for %s:%u?", pendHost, (unsigned)pendPort);
      mline(3, b, Color::BrightYellow);
      mline(5, "This affects all connections to this exact endpoint.");
      mline(6, "The next TLS connection automatically pins a new certificate.");
      mline(8, "Y: forget certificate    Esc: cancel");
      break;
    case M_SSH_AUTH_WAIT: {
      if(sshSlotReserved(sshRequestedSlot)&&sshJobPending){
        SshSlotContext* q=sshSlots[sshRequestedSlot];
        const int phase=__atomic_load_n(&q->phase,__ATOMIC_ACQUIRE);
        snprintf(b,sizeof b,"SSH #%d: %s",sshRequestedSlot+1,(!q->secondSsh&&phase==SSH_PHASE_CONNECT)?"Connecting / key exchange":sshPhaseName(phase));
        mline(3,b,Color::BrightYellow);
        snprintf(b,sizeof b,"Elapsed: %lu seconds",(unsigned long)((millis()-q->queuedAt)/1000U));
        mline(5,b,Color::Cyan);
        if(q->secondSsh)mline(22,"Esc: Cancel second login   First SSH remains connected");
        else mline(22,"Please wait for the SSH worker.");
      }else mline(3,"Releasing SSH session...",Color::BrightYellow);
      break;
    }
    case M_SSH_ONLINE: {
      char endpoint[64]; formatEndpoint(endpoint, sizeof endpoint, sshAuthProfile.host, sshAuthProfile.port);
      mline(2, "SSH AUTHENTICATED", Color::BrightGreen);
      snprintf(b, sizeof b, "Host: %s", endpoint); mline(4, b);
      snprintf(b, sizeof b, "User: %s", sshAuthProfile.user); mline(5, b);
      mline(7, "The interactive ANSI color shell is online.");
      mline(8, "Keyboard input is sent directly to the remote shell.");
      mline(22, "Alt+F12: Connections");
      break;
    }
    case M_SSH_DELETE:
    case M_SSH_FORGET:
      if (sshProfileSelect >= 0 && sshProfileSelect < sshProfiles.count) {
        const SshProfile& p = sshProfiles.entries[sshProfileSelect];
        char endpoint[64]; formatEndpoint(endpoint, sizeof endpoint, p.host, p.port);
        snprintf(b, sizeof b, "%s: %.55s", mstate == M_SSH_DELETE ? "Delete profile" : "Forget host key", endpoint);
        mline(3, b, Color::BrightYellow);
        mline(5, mstate == M_SSH_DELETE ? "Saved host key is retained." :
          "Next SSH connection to this endpoint will auto-trust a new key.");
        mline(7, "Y: confirm   Esc: cancel");
      }
      break;
    case M_DELCONF:
      if (delIdx >= 0 && delIdx < connCount) {
        snprintf(b, sizeof b, "Delete '%s' (%s:%u)?", saved[delIdx].name, saved[delIdx].host, (unsigned)saved[delIdx].port);
        mline(3, b, Color::BrightYellow);
      }
      mline(5, "Press Y to delete, any other key to cancel.");
      break;
  }
  if(mstate==M_ADMIN){if(passwordMsg[0])mline(23,passwordMsg,Color::BrightYellow);}
  else if (mmsg[0]) mline(23, mmsg, Color::BrightYellow);
  if (mstate == M_SSH_ONLINE && sshSessionUsable()) {
    char endpoint[43]; formatEndpoint(endpoint, sizeof endpoint, sshAuthProfile.host, sshAuthProfile.port);
    snprintf(b, sizeof b, "SSH ONLINE   %s   Alt+F12:Menu", endpoint);
    mline(24, b, Color::BrightWhite, Color::Blue);
  } else if(telemetryMenu())drawUiFooter();
  else {
    snprintf(b, sizeof b, "%*s", 56, "ESP3270 by Centar - Version " ESP3270_VERSION_TEXT);
    mline(24, b, Color::Cyan);
  }
  if(cache){
    // Erase rows that disappeared (e.g. Reset Security or a transient error).
    const uint32_t stale=menuRowsValid&~menuRowsSeen;
    for(int row=0;row<25;row++)if(stale&(1UL<<row))mline(row,"");
    menuRowsValid&=~stale;
  }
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
      pendPort = (uint16_t)v;
      mstate = M_TLS_MODE;
      break;
    }
    case TG_SAVER_TEXT: {
      if(!adminAccessAllowed()){adminToManager();return;}
      const char* value=tlen?tbuf:SAVER_DEFAULT_TEXT;
      if(!saverTextValid(value)){snprintf(mmsg,sizeof mmsg,"Enter visible text or clear it to restore ESP3270");return;}
      if(strcmp(cfgSaverText,value)!=0){
        if(prefs.putString("savtext",value)!=strlen(value)){
          snprintf(mmsg,sizeof mmsg,"Could not save moving text; retry or cancel");return;
        }
        strlcpy(cfgSaverText,value,sizeof cfgSaverText);
      }
      tbuf[0]=0;tlen=0;
      saverLastInputAt=millis();mstate=M_SAVER;
      snprintf(mmsg,sizeof mmsg,"Moving text saved");
      break;
    }
    case TG_SSH_NAME:
      if (!tlen) return;
      strlcpy(sshEditProfile.name, tbuf, sizeof sshEditProfile.name);
      startText(TG_SSH_PROFILE_HOST, "SSH hostname or IPv4 address:", sshEditProfile.host, 63, false);
      break;
    case TG_SSH_PROFILE_HOST: {
      if (!validSshHost(tbuf)) { snprintf(mmsg, sizeof mmsg, "Invalid SSH hostname"); return; }
      strlcpy(sshEditProfile.host, tbuf, sizeof sshEditProfile.host);
      char pb[8]; snprintf(pb, sizeof pb, "%u", (unsigned)sshEditProfile.port);
      startText(TG_SSH_PROFILE_PORT, "SSH port (default 22):", pb, 5, false);
      break;
    }
    case TG_SSH_PROFILE_PORT: {
      int v = atoi(tbuf);
      if (v < 1 || v > 65535) { snprintf(mmsg, sizeof mmsg, "Invalid SSH port"); return; }
      sshEditProfile.port = (uint16_t)v;
      mstate=M_SSH_AUTO;
      break;
    }
    case TG_SSH_USER: {
      if(!validSshUser(tbuf)){snprintf(mmsg,sizeof mmsg,"Invalid SSH username");return;}
      // A trust probe may need the username for libssh options, but no
      // password is requested or sent until the server key is verified.
      strlcpy(sshAuthProfile.user,tbuf,sizeof sshAuthProfile.user);
      wipeSecret(tbuf,sizeof tbuf);tlen=0;tshow=false;
      sshAutoLoginRequested=false;
      continueSshLogin();
      break;
    }
    case TG_LOGIN_USER:
      if(!loginPrintable(tbuf,sizeof tbuf,loginEdit->identity.kind==SLOT_RECALL_SSH)){
        snprintf(mmsg,sizeof mmsg,"Enter a valid username or 3270 login input");return;
      }
      strlcpy(loginEdit->username,tbuf,sizeof loginEdit->username);
      startText(TG_LOGIN_PASSWORD,"Save password (masked):","",64,true);break;
    case TG_LOGIN_PASSWORD:
      if(!loginPrintable(tbuf,sizeof tbuf,false)){snprintf(mmsg,sizeof mmsg,"Password cannot be empty");return;}
      strlcpy(loginEdit->password,tbuf,sizeof loginEdit->password);
      wipeSecret(tbuf,sizeof tbuf);tlen=0;
      mstate=M_LOGIN_SAVE;
      break;
    case TG_SSH_PASSWORD:
      strlcpy(sshAuthPassword, tbuf, sizeof sshAuthPassword);
      wipeSecret(tbuf, sizeof tbuf); tlen = 0; tshow = false;
      startSshJob(SSH_JOB_AUTH);
      break;
  }
}

// TLS certificate pins use a 15-character NVS key, digest of host:port.
// Store the full endpoint as well, so even an NVS-key collision fails closed.
static bool tlsPinRecord(const char* host, uint16_t port, char key[16], char endpoint[80]) {
  snprintf(endpoint, 80, "%s:%u", host, (unsigned)port);
  uint8_t hash[32];
  if (mbedtls_sha256_ret((const uint8_t*)endpoint, strlen(endpoint), hash, 0) != 0) return false;
  key[0] = 't';
  for (int i = 0; i < 7; ++i) snprintf(key + 1 + 2*i, 3, "%02x", hash[i]);
  return true;
}
static bool tlsPinValue(const char* host, uint16_t port, const char* fingerprint,
                        char key[16], char value[146]) {
  char endpoint[80];
  if (!tlsPinRecord(host, port, key, endpoint) || strlen(fingerprint) != 64) return false;
  // The worker emits lowercase hex. Refuse malformed or incomplete hashes.
  for(const char* p=fingerprint;*p;++p){
    if(!((*p>='0'&&*p<='9')||(*p>='a'&&*p<='f')))return false;
  }
  snprintf(value, 146, "%s|%s", endpoint, fingerprint);
  return true;
}
// Main-loop only, after the worker returns the certificate and before
// sessionUp or any TN3270 negotiation. Existing records never get replaced.
static bool verifyOrSaveTlsPin() {
  char key[16], value[146];
  if(!tlsPinValue(cfgHost,cfgPort,tlsFp,key,value)){
    snprintf(tlsErr,sizeof tlsErr,"TLS certificate fingerprint error - refused");
    return false;
  }
  if(!prefs.isKey(key)){
    // Trust on first use. Confirm the record was written and read back
    // exactly, or the caller will close the unapproved connection.
    if(prefs.isKey(key)||!prefs.putString(key,value)||prefs.getString(key,"")!=value){
      snprintf(tlsErr,sizeof tlsErr,"Could not save TLS certificate pin - refused");
      return false;
    }
    ESP3270_LOGL("TLS: first-use certificate accepted and saved");
    return true;
  }
  if(prefs.getString(key,"")!=value){
    ESP3270_LOGF("TLS certificate mismatch for %s:%u: %s\n",cfgHost,(unsigned)cfgPort,tlsFp);
    snprintf(tlsErr,sizeof tlsErr,"TLS certificate changed - refused; edit host, R to reset");
    return false;
  }
  return true;
}
static bool tlsForgetPin() {
  if(!adminAccessAllowed())return false;
  char key[16], endpoint[80];
  if (!tlsPinRecord(pendHost, pendPort, key, endpoint)) return false;
  if (!prefs.isKey(key)) return true;
  String old = prefs.getString(key, "");
  // If the old key belongs to another endpoint (collision), do not remove it.
  size_t n = strlen(endpoint);
  if (!old.startsWith(endpoint) || old.length() != n + 65 || old[n] != '|') return false;
  return prefs.remove(key);
}
static void saveEditedConnection() {
  if(!adminAccessAllowed())return;
  if (editIdx < 0 && connCount >= MAXCONN) return;
  const bool adding = editIdx < 0;
  const int idx = adding ? connCount : editIdx;
  SavedConn old = saved[idx];
  if(!adding&&(strcmp(old.name,pendName)||strcasecmp(old.host,pendHost)||old.port!=pendPort||old.tls!=pendTls)){
    if(!forgetProfileLogin(idx)){snprintf(mmsg,sizeof mmsg,"Could not remove old Auto-login; edit cancelled");return;}
  }
  SavedConn* c = &saved[idx];
  if (adding) ++connCount;
  strlcpy(c->name, pendName, sizeof c->name);
  strlcpy(c->host, pendHost, sizeof c->host);
  c->port = pendPort; c->tls = pendTls;
  if (!saveConns()) {
    saved[idx] = old;
    if (adding) --connCount;
    snprintf(mmsg, sizeof mmsg, "Flash save failed - connection not confirmed; retry");
    return;
  }
  csel = idx;
  if(!setProfileAutoConnect(idx,pendAuto))snprintf(mmsg,sizeof mmsg,"Profile saved; Auto-connect setting could not be saved");
  else snprintf(mmsg,sizeof mmsg,"Saved %s [%s] Auto-connect %s",c->name,c->tls?"TLS":"TCP",pendAuto?"ON":"OFF");
  profileEditorReturn();
}

// ---- keys ----
static void menuKey(const VirtualKeyItem& k) {
  // During authentication/probes the result is worker-owned. A live shell
  // can coexist with the connection manager and independent TN3270 actions.
  if(sshWorkerBusy&&!sshSessionUsable()&&!(mstate==M_SSH_AUTH_WAIT&&pendingSecondSsh()))return;
  menuDirty = true;
  if(mstate==M_ADMIN&&!adminWorking)passwordMsg[0]=0;
  if (mstate != M_CONNECTING) mmsg[0] = 0;
  bool enter = (k.vk == VK_RETURN || k.vk == VK_KP_ENTER);
  bool hot = (KALT(k) && k.vk == VK_F12);

  switch (mstate) {
    case M_DELETE_PICK: {
      const int profiles=connectionProfileCount();
      if(k.vk==VK_ESCAPE||hot||!profiles)profileEditorReturn();
      else if(k.vk==VK_UP)csel=(csel+profiles-1)%profiles;
      else if(k.vk==VK_DOWN)csel=(csel+1)%profiles;
      else if(enter)deleteConnectionSelection(csel);
      break;
    }
    case M_CONN: {
      const int profiles=connectionProfileCount();
      csel=clampConnectionSelection(csel);
      if(k.vk==VK_F1&&!KALT(k)&&!k.CTRL){helpPage=0;mstate=M_HELP;break;}
      if (k.vk == VK_ESCAPE || hot) { closeMenu(); return; }
      // Numbered rows are stable even when a session closes. Backspace never
      // deletes a saved profile or disconnects a different numbered slot.
      const int slot=selectedSessionSlot(csel);
      if(k.vk==VK_BACKSPACE){
        if(slot<0)snprintf(mmsg,sizeof mmsg,"Select a numbered session to disconnect");
        else if(slotLive(slot))disconnectSlot(slot);
        else snprintf(mmsg,sizeof mmsg,"Session %d is not active",slot+1);
        break;
      }
      if(enter&&slot>=0){
        if(slotLive(slot))resumeSlot(slot);
        else reconnectSlot(slot);
        return;
      }
      if (k.vk == VK_UP) csel = moveConnectionSelection(csel,-1);
      else if (k.vk == VK_DOWN) csel = moveConnectionSelection(csel,1);
      else if (k.ASCII == 'a' || k.ASCII == 'A') snprintf(mmsg,sizeof mmsg,"Add connection is now under Settings");
      else if(profileShortcutKey(k.ASCII)){
        if(!profileShortcutsAllowed(csel)){
          if(adminEnabled&&csel>=0&&csel<profiles)
            snprintf(mmsg,sizeof mmsg,"Profile changes locked by admin password");
        }else{
          switch(k.ASCII){
            case 'e':case 'E':editConnectionSelection(csel);break;
            case 'u':case 'U':toggleProfileAutoConnect(csel);break;
            case 'l':case 'L':openLoginEditor(csel);break;
            case 'r':case 'R':
              if(isSshSelection(csel)){sshProfileSelect=csel-connCount;mstate=M_SSH_FORGET;}
              break;
          }
        }
      }
      else if (k.vk == VK_DELETE || k.ASCII == 'd' || k.ASCII == 'D') snprintf(mmsg,sizeof mmsg,"Delete connection is now under Settings");
      else if (k.ASCII == 'w' || k.ASCII == 'W') requestSettings(true);
      else if (enter) {
        if (csel >= 0 && csel < profiles) { connectConnectionSelection(csel); return; }
        switch(connectionMenuAction(csel)){
          case C_MENU_SETTINGS:requestSettings(false);break;
          case C_MENU_RESET_SECURITY:if(resetSecurityAvailable())resetAdminSecurity();break;
          case C_MENU_SYSTEM_INFO:systemInfoPage=0;mstate=M_SYSTEM_INFO;break;
          case C_MENU_HELP:helpPage=0;mstate=M_HELP;break;
        }
      }
      break;
    }

    case M_BACKUP:
      backupMenuKey(k,enter,hot);break;
    case M_RESTORE_BLOCKED:
      if(enter)ESP.restart();break;
    case M_SYSTEM_INFO:
      if(enter||k.vk==VK_ESCAPE||hot)mstate=M_CONN;
      else if(k.vk==VK_LEFT||k.vk==VK_RIGHT||k.vk==VK_PAGEUP||k.vk==VK_PAGEDOWN)
        systemInfoPage=1-systemInfoPage;
      break;
    case M_HELP:
      if(k.vk==VK_ESCAPE||hot||k.vk==VK_F1)mstate=M_CONN;
      else if(k.vk==VK_LEFT||k.vk==VK_PAGEUP)helpPage=(helpPage+HELP_PAGES-1)%HELP_PAGES;
      else if(enter||k.vk==VK_RIGHT||k.vk==VK_PAGEDOWN)helpPage=(helpPage+1)%HELP_PAGES;
      break;
    case M_ADMIN:
      adminKey(k,enter,hot);break;
    case M_SETTINGS: {
      if(!adminAccessAllowed()){requestSettings(false);break;}
      if(k.vk==VK_ESCAPE||hot){flushSettings();adminToManager();break;}
      if(k.vk==VK_UP){settingsSelect=(settingsSelect+SET_ROW_COUNT-1)%SET_ROW_COUNT;break;}
      if(k.vk==VK_DOWN){settingsSelect=(settingsSelect+1)%SET_ROW_COUNT;break;}
      const bool left=k.vk==VK_LEFT,right=k.vk==VK_RIGHT,adjust=left||right;
      if(!enter&&!adjust)break;
      switch(settingsSelect){
        case SET_ROW_RECOVERY:
          if(enter){cfgAutoRecover=!cfgAutoRecover;cancelRecoveryPlan();queueSettingsSave();
            snprintf(mmsg,sizeof mmsg,"WiFi recovery %s",cfgAutoRecover?"ON":"OFF");}
          break;
        case SET_ROW_BACKUP:
          if(enter)openBackupMenu();
          break;
        case SET_ROW_WIFI:
          if(enter)enterWifiSettings();
          break;
        case SET_ROW_SIZE:
          if(enter){
            cfgRows=(cfgRows==24)?32:(cfgRows==32)?43:24;
            queueSettingsSave();
            snprintf(mmsg,sizeof mmsg,"Screen size takes effect with the next connection");
          }
          break;
        case SET_ROW_FONT:
          cfgFont=(cfgFont+(left?2:1))%3;
          queueSettingsSave();layoutFonts();applyFont(true);
          snprintf(mmsg,sizeof mmsg,"Display font: %s",fontName());
          break;
        case SET_ROW_THEME:
          cfgTheme=(cfgTheme+(left?THEME_COUNT-1:1))%THEME_COUNT;
          queueSettingsSave();
          snprintf(mmsg,sizeof mmsg,"Display theme: %s",themeName());
          break;
        case SET_ROW_ALARM:
          if(adjust){
            adjustVolumePercent(cfgBellVolume,right?1:-1);
            queueSettingsSave();startChime();
            snprintf(mmsg,sizeof mmsg,"Bell volume: %u%%",(unsigned)cfgBellVolume);
          }else{
            cfgAlarm=cfgAlarm?0:1;
            queueSettingsSave();if(!cfgAlarm)startChime();
            snprintf(mmsg,sizeof mmsg,cfgAlarm?"Alarm: the screen will flash":"Alarm: bell on");
          }
          break;
        case SET_ROW_CLICK:
          if(adjust){
            adjustVolumePercent(cfgKeyClickVolume,right?1:-1);
            queueSettingsSave();previewKeyClick();
            snprintf(mmsg,sizeof mmsg,"Key click volume: %u%%",(unsigned)cfgKeyClickVolume);
          }else{
            cfgKeyClick=!cfgKeyClick;queueSettingsSave();
            snprintf(mmsg,sizeof mmsg,"Key click %s",cfgKeyClick?"on":"off");
          }
          break;
        case SET_ROW_FREQ:
          if(left)cfgKeyClickHz=(cfgKeyClickHz<=100)?2000:(uint16_t)(cfgKeyClickHz-50);
          else cfgKeyClickHz=(cfgKeyClickHz>=2000)?100:(uint16_t)(cfgKeyClickHz+50);
          queueSettingsSave();previewKeyClick();
          snprintf(mmsg,sizeof mmsg,"Key click frequency: %u Hz",(unsigned)cfgKeyClickHz);
          break;
        case SET_ROW_DURATION:
          if(left)cfgKeyClickMs=(cfgKeyClickMs<=2)?20:(uint8_t)(cfgKeyClickMs-1);
          else cfgKeyClickMs=(cfgKeyClickMs>=20)?2:(uint8_t)(cfgKeyClickMs+1);
          queueSettingsSave();previewKeyClick();
          snprintf(mmsg,sizeof mmsg,"Key click duration: %u ms",(unsigned)cfgKeyClickMs);
          break;
        case SET_ROW_CLOCK:
          cfgClockZone=(cfgClockZone+CLOCK_ZONE_COUNT+(left?-1:1))%CLOCK_ZONE_COUNT;
          clockApplyZone();queueSettingsSave();
          snprintf(mmsg,sizeof mmsg,"Clock time zone: %s",clockZones[cfgClockZone].label);
          break;
        case SET_ROW_CLOCK_FORMAT:
          cfgClock12Hour=!cfgClock12Hour;
          clockSampleAt=0;clockService();queueSettingsSave();
          snprintf(mmsg,sizeof mmsg,"Clock format: %s",cfgClock12Hour?"12-hour (AM/PM)":"24-hour");
          break;
        case SET_ROW_SAVER:
          if(enter){mstate=M_SAVER;saverSelect=0;}
          break;
        case SET_ROW_ADMIN:
          if(enter)adminOpenOptions(false);
          break;
        case SET_ROW_ADD:
          if(enter)beginAddConnection();
          break;
        case SET_ROW_DELETE:
          if(enter){
            if(!connectionProfileCount())snprintf(mmsg,sizeof mmsg,"No connections to delete");
            else {profileFromSettings=true;mstate=M_DELETE_PICK;csel=0;}
          }
          break;
        case SET_ROW_BACK:
          if(enter){flushSettings();adminToManager();}
          break;
      }
      break;
    }

    case M_SAVER: {
      if(k.vk==VK_ESCAPE||hot){flushSettings();mstate=M_SETTINGS;break;}
      if(k.vk==VK_UP)saverSelect=(saverSelect+SAVER_ROW_COUNT-1)%SAVER_ROW_COUNT;
      else if(k.vk==VK_DOWN)saverSelect=(saverSelect+1)%SAVER_ROW_COUNT;
      else if(enter||k.vk==VK_LEFT||k.vk==VK_RIGHT){
        const int direction=k.vk==VK_LEFT?-1:1;
        if(saverSelect==SAVER_ROW_ON)cfgSaverOn=!cfgSaverOn;
        else if(saverSelect==SAVER_ROW_HOURS)saverAdjustTime(true,direction);
        else if(saverSelect==SAVER_ROW_MINUTES)saverAdjustTime(false,direction);
        else if(saverSelect==SAVER_ROW_STYLE)cfgSaverStyle=(cfgSaverStyle+SAVER_STYLE_COUNT+direction)%SAVER_STYLE_COUNT;
        else if(saverSelect==SAVER_ROW_TEXT){
          if(enter&&adminAccessAllowed())startText(TG_SAVER_TEXT,"Edit moving screen saver text:",cfgSaverText,SAVER_TEXT_MAX,false);
          break;
        }
        else if(saverSelect==SAVER_ROW_PASSWORD){if(enter)adminOpenOptions(true);break;}
        else if(saverSelect==SAVER_ROW_PREVIEW){
          if(enter){
            if(saverMayStart(true)){
              flushSettings();
              saverBlockedKey=int(k.vk);saverBlockedAt=millis();
              saverStart();
            }else snprintf(mmsg,sizeof mmsg,"Preview unavailable during login or connection setup");
          }
          break;
        }else if(saverSelect==SAVER_ROW_BACK){if(enter){flushSettings();mstate=M_SETTINGS;}break;}
        saverLastInputAt=millis();queueSettingsSave();
      }
      break;
    }
    case M_ADD_TYPE:
      if(k.vk==VK_ESCAPE||hot)profileEditorReturn();
      else if(k.vk==VK_UP||k.vk==VK_DOWN||k.vk==VK_LEFT||k.vk==VK_RIGHT)addTypeSelect=1-addTypeSelect;
      else if(enter){
        if(addTypeSelect==0)beginEdit(-1);
        else if(sshAddAvailable())beginSshProfileEdit(-1);
        else snprintf(mmsg,sizeof mmsg,"SSH unavailable or profile list full");
      }
      break;
    case M_WIFI:
      if (k.vk == VK_ESCAPE || hot) leaveWifiSettings();
      else if (k.vk == VK_UP) msel = (msel + 2) % 3;
      else if (k.vk == VK_DOWN) msel = (msel + 1) % 3;
      else if (enter) {
        switch (msel) {
          case 0: startScan(); break;
          case 1:
            if(tnActiveCount()||sshWorkerBusy){snprintf(mmsg,sizeof mmsg,"Disconnect all sessions first");break;}
            cfgSsid[0] = 0; cfgPass[0] = 0;
            prefs.remove("ssid"); prefs.remove("pass");
            WiFi.disconnect();
            snprintf(mmsg, sizeof mmsg, "Saved WiFi network forgotten");
            break;
          case 2: leaveWifiSettings(); break;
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
      if (k.vk == VK_ESCAPE || (hot && (ttarget >= TG_SSH_NAME||profileFromSettings||ttarget==TG_SAVER_TEXT))) {
        if(ttarget==TG_SAVER_TEXT){tbuf[0]=0;tlen=0;mstate=M_SAVER;break;}
        if(profileFromSettings){profileEditorReturn();break;}
        if(ttarget>=TG_LOGIN_USER)clearLoginEditor();
        if (ttarget == TG_SSH_PASSWORD || ttarget == TG_SSH_USER) {
          sshAutoLoginRequested=false;
          wipeSecret(tbuf, sizeof tbuf); tlen = 0; wipeSecret(sshAuthPassword,sizeof sshAuthPassword);
          wipeSecret(sshAuthProfile.user,sizeof sshAuthProfile.user);
        }
        mstate = ttarget >= TG_SSH_NAME ? M_CONN :
          (ttarget == TG_PASS || ttarget == TG_SSID) ? M_SCAN : M_CONN;
      }
      else if (enter) finishText();
      else if (k.vk == VK_BACKSPACE) { if (tlen) tbuf[--tlen] = 0; }
      else if (k.vk == VK_F2 && tpass && ttarget != TG_SSH_PASSWORD && ttarget != TG_LOGIN_PASSWORD) tshow = !tshow;
      else if (!k.CTRL && !KALT(k) && k.ASCII >= 0x20 && k.ASCII < 0x7F && tlen < tmaxLen) {
        if ((ttarget == TG_CPORT || ttarget == TG_SSH_PROFILE_PORT) && (k.ASCII < '0' || k.ASCII > '9')) break;
        tbuf[tlen++] = k.ASCII; tbuf[tlen] = 0;
      }
      break;

    case M_SCANNING:
      if (k.vk == VK_ESCAPE) { WiFi.scanDelete(); mstate = M_WIFI; }
      break;

    case M_CONNECTING:
      if (k.vk == VK_ESCAPE) {
        WiFi.disconnect(); netLastTry = 0; wifiRetryMs = 15000;
        mstate = M_WIFI; snprintf(mmsg, sizeof mmsg, "Cancelled");
      }
      break;

    case M_LOGIN_SETUP:
      if(k.vk==VK_ESCAPE||hot){clearLoginEditor();mstate=M_CONN;}
      else if(loginEdit->identity.kind!=SLOT_RECALL_SSH&&
          (k.ASCII=='1'||k.ASCII=='2'||k.vk==VK_UP||k.vk==VK_DOWN||k.vk==VK_LEFT||k.vk==VK_RIGHT)){
        if(k.ASCII=='1')loginEdit->layout=LOGIN_TAB;
        else if(k.ASCII=='2')loginEdit->layout=LOGIN_ENTER;
        else loginEdit->layout=loginEdit->layout==LOGIN_TAB?LOGIN_ENTER:LOGIN_TAB;
      }else if(enter||k.ASCII=='e'||k.ASCII=='E'){
        startText(TG_LOGIN_USER,loginEdit->identity.kind==SLOT_RECALL_SSH?"Saved SSH username:":"Saved 3270 username:","",32,false);
      }else if(k.ASCII=='d'||k.ASCII=='D'){
        if(eraseLogin(loginEdit->identity)){
          cancelMatchingTnLogins(loginEdit->identity);clearLoginEditor();mstate=M_CONN;
          snprintf(mmsg,sizeof mmsg,"Auto-login OFF; saved credentials removed");
        }else snprintf(mmsg,sizeof mmsg,"Could not remove Auto-login");
      }
      break;
    case M_LOGIN_SAVE:
      if(k.vk==VK_ESCAPE||hot){clearLoginEditor();mstate=M_CONN;}
      else if(k.ASCII=='y'||k.ASCII=='Y'){
        SlotRecall id{};
        if(loginIdentity(csel,id)&&startupIdentityEquals(id,loginEdit->identity)&&saveLogin(*loginEdit)){
          cancelMatchingTnLogins(loginEdit->identity);clearLoginEditor();mstate=M_CONN;
          snprintf(mmsg,sizeof mmsg,"Auto-login ON; credentials saved");
        }else snprintf(mmsg,sizeof mmsg,"Could not save Auto-login; retry or cancel");
      }
      break;
    case M_TLS_MODE:
      if (k.vk == VK_ESCAPE || hot) profileEditorReturn();
      else if (enter) saveEditedConnection();
      else if (k.ASCII == 'u' || k.ASCII == 'U') toggleEditorAutoConnect(editIdx);
      else if (k.ASCII == 't' || k.ASCII == 'T' || k.vk == VK_LEFT || k.vk == VK_RIGHT || k.ASCII == ' ') pendTls = !pendTls;
      else if (pendTls && (k.ASCII == 'r' || k.ASCII == 'R')) mstate = M_TLS_FORGET;
      break;

    case M_TLS_FORGET:
      if (k.ASCII == 'y' || k.ASCII == 'Y') {
        snprintf(mmsg, sizeof mmsg, "%s", tlsForgetPin() ? "Certificate forgotten - next connection will auto-trust" : "Could not forget certificate");
        mstate = M_TLS_MODE;
      } else if (k.vk == VK_ESCAPE || hot) mstate = M_TLS_MODE;
      break;
    case M_SSH_AUTO:
      if(k.vk==VK_ESCAPE||hot)profileEditorReturn();
      else if(enter)commitSshProfileEdit();
      else if(k.ASCII=='u'||k.ASCII=='U'||k.vk==VK_LEFT||k.vk==VK_RIGHT||k.ASCII==' ')
        toggleEditorAutoConnect(sshEditIndex>=0?connCount+sshEditIndex:-1);
      break;

    case M_SSH_DELETE:
    case M_SSH_FORGET:
      if (k.ASCII == 'y' || k.ASCII == 'Y') {
        if (mstate == M_SSH_DELETE) deleteSelectedSshProfile();
        else if (sshProfileSelect >= 0 && sshProfileSelect < sshProfiles.count) {
          const SshProfile& p = sshProfiles.entries[sshProfileSelect];
          snprintf(mmsg, sizeof mmsg, "%s", forgetSshPin(p.host, p.port) ?
             "SSH host key forgotten; next connection will auto-trust" : "Unable to forget SSH host key");
        }
        profileEditorReturn();
      } else if (k.vk == VK_ESCAPE || hot) profileEditorReturn();
      break;
    case M_SSH_AUTH_WAIT:
      if(pendingSecondSsh()&&(k.vk==VK_ESCAPE||hot))cancelSecondSsh("Login cancelled");
      break;
    case M_SSH_ONLINE:
      break;
    case M_DELCONF:
      if(!adminAccessAllowed()){adminToManager();break;}
      if (k.ASCII == 'y' || k.ASCII == 'Y') {
        if (delIdx >= 0 && delIdx < connCount) {
          if(!forgetProfileLogin(delIdx)){snprintf(mmsg,sizeof mmsg,"Could not remove Auto-login; delete cancelled");break;}
          for (int i = delIdx; i < connCount - 1; i++) saved[i] = saved[i + 1];
          connCount--;
          saveConns();
          setProfileAutoConnect(-1,false);
          if (lastConn == delIdx) lastConn = -1; else if (lastConn > delIdx) lastConn--;
          prefs.putChar("last", (int8_t)lastConn);
          snprintf(mmsg, sizeof mmsg, "Deleted");
        }
        profileEditorReturn();
      } else if (k.vk == VK_ESCAPE || hot || enter || (k.ASCII >= 0x20 && k.ASCII < 0x7F)) {
        profileEditorReturn();
      }
      break;
  }
}

static void menuTick() {
  adminGuard();if(!saverActive)adminTick();
  serviceBackupMenu();
  if ((!sshWorkerBusy||sshSessionUsable()) && settingsPending && millis() - settingsChangedAt >= 1500) flushSettings();
  static uint32_t lastSig = 0;
  if (mstate == M_CONN || mstate == M_WIFI || mstate == M_SETTINGS) { // redraw when WiFi/session state changes
    uint32_t sig=(uint32_t)WiFi.status()|(sshSessionUsable()?0x100:0)|(anySshClosing()?0x200:0);
    for(int i=0;i<SESSION_SLOTS;i++){sig|=((tnSlots[i].up?1U:0U)|(tnOccupied(i)?2U:0U))<<(12+2*i);sig|=((sshSlotUsable(i)?1U:0U)|(sshSlotReserved(i)?2U:0U))<<(16+2*i);}
    if (sig != lastSig) { lastSig = sig; menuDirty = true; }
  }
  if (mstate == M_SCANNING) {
    int n = WiFi.scanComplete();
    bool rescued = false;
    if (n == WIFI_SCAN_FAILED) {
      ESP3270_LOGF("WiFi scan: Arduino reports failure after %lu ms, trying to read the results from the driver\n",
                    (unsigned long)(millis() - scanStart));
      rescued = rescueScan();
    }
    if (rescued) {
      // list was built straight from the driver's results
    } else if ((n == 0 || n == WIFI_SCAN_FAILED) && scanStage < 2) {   // nothing found / driver error: restart the radio and retry
      ESP3270_LOGF("WiFi scan: result %d at stage %d, restarting the WiFi driver\n", n, scanStage);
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
      if(wifiFromSettings)snprintf(mmsg,sizeof mmsg,"Connected to %s",cfgSsid);
      else snprintf(mmsg,sizeof mmsg,"Connected to %s - select a connection",cfgSsid);
      leaveWifiSettings();menuDirty=true;
      // First-time WiFi setup returns to the connection manager; no implicit host login.
    } else if (el > 20000 || (el > 2500 && (st == WL_CONNECT_FAILED || st == WL_NO_SSID_AVAIL))) {
      WiFi.disconnect(); netLastTry = 0; wifiRetryMs = 15000;
      if (pendPass[0]) startText(TG_PASS, "Password:", pendPass, 63, true);
      else mstate = M_SCAN;
      snprintf(mmsg, sizeof mmsg, "Could not connect - check the password and signal");
      menuDirty = true;
    } else if (millis() - lastMenuDraw > 500) menuDirty = true;
  }
  static int lastSshWaitPhase=-1;
  if(mstate==M_SSH_AUTH_WAIT&&sshSlotReserved(sshRequestedSlot)){
    int phase=__atomic_load_n(&sshSlots[sshRequestedSlot]->phase,__ATOMIC_ACQUIRE);
    if(phase!=lastSshWaitPhase||millis()-lastMenuDraw>=1000U)menuDirty=true;
    lastSshWaitPhase=phase;
  }else lastSshWaitPhase=-1;
  if(menuMode&&!saverActive){
    if(menuDirty){lastMenuDraw=millis();drawMenu();}
    else if(telemetryMenu()&&(uint32_t)(millis()-uiFooterAt)>=2000U){
      // Refresh telemetry rows only; do not clear/repaint the whole menu.
      if(mstate==M_SYSTEM_INFO)drawSystemValues();
      drawUiFooter();
    }
  }
}

// ---------------------------------------------------------------------------
// Network service
// ---------------------------------------------------------------------------
static void wifiService() {
  if (!cfgSsid[0]) return;
  if (WiFi.status() == WL_CONNECTED) {
    netLastTry = 0; wifiRetryMs = 15000;
    return;
  }
  uint32_t now = millis();
  if (netLastTry && (uint32_t)(now - netLastTry) < wifiRetryMs) return;
  if (netLastTry) wifiRetryMs = min(wifiRetryMs * 2U, (uint32_t)60000);
  netLastTry = now ? now : 1;
  ESP3270_LOGF("WiFi: connecting to saved network (retry interval %lu ms)\n", (unsigned long)wifiRetryMs);
  WiFi.disconnect();
  configureWifiRadio();
  WiFi.begin(cfgSsid, cfgPass[0] ? cfgPass : nullptr);
}

// A background 3270 closure must not change the SSH display or steal an
// SSH password/trust prompt. The menu and SSH OIA reflect the next state.
static void report3270Closed(){
  if(!menuMode&&!foregroundSsh&&tn==tnView)openMenu();
  else if(menuMode&&mstate==M_CONN)menuDirty=true;
  sshStatusDirty=true;
}
// A lost TCP session must not be resumed or replayed after WiFi returns.
static void wifiSessionLost() {
  if (!sessionUp || WiFi.status() == WL_CONNECTED) return;
  if(cfgTls&&tlsLentToSsh&&!tlsSharedReady)return; // defer until worker is responsive
  tn->lastCloseCause=TN_CLOSE_WIFI;
  queueWifiRecovery(tnIndex());
  ESP3270_LOGF("net: %s #%d WiFi lost\n",cfgTls?"TLS":"TCP",tnIndex()+1);
  netStop();
  sessionUp = false; sessionWanted = false;
  kbLocked = true; insertMode = false;
  netLastTry = 0; wifiRetryMs = 15000;
  ESP3270_LOGL("net: WiFi lost; host session closed");
  setStatus("OFFLINE");
  report3270Closed();
  snprintf(mmsg,sizeof mmsg,recoveryQueued(tnIndex())?
    "WiFi lost - automatic recovery queued; any key cancels":
    "WiFi lost - reconnecting; select host again when ready");
}

// Connect directly using TLS, then check the leaf certificate before any 3270
// negotiation or user data. A new endpoint is pinned and verified in place.
static bool connectTls() {
  tlsErr[0] = 0; tlsFp[0] = 0;
  if(tlsLentToSsh)tlsOwner=tn; // single TLS slot shared with SSH
  const bool secondTls=otherTlsAlive(tnIndex());
  if(secondTls&&(!havePsram||!tlsPsramAllocator)){
    strlcpy(tlsErr,"Two TLS sessions need PSRAM TLS allocator",sizeof tlsErr);return false;
  }
  // Temporarily release optional caches, even if external, to maximize
  // contiguous available memory. Restore them after certificate verification.
  releaseRecord();
  releasePaintCache();
  ESP3270_LOGF("TLS before handshake: internal=%u largest=%u, PSRAM free=%u, allocator=%s, VGA=%dx%d, rows=%d\n",
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
    (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT),
    tlsPsramAllocator ? "PSRAM-first" : "SDK default",
    display.getViewPortWidth(), display.getViewPortHeight(), ROWS);
  // With a live SSH shell, use its existing shared crypto worker. Check
  // headroom again before the worker performs the blocking TLS handshake.
  if(sshSessionUsable()){
    if(!canStartTlsWithSsh()){
      strlcpy(tlsErr,"TLS cannot attach to active SSH worker",sizeof tlsErr);return false;
    }
    if(!slotHeapAdmission(false,true)){
      strlcpy(tlsErr,mmsg,sizeof tlsErr);return false;
    }
  }
  if(secondTls&&!slotHeapAdmission(false,true)){
    strlcpy(tlsErr,mmsg,sizeof tlsErr);return false;
  }
  // Allocation remains PSRAM-first. The socket and cryptography run on
  // the other core, including the handshake and certificate fingerprint.
  if (!ensureTlsWorker()) {
    snprintf(tlsErr, sizeof tlsErr, "Not enough internal RAM for TLS worker task");
    return false;
  }
  TlsJob job(TJOB_CONNECT,tnIndex()); job.host = cfgHost; job.port = cfgPort;
  const bool submitted=submitTlsJob(&job);
  if (!submitted || job.result != 1) {
    if(!submitted){
      strlcpy(tlsErr,"TLS request could not be submitted to worker",sizeof tlsErr);
    }else if(job.result==-2){
      strlcpy(tlsErr,job.detail,sizeof tlsErr);
    }else if (job.result == -1) {
      snprintf(tlsErr, sizeof tlsErr, "TLS peer certificate unavailable - refused");
    } else {
      ESP3270_LOGF("TLS failed: %d %s; internal=%u largest=%u PSRAM free=%u allocator=%s\n",
        job.error, job.detail,
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT),
        tlsPsramAllocator ? "PSRAM-first" : "SDK default");
      snprintf(tlsErr, sizeof tlsErr, "TLS handshake failed (%d), internal %uK", job.error,
        (unsigned)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)/1024));
    }
    tlsSocketAlive = false;
    return false;
  }
  ESP3270_LOGF("TLS handshake complete: internal=%u PSRAM free=%u\n",
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
  strlcpy(tlsFp, job.fingerprint, sizeof tlsFp);
  if(!verifyOrSaveTlsPin()){
    netStop();
    return false;
  }
  // With PSRAM restore full 16 KB receive capacity immediately; on a
  // RAM-constrained board start smaller and grow only if needed.
  bool bufferOk=false;
  if(tnActiveCount()>1||sshSessionUsable()){
    uint8_t* p=(uint8_t*)heap_caps_realloc(rec,REC_MAX,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
    if(p){rec=p;recCapacity=REC_MAX;bufferOk=true;}
  }else{
    if(havePsram&&heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT)>=REC_MAX)reserveRecord(REC_MAX);
    bufferOk=reserveRecord(2048);
  }
  if (!bufferOk) {
    snprintf(tlsErr, sizeof tlsErr, "TLS connected but insufficient memory for receive buffer");
    netStop();
    return false;
  }
  // Restore cell-level rendering only if there is enough RAM for the maximum
  // receive buffer plus breathing room for WiFi/TLS. Otherwise use row hashes.
  if(sshSessionUsable()||tnActiveCount()>1)ensureDualPaintCache();
  else if ((havePsram && heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) >= (size_t)(MAXN * 3 + 1024)) ||
      heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) > (size_t)(MAXN * 3 + REC_MAX + 12288)) ensurePaintCache();
  if(sshSessionUsable()||secondTls){
    unsigned f=0,b=0;slotHeap(f,b);
    const unsigned keepF=secondTls?DUAL_TLS_KEEP_FREE:SSH_FIRST_TLS_KEEP_FREE;
    const unsigned keepB=secondTls?DUAL_TLS_KEEP_BLOCK:SSH_FIRST_TLS_KEEP_BLOCK;
    // A transient packet burst can occur between worker acceptance and
    // finishing the receive/paint buffers. No relaxation of the keep gate.
    if(sshSessionUsable()&&!secondTls&&(f<keepF||b<keepB)){
      const uint32_t started=millis();
      while((f<keepF||b<keepB)&&f>=SSH_TLS_CRITICAL_FREE&&b>=SSH_TLS_CRITICAL_BLOCK&&
            (uint32_t)(millis()-started)<SSH_TLS_SETTLE_MS){
        serviceSshTerminal(false);delay(25);slotHeap(f,b);
      }
    }
    if(f<keepF||b<keepB){
      snprintf(tlsErr,sizeof tlsErr,"TLS RAM low after setup: free %u block %u",f,b);
      netStop();return false;
    }
  }
  ESP3270_LOGF("TLS authenticated by pin: internal=%u largest=%u PSRAM free=%u record=%d cache=%s\n",
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
    (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT),
    recCapacity, paintedGlyph ? "cell" : "row");
  return true;
}

static bool consumeHostData(const uint8_t* data, int n) {
  netRx += n;
  for (int i = 0; i < n && !recAllocationFailed; i++) telnetByte(data[i]);
  if (!recAllocationFailed) return true;
  tn->lastCloseCause=TN_CLOSE_RX;
  ESP3270_LOGF("net: %s #%d receive allocation failed\n",cfgTls?"TLS":"TCP",tnIndex()+1);
  netStop(); sessionUp = false; sessionWanted = false;
  releaseRecord();
  kbLocked = true; setStatus("OFFLINE");
  report3270Closed();
  snprintf(mmsg, sizeof mmsg, "Receive memory exhausted - session closed safely");
  return false;
}

// Only for a verified, established TLS session in the background of SSH.
// The persistent buffer lives in PSRAM; no second crypto stack is needed.
static bool serviceAsyncTlsReceive(){
  if(!reapTlsAsyncPoll(0))return true; // worker still busy; never wait here
  if(tlsAsync->count&&tlsAsync->job.slot==tnIndex()){
    const uint8_t* data=tlsAsync->data+tlsAsync->offset;
    const int n=int(tlsAsync->count);
    // Mark consumed before parsing: a record may itself send a reply or
    // close the transport. No new async poll is posted until parsing returns.
    discardTlsAsyncBytes(tnIndex());
    if(!consumeHostData(data,n))return false;
  }
  if(!tlsSocketAlive||!sessionUp)return true;
  if(tlsPollingIdle&&(uint32_t)(micros()-tlsEmptyPollAt)<12000U)return true;
  startTlsAsyncPoll();
  return true;
}
static bool serviceTlsReceive() {
  if(foregroundSsh&&!menuMode&&sshSessionUsable()&&tlsLentToSsh&&tlsSharedReady&&allocateTlsAsyncPoll())
    return serviceAsyncTlsReceive();
  // No repeated cross-core round trips while idle. Active streams are drained
  // in 1 KB chunks, bounded in bytes and time to preserve keyboard response.
  const uint32_t now = micros();
  const bool background=menuMode||foregroundSsh||tn!=tnView;
  // Avoid frequent synchronous TLS-worker round trips while SSH is foreground.
  // Active TLS traffic and foreground 3270 retain their existing service budget.
  const uint32_t idleInterval=foregroundSsh&&!menuMode?12000U:1000U;
  if (tlsPollingIdle && (uint32_t)(now - tlsEmptyPollAt) < idleInterval) return true;
  uint8_t buf[1024];
  int remaining=background?1024:4096;
  const uint32_t started=micros();
  const uint32_t budget=background?2000U:6000U;
  while (remaining > 0 && (uint32_t)(micros() - started) < budget) {
    const int ask = min(remaining, (int)sizeof buf);
    int n = tlsPoll(buf, ask);
    if (n <= 0) {
      tlsPollingIdle = true; tlsEmptyPollAt = micros();
      return true; // a closed transport is detected by hostService next pass
    }
    tlsPollingIdle = false;
    remaining -= n;
    if (!consumeHostData(buf, n)) return false;
    // A short read can mark a TLS record boundary, not a TN3270 boundary.
    // Continue polling within the time/byte budget to coalesce small records.
  }
  return true;
}

// Protect the already established encrypted sessions. This path always
// stops the chosen plain TCP socket, never a TLS socket or SSH.
static void closeExtraTcpForRam(unsigned f,unsigned b,const char* stage){
  if(!tn->addedWithSsh||cfgTls||client!=&plainClient)return;
  ESP3270_LOGF("TCP #%d RAM recovery (%s): internal=%u largest=%u; retaining original sessions\n",
    tnIndex()+1,stage,f,b);
  tn->lastCloseCause=TN_CLOSE_RAM;
  plainClient.stop();
  sessionUp=false;sessionWanted=false;tn->addedWithSsh=false;
  kbLocked=true;insertMode=false;
  setStatus("OFFLINE");report3270Closed();
  snprintf(mmsg,sizeof mmsg,"TCP #%d closed: RAM free %u block %u; kept earlier sessions",tnIndex()+1,f,b);
}
// Monitor the TCP session added after SSH. This is a two-session guard,
// independent of the TLS+SSH worker guard. Retain the first session on low RAM.
static void protectSecondTcp(){
  static TcpReserveWatch watch;
  static int watched=-1;
  static uint32_t connected=0,lastSample=0;
  static bool caution=false;
  if(!sshSessionUsable()){
    watched=-1;watch.reset();caution=false;extraTcpPressure=false;
    return;
  }
  const uint32_t now=millis();
  int newest=-1;
  for(int i=0;i<SESSION_SLOTS;i++){
    const TnSlot& q=tnSlots[i];
    if(q.addedWithSsh&&q.up&&!q.secure&&q.transport==&q.tcp){newest=i;break;}
  }
  if(newest<0){watched=-1;watch.reset();caution=false;extraTcpPressure=false;return;}
  if(watched!=newest||connected!=tnSlots[newest].connectedAt){
    watched=newest;connected=tnSlots[newest].connectedAt;
    watch.reset();caution=false;extraTcpPressure=false;lastSample=now-EXTRA_TCP_SAMPLE_MS;
  }
  if((uint32_t)(now-lastSample)<(extraTcpPressure?EXTRA_TCP_PRESSURE_SAMPLE_MS:EXTRA_TCP_SAMPLE_MS))return;
  lastSample=now;
  unsigned f=0,b=0;slotHeap(f,b);
  bool belowEntry=f<EXTRA_TCP_KEEP_FREE||b<EXTRA_TCP_KEEP_BLOCK;
  if(belowEntry&&!caution)
    ESP3270_LOGF("TCP #%d RAM caution: internal=%u largest=%u; monitoring\n",newest+1,f,b);
  caution=belowEntry;extraTcpPressure=belowEntry;
  int result=watch.sample(now,f,b);
  if(result==TCP_RESERVE_FRAGMENTED)
    ESP3270_LOGF("TCP #%d RAM fragmented: internal=%u largest=%u; draining for %u ms\n",
      newest+1,f,b,(unsigned)EXTRA_TCP_CRITICAL_GRACE_MS);
  if(result==TCP_RESERVE_LOW)
    ESP3270_LOGF("TCP #%d RAM pressure: internal=%u largest=%u; observing for %u ms\n",
      newest+1,f,b,(unsigned)EXTRA_TCP_LOW_GRACE_MS);
  if(result==TCP_RESERVE_RECOVERED)
    ESP3270_LOGF("TCP #%d RAM recovered: internal=%u largest=%u; retained session\n",newest+1,f,b);
  if(result!=TCP_RESERVE_CRITICAL&&result!=TCP_RESERVE_SUSTAINED)return;
  TnContextScope preserve(&tnSlots[newest]);
  closeExtraTcpForRam(f,b,result==TCP_RESERVE_CRITICAL?"critical reserve":"sustained low reserve");
  watched=-1;watch.reset();caution=false;extraTcpPressure=false;
}

// Monitor two live TLS sessions without interrupting short-lived packet
// allocations. At a sustained shortage/critical reserve, release only the
// newer TLS session. Both still have independently remembered profiles.
static void protectDualTls(){
  static TcpReserveWatch watch;
  static int watched=-1;
  static uint32_t connected=0,lastSample=0;
  int newer=-1,count=0;
  uint32_t now=millis(),age=UINT32_MAX;
  for(int i=0;i<SESSION_SLOTS;i++){
    const TnSlot& q=tnSlots[i];
    if(q.up&&q.secure&&q.tlsAlive){
      count++;uint32_t a=now-q.connectedAt;
      if(a<=age){newer=i;age=a;}
    }
  }
  if(count!=2){watched=-1;watch.reset();return;}
  if(watched!=newer||connected!=tnSlots[newer].connectedAt){
    watched=newer;connected=tnSlots[newer].connectedAt;
    watch.reset();lastSample=now-EXTRA_TCP_SAMPLE_MS;
  }
  if((uint32_t)(now-lastSample)<(watch.low?EXTRA_TCP_PRESSURE_SAMPLE_MS:EXTRA_TCP_SAMPLE_MS))return;
  lastSample=now;unsigned f=0,b=0;slotHeap(f,b);
  int result=watch.sample(now,f,b);
  if(result!=TCP_RESERVE_CRITICAL&&result!=TCP_RESERVE_SUSTAINED)return;
  TnContextScope preserve(&tnSlots[newer]);
  ESP3270_LOGF("TLS #%d RAM recovery: internal=%u largest=%u; retaining first TLS\n",newer+1,f,b);
  tn->lastCloseCause=TN_CLOSE_RAM;
  netStop();sessionUp=false;sessionWanted=false;
  kbLocked=true;insertMode=false;setStatus("OFFLINE");report3270Closed();
  snprintf(mmsg,sizeof mmsg,"TLS #%d closed: RAM free %u block %u; kept first TLS",newer+1,f,b);
  watch.reset();watched=-1;
}

// Pace only *background* 3270 work while SSH owns the screen. Never
// discard received data: each socket keeps its own parser and TCP window.
// Foreground TLS/TCP and all handshake paths keep the existing service rate.
static bool tnBackgroundDue(uint32_t now,uint32_t last,bool sshForeground,bool secure,bool idle){
  if(!sshForeground)return true;
  uint32_t interval=secure?(idle?12000U:6000U):4000U;
  return (uint32_t)(now-last)>=interval;
}
// Only extra plain TCP sockets use this path. Avoid Arduino WiFiClient's
// lazily allocated receive buffer and extra copy. The socket itself still
// belongs to WiFiClient; never mix buffered reads with these reads.
static bool serviceExtraTcpReceive(){
  if(!extraTcpScratch||plainClient.fd()<0){
    tn->lastCloseCause=TN_CLOSE_NETWORK;plainClient.stop();return false;
  }
  const bool background=menuMode||foregroundSsh||tn!=tnView;
  const bool sshFront=foregroundSsh&&!menuMode;
  const uint32_t budget=extraTcpPressure?(background?(sshFront?1800U:4000U):6000U):(background?(sshFront?1000U:2000U):5000U);
  int remaining=int(EXTRA_TCP_SCRATCH)*(extraTcpPressure?(sshFront?3:6):(background?2:4));
  const uint32_t started=micros();
  while(sessionUp&&remaining>0&&(uint32_t)(micros()-started)<budget){
    const int ask=min(remaining,int(EXTRA_TCP_SCRATCH));
    const int n=lwip_recv(plainClient.fd(),extraTcpScratch,ask,MSG_DONTWAIT);
    if(n>0){
      remaining-=n;
      if(!consumeHostData(extraTcpScratch,n))return false;
      if(plainClient.fd()<0)return false; // parser may close on a failed reply
      continue;
    }
    if(n<0){
      const int err=errno;
      if(err==EAGAIN||err==EWOULDBLOCK||err==EINTR||err==ENOMEM||err==ENOBUFS)return true;
      ESP3270_LOGF("TCP #%d receive error %d\n",tnIndex()+1,err);
    }
    // EOF or fatal error: stop the owner, let hostService publish the
    // usual per-slot close reason on its next pass. No buffered bytes lost.
    tn->lastCloseCause=TN_CLOSE_NETWORK;plainClient.stop();return false;
  }
  return true;
}
static void hostService() {
  if (!sessionWanted) return;
  if (WiFi.status() != WL_CONNECTED) {
    if (sessionUp) { wifiSessionLost(); return; }
    if (connStatus[0] != 'W') setStatus("WIFI...");
    wifiService();
    return;
  }
  wifiService();  // reset retry backoff after successful association

  if (!sessionUp) {
    setStatus(cfgTls ? "TLS CONNECT" : "CONNECTING");
    if(!menuMode&&!foregroundSsh&&tn==tnView)render(false);
    ESP3270_LOGF("net: connecting to %s:%u via %s (wifi ip %s)\n", cfgHost, (unsigned)cfgPort, cfgTls ? "TLS" : "TCP", WiFi.localIP().toString().c_str());
    bool ok = false;
    if(cfgTls){
      if((sshWorkerBusy||tlsLentToSsh)&&!canStartTlsWithSsh()){
        ESP3270_LOGL("net: TLS connect refused: shared worker not ready");
        sessionWanted=false;setStatus("OFFLINE");report3270Closed();
        snprintf(mmsg,sizeof mmsg,"TLS shared worker not ready");return;
      }
      ok=connectTls();
    } else {
      client = &plainClient;
      bool bufferOk=false;
      if(sshSessionUsable()||tnActiveCount()>1){
        // Avoid internal fallback when several slots are open.
        uint8_t* p=(uint8_t*)heap_caps_realloc(rec,REC_MAX,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
        if(p){rec=p;recCapacity=REC_MAX;bufferOk=true;}
      }else{
        if(!reserveRecord(REC_MAX))releaseRecord();
        bufferOk=reserveRecord(REC_MAX);
      }
      if(!bufferOk){
        tn->lastCloseCause=TN_CLOSE_RX;
        sessionWanted=false;setStatus("OFFLINE");report3270Closed();
        snprintf(mmsg,sizeof mmsg,"Not enough memory for 3270 receive buffer");return;
      }
      if(!sshWorkerBusy&&tnActiveCount()<=1)ensurePaintCache();
      else ensureDualPaintCache(); // PSRAM only in dual mode
      // Recheck immediately before the socket allocation, since an online
      // encrypted host may have used memory since profile selection.
      if(tn->addedWithSsh&&sshSessionUsable()){
        if(!slotHeapAdmission(true,false)){
          tn->lastCloseCause=TN_CLOSE_RAM;
          sessionWanted=false;tn->addedWithSsh=false;setStatus("OFFLINE");
          report3270Closed();return;
        }
      }
      ok=plainClient.connect(cfgHost,cfgPort,5000);
      if(ok){
        plainClient.setNoDelay(true);
        if(tn->addedWithSsh)ESP3270_LOGF("TCP #%d RX: direct nonblocking socket, %u-byte PSRAM scratch\n",tnIndex()+1,EXTRA_TCP_SCRATCH);
        if(tn->addedWithSsh&&sshSessionUsable()){
          unsigned f=0,b=0;slotHeap(f,b);
          ESP3270_LOGF("TCP #%d connected: internal=%u largest=%u (reserve=%u/%u)\n",
            tnIndex()+1,f,b,EXTRA_TCP_KEEP_FREE,EXTRA_TCP_KEEP_BLOCK);
          if(f<EXTRA_TCP_KEEP_FREE||b<EXTRA_TCP_KEEP_BLOCK){
            closeExtraTcpForRam(f,b,"after connect");return;
          }
        }
      }
    }
    if (ok) {
      sessionUp = true;
      onConnected();
      armTnLogin();
      rememberSlot(tnIndex(),cfgTls?SLOT_RECALL_TLS:SLOT_RECALL_TCP,curConnName,cfgHost,cfgPort);
    } else {
      netStop();
      if(cfgTls){
        ESP3270_LOGF("net: TLS connect failed: %s; internal=%u largest=%u PSRAM free=%u\n",
          tlsErr[0]?tlsErr:"unspecified TLS failure",
          (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
          (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
          (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT));
      }else ESP3270_LOGL("net: connect failed");
      tn->lastCloseCause=TN_CLOSE_CONNECT;
      sessionWanted = false;
      if (cfgTls && tlsErr[0]) strlcpy(mmsg, tlsErr, sizeof mmsg);
      else snprintf(mmsg, sizeof mmsg, "Could not connect to %s (%s:%u)", curConnName, cfgHost, (unsigned)cfgPort);
      setStatus("OFFLINE");
      report3270Closed();
    }
    return;
  }

  if (!netConnected()) {            // socket closed or preceding send failed
    if(tn->lastCloseCause==TN_CLOSE_NONE)tn->lastCloseCause=TN_CLOSE_NETWORK;
    unsigned f=0,b=0;slotHeap(f,b);
    ESP3270_LOGF("net: %s #%d closed: %s; after %lu ms rx=%lu internal=%u largest=%u\n",
      cfgTls?"TLS":"TCP",tnIndex()+1,tnCloseReason(tn->lastCloseCause),
      (unsigned long)(millis()-netConnAt),(unsigned long)netRx,f,b);
    netStop();
    sessionUp = false; sessionWanted = false;
    snprintf(mmsg, sizeof mmsg, "%s #%d: %s",cfgTls?"TLS":"TCP",tnIndex()+1,tnCloseReason(tn->lastCloseCause));
    setStatus("OFFLINE");
    kbLocked = true;
    report3270Closed();
    return;
  }

  if (cfgTls) {
    if (!serviceTlsReceive()) return;
    if (!tlsSocketAlive) return; // report closed transport next loop
  } else if(tn->addedWithSsh){
    if(!serviceExtraTcpReceive())return;
  } else {
    // Bound receive work per loop so continuous host updates cannot starve
    // keyboard, alarm and VGA rendering. Telnet parser state persists across calls.
    uint8_t buf[512];
    // Adapt to the initial socket backlog, but keep pending VGA work responsive.
    int avail = plainClient.available();
    bool screenPending = false;
    for (int r = 0; r <= ROWS; ++r) {
      if (dirty[r]) { screenPending = true; break; }
    }
    int remaining = 4096;
    uint32_t budgetUs = 5000;
    if (avail <= 1024) {
      remaining = 1024;
      budgetUs = 2000;
    } else if (screenPending) {
      remaining = 2048;
      budgetUs = 3000;
    } else if (avail >= 4096) {
      remaining = 8192;
      budgetUs = 8000;
    }
    if(menuMode||foregroundSsh||tn!=tnView){remaining=min(remaining,1024);budgetUs=2000;}
    uint32_t started = micros();
    while (remaining > 0 && (uint32_t)(micros() - started) < budgetUs &&
           sessionUp && avail > 0) {
      int count = avail > (int)sizeof buf ? sizeof buf : avail;
      if (count > remaining) count = remaining;
      int n = plainClient.read(buf, count);
      if (n <= 0) break;
      remaining -= n;
      if (!consumeHostData(buf, n)) return;
      if (sessionUp && remaining > 0) avail = plainClient.available();
    }
  }
  serviceTnLogin();
  // Some servers wait for the client to speak first: if the host is silent, offer TERMINAL-TYPE.
  if (!netProbed && netRx == 0 && millis() - netConnAt > 2000) {
    netProbed = true;
    ESP3270_LOGL("net: host silent for 2 s, sending WILL TERMINAL-TYPE");
    locOn[1] = true;
    txIAC(T_WILL, O_TTYPE);
  }
}

// Persistent application state; no DMA or cache-off/ISR users. Allocated
// before VGA, WiFi and crypto. PSRAM failure falls back to internal storage;
// the existing single-session path remains available on non-PSRAM boards.
struct AppStateMemory {
  TnSlot slots[SESSION_SLOTS];
  SlotRecall recall[SESSION_SLOTS];
  StartupProfiles startup{};
  LoginRecord loginEditor{},tnLogin[SESSION_SLOTS]{};
  LearnedLogin learnedSlots[SESSION_SLOTS]{},learnedCheck{};
  SavedConn profiles[MAXCONN]{};
  char scanNames[MAXSCAN][33]{};
  int scanSignal[MAXSCAN]{};
  bool scanSecurity[MAXSCAN]{};
  uint8_t txScratch[TX_CHUNK]{};
  uint8_t toAscii[256]{},toEbcdic[256]{};
  char menuMessage[72]{},pendingName[24]{},pendingHost[64]{};
  SshProfileStore sshSaved{};
  SshProfile sshEdit{},sshAuth{};
  SshSessionResult sshSessionResult{};
};
static bool allocateAppStateMemory(){
  void* p=havePsram?heap_caps_malloc(sizeof(AppStateMemory),MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT):nullptr;
  const bool external=p!=nullptr;
  if(!p)p=heap_caps_malloc(sizeof(AppStateMemory),MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
  if(!p)return false;
  AppStateMemory* state=new(p) AppStateMemory();
  tnSlots=state->slots;
  slotRecall=state->recall;
  startupProfiles=&state->startup;
  loginEdit=&state->loginEditor;tnLoginRecords=state->tnLogin;
  tnLearned=state->learnedSlots;learnedScratch=&state->learnedCheck;
  tn=tnView=&tnSlots[0];
  saved=state->profiles;
  scanSsid=state->scanNames;
  scanRssi=state->scanSignal;
  scanOpen=state->scanSecurity;
  outb=state->txScratch;
  ebcdicToAscii=&state->toAscii;
  asciiToEbcdic=&state->toEbcdic;
  menuMessageStorage=&state->menuMessage;
  pendingNameStorage=&state->pendingName;
  pendingHostStorage=&state->pendingHost;
  sshProfilesStorage=&state->sshSaved;
  sshEditStorage=&state->sshEdit;
  sshAuthStorage=&state->sshAuth;
  sshResultStorage=&state->sshSessionResult;
  ESP3270_LOGF("App state: %u bytes in %s (slots, profiles, scans, scratch, SSH/3270 software state)\n",
    (unsigned)sizeof(AppStateMemory),external?"PSRAM":"internal RAM");
  return true;
}
// ---------------------------------------------------------------------------
void setup() {
  ESP3270_SERIAL_BEGIN();
  delay(300);
  ESP3270_LOGL("\n=== ESP3270 version " ESP3270_VERSION_TEXT " build " ESP3270_BUILD_TEXT " ===");
  ESP3270_LOGF("SSH terminal: %s\n", ESP3270_ENABLE_SSH ? "enabled" : "disabled");
  ESP3270_LOGF("reset reason: %d\n", (int)esp_reset_reason());
  detectPsram();
  if(!allocateAppStateMemory()){
    ESP3270_LOGL("FATAL: unable to allocate terminal application state");
    for(;;)delay(1000);
  }
  initXlat();
  configStoreReady=prefs.begin("tn3270", false);
  adminLoad();
  // Never mistake an unavailable configuration namespace for a new device.
  // A reboot retries the open; do not seed defaults or connect in this state.
  const int restoreResult=configStoreReady?applyPendingBackup():-1;
  if(!configStoreReady)ESP3270_LOGL("Configuration storage unavailable; network disabled");
  if(restoreResult>=0){
    loadConfig();loadSshProfiles();loadSlotRecall();loadStartupProfiles();
  }
  // Use external RAM for software buffers before requesting the full VGA
  // framebuffer. DMA-capable framebuffer allocation remains with FabGL.
  if (!allocateScreenBuffers()) {
    ESP3270_LOGL("FATAL: unable to allocate terminal screen buffers");
    for (;;) delay(1000);
  }
  reserveRecord(REC_MAX);
  ensurePaintCache();
  ESP3270_LOGF("Video profile: full 640x480, terminal rows=%d, screen buffers=%s\n",
    cfgRows, screenInPsram ? "PSRAM" : "internal");
  ESP3270_LOGF("PSRAM usable=%d free=%u bytes\n", (int)havePsram,
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));

  ESP3270_LOGF("PSRAM: %u bytes, free heap: %u\n", (unsigned)ESP.getPsramSize(), (unsigned)ESP.getFreeHeap());

  ESP3270_LOGF("before VGA: heap=%u, internal=%u, DMA free=%u, DMA largest=%u bytes\n",
                (unsigned)ESP.getFreeHeap(),
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
                (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));
  ESP3270_LOGL("starting VGA...");
  // The SSH painter no longer streams glyphs into the retrace queue.
  // 96 entries can hold a full 80-character line plus drawing-state
  // commands while returning some internal RAM to the network stack.
  // Keep the original 128-entry behavior without external RAM.
  fabgl::BitmappedDisplayController::queueSize = havePsram ? 96 : 128;
  ESP3270_LOGF("FabGL drawing queue: %d entries\n", fabgl::BitmappedDisplayController::queueSize);
  display.begin();
  display.setResolution(VGA_MODE, VGA_VIEW_W, VGA_VIEW_H);
  // FabGL VGA8 uses the 3-bit VGA index order B,G,R:
  // 0 black, 1 blue, 2 green, 3 cyan, 4 red, 5 magenta, 6 yellow, 7 white.
  // Set the palette AFTER setResolution, which initializes the controller palette.
  // Normal and bright variants share each entry because VGA8 has only eight colours.
  display.setPaletteItem(0, RGB888(0,   0,   0));   // black
  display.setPaletteItem(1, RGB888(85,  85,  255)); // blue
  display.setPaletteItem(2, RGB888(0,   170, 85));   // green
  display.setPaletteItem(3, RGB888(85,  255, 255)); // cyan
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
    ESP3270_LOGF("viewport %dx%d (requested %dx%d)\n", vw, vh, VGA_VIEW_W, VGA_VIEW_H);
    ESP3270_LOGF("after VGA: heap=%u, internal=%u, DMA free=%u, DMA largest=%u bytes\n",
                  (unsigned)ESP.getFreeHeap(),
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
                  (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));
    vpH = vh;
    usableH = (vh < USABLE_LINES) ? vh : USABLE_LINES;
    setScreenRows(cfgRows);      // picks the fonts for the saved screen size
    applyFont(true);
    ESP3270_LOGF("screen %d rows: terminal font %d px in %d px rows, menu font %d px in %d px rows, top margin %d, usable %d lines\n",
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
  ESP3270_LOGL("VGA ok, starting keyboard...");
  ps2.begin(PS2Preset::KeyboardPort0, KbdMode::CreateVirtualKeysQueue);

  // Same allocation hook timing as ESP3270alt: before the WiFi subsystem starts.
  installTlsAllocator();
  // Initialize WiFi after VGA, audio and keyboard have allocated their resources.
  ESP3270_LOGF("before WiFi: heap=%u, DMA free=%u, DMA largest=%u bytes\n",
                (unsigned)ESP.getFreeHeap(),
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
                (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));
  ESP3270_LOGL("starting WiFi...");
  WiFi.persistent(false);
  WiFi.setAutoReconnect(false);
  bool wifiStarted = restoreResult>=0&&WiFi.mode(WIFI_STA);
  if (wifiStarted) configureWifiRadio();
  ESP3270_LOGF("WiFi STA init: %s\n",restoreResult<0?"BLOCKED":wifiStarted?"ok":"FAILED");
  ESP3270_LOGF("after WiFi: heap=%u, DMA free=%u, DMA largest=%u bytes\n",
                (unsigned)ESP.getFreeHeap(),
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
                (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));

  clearBuffer();
  putText(0, 0, "ESP32 TN3270 terminal (IBM-3278-2-E)");
  markAll();

  esp_reset_reason_t rr = esp_reset_reason();
  bool crashed = (rr == ESP_RST_PANIC || rr == ESP_RST_INT_WDT || rr == ESP_RST_TASK_WDT || rr == ESP_RST_WDT);
  if(restoreResult<0){
    openMenu();mstate=M_RESTORE_BLOCKED;
    snprintf(mmsg,sizeof mmsg,configStoreReady?"Restore incomplete; networking blocked":"Configuration unavailable; networking blocked");
  }else if(restoreResult>0&&cfgSsid[0]){
    openMenu();snprintf(mmsg,sizeof mmsg,"Configuration restored; select a host manually");
  }else if (!cfgSsid[0]) {                       // first run: set up WiFi
    openWifiMenu();
    snprintf(mmsg, sizeof mmsg, "No WiFi saved - scan and pick your network");
  } else if (profileMigrationFailed) {
    openMenu();
    snprintf(mmsg, sizeof mmsg, "Profile migration not saved - review connections");
  } else if (crashed) {                    // last run crashed: don't auto-connect
    openMenu();
    snprintf(mmsg, sizeof mmsg, "Restarted after a crash - pick a connection");
  } else {
    openMenu();
    armStartupPlan(); // no profile enabled => stay in the manager
  }
  saverLastInputAt=millis();
  ESP3270_LOGL("setup done");
}

void loop(){
  // Storage failure / interrupted restore: only process the reboot key and
  // draw the recovery screen. This cannot enter settings or launch a session.
  if(menuMode&&mstate==M_RESTORE_BLOCKED){
    VirtualKeyItem k;
    while(ps2.keyboard()->getNextVirtualKey(&k,0))if(k.down)handleKey(k);
    if(menuDirty){lastMenuDraw=millis();drawMenu();}
    delay(2);return;
  }
  clockService(); // bounded cached clock update, independent of terminal traffic
  // Supervise crypto tasks in the correct TLS owner context before touching
  // any socket. The SSH task never modifies a TN3270 parser context.
  tn=tnView;serviceSshWorker();tn=tnView;
  protectSecondTcp();protectDualTls();tn=tnView;

  // WiFi loss and alarm timers are checked independently for each live slot.
  for(int i=0;i<SESSION_SLOTS;i++)if(tnOccupied(i)){
    tn=&tnSlots[i];alarmService();wifiSessionLost();
  }
  tn=tnView;alarmService();
  adminGuard();
  VirtualKeyItem item;
  while(ps2.keyboard()->getNextVirtualKey(&item,0)){
    saverLastInputAt=millis();
    if(saverBlockedKey>=0&&(uint32_t)(saverLastInputAt-saverBlockedAt)>=1500U)
      saverBlockedKey=-1; // some special keys or a lost key-up have no break event
    if(saverBlockedKey>=0){
      // Ignore input until the Preview/wake/admin Enter key is released; refresh the
      // guard on typematic repeats. Release events still reset debounce.
      if(item.down&&int(item.vk)==saverBlockedKey)saverBlockedAt=saverLastInputAt;
      if(!item.down){
        if(int(item.vk)==saverBlockedKey)saverBlockedKey=-1;
        tn=tnView;handleKey(item);tn=tnView;
      }
      continue;
    }
    if(saverActive){
      if(item.down)saverWakeKey(item);
      else {tn=tnView;handleKey(item);tn=tnView;}
      continue;
    }
    if(item.down&&(recoveryMask||recoveryWaiting>=0)&&
       (!menuMode||mstate==M_CONN||item.vk==VK_ESCAPE||(KALT(item)&&item.vk==VK_F12))){
      cancelRecoveryPlan();
    }
    // Manual input outside an authentication dialog cancels any subsequent
    // startup connection; never take focus away from a user opening a host.
    if(item.down&&startupCount&&(!menuMode||mstate==M_CONN)){
      cancelStartupPlan();mmsg[0]=0;menuDirty=true;
    }
    tn=tnView;handleKey(item);tn=tnView;
  }
  if(loginEdit->identity.magic==SLOT_RECALL_MAGIC&&
     !(menuMode&&(mstate==M_LOGIN_SETUP||mstate==M_LOGIN_SAVE||
                  (mstate==M_TEXT&&ttarget>=TG_LOGIN_USER)))){
    wipeSecret(loginEdit,sizeof(LoginRecord));
    if(ttarget>=TG_LOGIN_USER){wipeSecret(tbuf,sizeof tbuf);tlen=0;tshow=false;}
  }
  serviceStartupPlan();
  tn=tnView;
  // Paint/parse the active SSH screen before any background synchronous TLS
  // jobs. The SSH worker continues receiving while the main loop draws.
  const bool sshFirst=sshSlotUsable(sshSlot)&&!menuMode&&foregroundSsh;
  if(sshFirst)serviceSshTerminal(true);
  // Round-robin starting slot avoids priority bias when multiple hosts stream.
  static int startSlot=0;
#if ESP3270_SSH_TRACE && ESP3270_SERIAL_DEBUG
  static uint32_t lastSlowBackgroundLog=0;
#endif
  for(int j=0;j<SESSION_SLOTS;j++){
    int i=(startSlot+j)%SESSION_SLOTS;
    if(!tnOccupied(i))continue;
    tn=&tnSlots[i];
    if(!sessionWanted|| (cfgTls&&tlsLentToSsh&&!tlsSharedReady))continue;
    // New handshakes remain foreground-only; all already-established
    // sessions receive in background.
    if(sessionUp||(!menuMode&&!foregroundSsh&&tn==tnView)){
      const uint32_t started=micros();
      // A pending async TLS result can be checked on every pass (no wait).
      // Retain the earlier cadence for TCP and PSRAM-allocation fallback.
      const bool asyncTls=cfgTls&&tlsLentToSsh&&tlsSharedReady&&tlsAsync;
      const bool urgentTcp=tn->addedWithSsh&&extraTcpPressure;
      if(sessionUp&&sshFirst&&!asyncTls){
        // Under pressure, make shorter TCP bursts available every 1ms,
        // instead of potentially spending 4ms on every main-loop pass.
        if(urgentTcp){
          if((uint32_t)(started-tn->lastBackgroundPoll)<1000U)continue;
        }else if(!tnBackgroundDue(started,tn->lastBackgroundPoll,true,cfgTls,tlsPollingIdle))continue;
      }
      if(sessionUp&&sshFirst)tn->lastBackgroundPoll=started;
      hostService();
#if ESP3270_SSH_TRACE && ESP3270_SERIAL_DEBUG
      const uint32_t elapsed=micros()-started;
      if(sshFirst&&elapsed>=20000U&&(uint32_t)(millis()-lastSlowBackgroundLog)>=2000U){
        lastSlowBackgroundLog=millis();
        SSH_TRACEF("SSH pacing: background %s #%d took %u us, SSH RX=%u bytes\n",
          cfgTls?"TLS":"TCP",i+1,(unsigned)elapsed,(unsigned)(sshUi?sshRx.used():0));
      }
#endif
    }
  }
  startSlot=(startSlot+1)%SESSION_SLOTS;tn=tnView;
  protectSecondTcp();protectDualTls();tn=tnView;
  if(!sshFirst&&sshSessionUsable())serviceSshTerminal(!menuMode&&foregroundSsh);
  releaseInactiveTnSlots();tn=tnView;
  adminGuard();saverService();
  serviceRecovery();tn=tnView;
  if(menuMode){
    if(!sshWorkerBusy&&(mstate==M_CONN||mstate==M_DELCONF||mstate==M_SETTINGS||mstate==M_SYSTEM_INFO||mstate==M_HELP))wifiService();
    menuTick();delay(2);return;
  }
  if(saverActive){delay(1);return;}
  if(foregroundSsh){
    // Keep regular real tick sleeps even under continuous animation.
    delay(1);
    return;
  }
  if(!sessionWanted||!chb){openMenu();return;}
  if(millis()-tn->lastBlink>530){
    tn->lastBlink=millis();cursorOn=!cursorOn;touch(cur);touch(visualCursor(cur));
  }
  const uint32_t frameNow=micros();
  if(!cfgTls||!sessionUp||(uint32_t)(frameNow-tn->lastFrame)>=16000U){
    if(cfgTls&&sessionUp)tn->lastFrame=frameNow;
    render(true);
  }
  if(saverActive||sshSessionUsable()||(cfgTls&&sessionUp&&tlsPollingIdle)||tnActiveCount()>1)delay(1);
}

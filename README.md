## ESP3270 v3.10 â€” screenshots

**Illustrative screen renderings (Build 183).** These 640Ã—480 PNG images were produced using the firmwareâ€™s bitmap fonts, VGA color palette, menu layouts, status-line formatters and screen saver geometry. The session contents, hostnames, network addresses and diagnostics are examples. These are not photographs or frame captures from a physical TTGO VGA32 board.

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

ESP3270 Technical & Reference Manual
Version 3.10 / Build 183
By Centar — 23 December 2026
This manual documents the actual behavior of the Build 183 firmware and its hardware, installation, connection, configuration, security, diagnostic and maintenance interfaces. For step-by-step everyday operation, start with the User Guide.
1. Hardware and software compatibility
Item	Specification / recommended setting
Target	TTGO VGA32 v1.4 with working 4 MB PSRAM
Earlier boards	v1.2 and v1.4 tested on earlier releases; v1.2 without usable PSRAM is not validated at full resolution in this release and may reboot at Wi-Fi startup.
Video	640 × 480 at 60 Hz; fixed VGA resolution
Input and audio	PS/2 keyboard, port 0; optional board audio jack
Network	2.4 GHz Wi-Fi, HT20, modem sleep disabled
Board package	Arduino ESP32 2.0.17, ESP32 Dev Module
Build options	Huge APP (3 MB), CPU 240 MHz, flash 4 MB QIO, PSRAM Enabled on equipped boards
Display library	FabGL 1.0.9; stock minimum free block 40000
SSH library	LibSSH-ESP32 by Ewan Parker, tested baseline 5.10.0
Serial	USB Serial Monitor, 115200 baud
Source package
Keep the sketch filename and parent folder identical. The sketch must include ESP3270_SaverFonts.cpp, ESP3270_TerminalFonts.cpp, ESP3270_SaverGeometry.h and ESP3270_FontData.h. Build 174 split font and geometry assets to reduce Arduino preprocessing load. Do not copy only the .ino. The Windows CLI launcher, README and documentation are outside the sketch folder.
For a TN3270-only build, set ESP3270_ENABLE_SSH=0 in the build configuration or sketch before compilation; the SSH library is then unnecessary. The standard package retains SSH. Do not change RAM guards or the FabGL default to force extra sessions.

2. Build, upgrade and diagnostics
Install and compile
1. Extract the ZIP. Install the stated board package and libraries through Arduino IDE. Select the recommended board, partition, PSRAM, CPU and flash options. Use settings proven on your hardware.
2. Open ESP3270_v3_10_Build183/ESP3270_v3_10_Build183.ino. Verify. Nonfatal LibSSH const-qualifier or deprecated SCP API warnings may appear; if Verify succeeds they need not be suppressed.
3. Select the current USB serial port and Upload. Keep the erase-all-flash option disabled during normal upgrades. A missing COM port reported by esptool is an upload failure, not a compilation failure. Reconnect, check Device Manager, try a data cable and select the current port.
4. Confirm Version 3.10 on the menu footer and Build 183 in System Information/serial identification. Check VGA resolution, PSRAM, Wi-Fi and independent terminal sessions.
If Arduino IDE closes unexpectedly
Close Arduino IDE. Run Compile_ESP3270.cmd from the extracted folder. It locates the CLI bundled with the IDE, uses existing installed platforms/libraries and CLI configuration, and uses one compile job when supported. It does not upload, erase flash, install dependencies or intentionally access the network. It writes ESP3270_compile.log; on success binaries are in Compiled. Compile alone does not flash firmware.
If the launcher cannot find Arduino CLI, locate arduino-cli.exe under the IDE installation (commonly Program Files/Arduino IDE/resources/app/lib/backend/resources, or a user-local installation). The command and FQBN are in README.txt. If Blink or a known-good build also crashes, inspect Windows Reliability Monitor and collect the faulting module and CLI log.
Serial and System Information
Basic connection/error logging is enabled by default (ESP3270_SERIAL_DEBUG=0 disables it). Protocol and SSH trace flags are off by default. Enable detailed tracing only while troubleshooting. Avoid sharing sensitive terminal/session data in logs.
System Information shows an overview and per-slot details: Wi-Fi status, RAM/PSRAM, reset reason, display and session diagnostics, endpoint and last-close reason. Use Left/Right to change page. The Help page explains keyboard and security shortcuts. Basic logs and USB configuration backup are separate; backups work even if debug logs are disabled.

3. Protocols, rendering and memory
Transport	Behavior
3270 TCP	Direct TN3270 Telnet; plaintext, for trusted networks.
3270 TLS	Direct TLS to a TLS listener; SHA-256 leaf certificate pinning. Not STARTTLS.
SSH	Interactive ANSI/xterm shell over SSH; SHA-256 host-key pinning.
TN3270 advertises IBM-3278-2-E (24 × 80), IBM-3278-3-E (32 × 80), or IBM-3278-4-E (43 × 80), with TERMINAL-TYPE, BINARY and EOR. It does not negotiate TN3270E. Host selection may force 24 rows. Standard formatted screens, structured-field queries, extended colors, reverse and underline are supported. Non-display fields conceal input; no APL, graphics, partitions, light pen, printing or host blink.
SSH requests TERM=xterm and selected row count; supports normal shell keys, ANSI colors, scrolling and alternate screen. Eight VGA colors approximate extended SGR colors. No complete Unicode, full xterm compatibility, terminal scrollback or graphics. SSH uses ECDH P-256 with ECDSA P-256 or RSA SHA-2 host-key signatures; incompatible servers can fail negotiation. Password login only, not public-key or keyboard-interactive/MFA.
Concurrent sessions and resources
Two numbered slots accept any combination of transports, subject to memory and remote server capability. The firmware preserves full-resolution VGA during TLS and uses PSRAM preferentially for software buffers (SSH receive ring 64 KiB). FabGL keeps its stock minimum largest-free-block setting. Keyboard queue uses 96 entries with PSRAM, 128 without. Internal RAM and DMA availability remain critical regardless of free PSRAM.
TLS and SSH share constrained crypto resources. A second handshake can be delayed/refused; guard logic may terminate the newer session to preserve the older. Do not assume that two encrypted sessions are guaranteed. Disconnect an existing slot and retry when RAM guards refuse connection.
Render changes include differential cell rendering, time-budgeted redraws and bounded network processing. Screen saver clock/text uses native smooth raster glyphs and changed-pixel painting; geometric effects use dirty-tile composition with about 2 KiB temporary scene memory, preferably PSRAM, not a second framebuffer. On insufficient safe memory the geometric saver falls back to the digital clock.

4. Connection profiles, startup and security
Profiles: 12 TCP/TLS plus four SSH; maximum two startup profiles. Fresh configuration supplies Forum3270 at www.moshix.tech:2023 TLS and :2300 TCP; both automatic options OFF. Profiles store name, endpoint and transport. Slots recall the last successful identity across reboot; edited/deleted identities require a fresh profile selection.
Connections: Up/Down selects; Enter resumes/reconnects slot or opens profile; Backspace disconnects selected slot; Esc resumes last available terminal. Alt+F12 opens manager, Alt+Tab switches live slots. E edits, U toggles auto-connect, L configures login, R forgets selected SSH host key, W opens WiFi settings. Add/delete profiles via Settings. F1 opens Help.
Auto-connect and Auto-login are separate. TN3270 supports username Tab password Enter or username Enter password Enter, with focused input and hidden field validation; user input cancels replay. Older learned logins remain compatible but new learning mode is absent. SSH prompts for username and masked password unless automatic login is enabled. Changing the profile identity removes saved login credentials.
Wi-Fi retry after loss: 15/30/60-second intervals. Optional WiFi recovery (OFF) reconnects eligible affected slots once after stable Wi-Fi. Input cancels remaining attempts; host logoff, manual disconnect, RAM guard, authentication or pin failures do not schedule retries. Recovery pauses while the saver is active. First boot after a crash or backup restore is manual.
Server identity and credential handling
TCP has no confidentiality. TLS pins a SHA-256 leaf certificate fingerprint; SSH pins a SHA-256 host-key fingerprint. Both automatically trust the first identity presented (TOFU), without independent CA/identity verification. Subsequent mismatch is refused, never silently downgraded to plaintext. Independently verify a server change before deleting the pin.
TLS: select the saved profile, E/edit, retain the same endpoint, select TLS, press R then Y to forget the certificate pin.
SSH: select the saved SSH profile, press R then Y to forget the host key.
A cleared pin affects later connections to that endpoint, including other profiles using it. Protect the board physically: Wi-Fi, saved logins and other credentials in NVS are not firmware-encrypted. Local password verifiers are salted PBKDF2-HMAC-SHA256, but only 64 rounds, intended for UI protection rather than strong offline resistance. Never use the admin password as a network credential.

5. Settings and defaults
Settings item	Default / range
WiFi recovery	OFF; Enter toggles
WiFi settings	Set on first run; 2.4 GHz network scan/manual SSID
Screen size	32 × 80; 24/32/43 rows, next connection
Display font	IBM 3483; IBM 3472 / FabGL Standard
Display theme	IBM color; green / amber-style yellow / white
Date & time	Automatic NTP, GMT, 24-hour
Screen saver	OFF; 10 min, Digital clock
Alarm bell	Bell; 100% volume; Flash screen alternative
Key click	ON, 100% volume
Click frequency	450 Hz; 100–2000 Hz by 50 Hz
Click duration	6 ms; 2–20 ms by 1 ms
Admin password	OFF; 8–64 chars, confirmation
Configuration backup	Local snapshot absent on fresh config
Other Settings actions: Add connection, Delete connection, Back to connection manager. Up/Down selects. Enter toggles/reopens a submenu; Left/Right changes adjustable values, including previewing audio. Themes apply to menus and TN3270; not SSH ANSI colors. Audio/appearance preferences persist; heed any save-failure warning before powering off.
Clock configuration
Sixteen fixed time-zone presets: GMT, Newfoundland, Atlantic, Eastern, Central, Mountain, Pacific, Alaska, Hawaii, United Kingdom, Central Europe, India, China / Singapore, Japan, Sydney and New Zealand. POSIX zone rules implement local daylight saving for applicable presets, including Newfoundland's half-hour offset.
Automatic uses pool.ntp.org and time.nist.gov. Manual entry accepts strictly YYYY-MM-DD HH:MM:SS in 24-hour local time, 2020–2037 (32-bit time_t). Rejects impossible dates and skipped DST hours; repeated autumn hour resolves to standard time. Apply selects Manual and stops SNTP; choose Automatic to restart it. Source, zone and format survive reboot, wall-clock time is not restored from flash. Power loss requires another manual entry if offline. Local time continues during transient network loss.

6. Screen savers and redesigned status displays
Screen saver menu: enable/disable, idle hours/minutes (1 minute to 23h59m), Display style, Moving text, speed, colors, rotation, independent password and back to Settings. Ten choices: Blank screen, Moving text, Matrix rain, Digital clock, Bouncing bubbles, Starfield, Mystify, Comet trails, Fireworks, Random. Random selects among eight animated styles, excluding Blank and Random, normally avoiding consecutive repeats.
Digital clock retains its 80-pixel time height when space permits and adds a smaller 32-pixel date underneath. Moving text retains 32-pixel height when space permits. Both use smooth glyphs and changed-pixel rendering. Date/time bounce together. Blank offers no animation; others move. Saved style IDs 4, 7, 8 migrate from analog clock, mainframe monitor, radar to bubbles, comets, fireworks. No separate analog-date controls remain.
Live preview: 256 × 180 pixels, 15% of 640 × 480, clipped inside its right-hand frame. Updates when choosing style, speed, color and rotation, even when idle saver is disabled. Preview does not lock; actual saver consumes the wake key and requires its own password if enabled. Host sessions continue. Speed Slow/Normal/Fast; color Auto/Cyan/Green/White/Yellow/Blue/Magenta/Red; rotation 30/60/120/300 seconds. Fresh defaults Normal, Auto, 60 seconds. Moving text supports up to 32 printable ASCII characters, default ESP3270. No separate brightness control.
Shared menu footer
Settings, Connections, System Information, Help and Date & time share rows 23 (full-width relative -100 to -40 dBm meter) and 24 (IP/state, uptime, version, ISO date and local time at right). Row 22 holds messages and hints. IBM meter green ≥ -67 dBm, yellow ≥ -80 dBm, red below -80 dBm; other themes use their ink. Offline is empty. Footer refreshes every 500 ms with cached row changes; the same network sample supplies all terminal RSSI readings every 2 seconds or on link change.
Terminal status priority
80 columns; full saved hostname and port, critical state/keyboard warnings, 3270 cursor and local date/time have precedence. RSSI (e.g., -65 dBm; unavailable -- dBm), optional model/geometry/online fields yield space where needed. Date/time/cursor may be omitted only if they cannot fit. No Alt+F12 labels on any terminal; no SSH peer indication in 3270. The real navigation shortcuts are unchanged. No host display rows are sacrificed.

7. Local administration and configuration backup
Admin password restricts Settings, WiFi and E/U/L/R. Unlock Settings, then Esc to Connections to edit. Reset Security appears when administrator protection is enabled and unlocked and revokes authorization without closing sessions or erasing records. Reboot relocks. Saver password is independent; waking the saver does not change administrator authorization. Each password is 8–64 characters, confirmed, and requires the current password to change or disable. There is no master password. Full flash erase and reflash is the last resort if forgotten and permanently removes credentials, pins, all preferences and local backups.
Backup and restore
Disconnect both sessions before opening Settings > Configuration backup. There are five options: Save / replace local snapshot, Restore local snapshot, Export to USB Serial, Import from USB Serial, Back to Settings.
1. For a local snapshot, select Save / replace local snapshot. It survives reboot, not full flash erase. Restore local snapshot replaces ordinary configuration after confirmation.
2. For an external copy, open Serial Monitor at 115200 and select Export to USB Serial. Copy the complete single ESP3270CFG1: line to a local text file. Retain it outside the board.
3. To restore externally, choose Import from USB Serial, paste the entire line in Serial Monitor and send with Newline. There is a two-minute inactivity timeout. Wait for successful validation; press Y on VGA to restore and reboot, or Esc to cancel.
The restore journal is applied before networking. After a successful restore, the first boot is manual; auto-connect resumes on later boots. If storage cannot open or journal application fails, connections are blocked; Enter reboots and retries. Do not erase flash until a portable backup is safe.
Included in CFG1	Not included
Profile names, hosts, ports, transports, auto-connect and recovery	Wi-Fi data, saved logins, admin and saver passwords
Screen, font, theme, bell/click settings	TLS/SSH pins and slot history
Saver enable, timeout, style and moving text	Clock source, zone, format; saver speed, colors, random rotation
The same exclusions apply to local CFG1 snapshots. Restore does not overwrite existing sensitive records; no secret data is carried to a new board. Backups contain endpoints and preferences, so store privately. CFG1 is a 1527-byte versioned record, serial-encoded in hex with CRC32; checksum detects corruption, not authenticity. A new style ID may not restore to firmware that predates it.

8. Troubleshooting and validation
Symptom	Check / remedy
Blank VGA or reboots at Wi-Fi	Allow initialization, check 640 × 480 display, correct board and working PSRAM. Earlier non-PSRAM v1.2 is not validated.
IDE exits during compile	Use Compile_ESP3270.cmd; send ESP3270_compile.log or Reliability Monitor error.
Compile succeeds, COM port missing	Reconnect USB data cable; select current Tools > Port.
Wi-Fi not found	Use 2.4 GHz, scan again or enter hidden SSID manually; confirm password. Disconnect both slots before changing Wi-Fi.
Host unreachable / wrong screen	Confirm hostname, port, protocol and host availability. Try 24-row mode for hosts requiring it. Reconnect after changing size.
3270 keyboard locked	Left Ctrl sends local RESET/unlock; host still controls AID responses.
TLS/SSH pin mismatch	Stop; verify expected certificate/key change independently, then use documented reset.
Slot RAM low / second session fails	Close the other slot, retry, inspect System Information; check usable PSRAM and internal heap.
SSH shell renders oddly	TERM=xterm is partial; try a simpler terminal application or terminal configuration.
Date/time unset	Check time zone and NTP connectivity; set manually if offline.
Saver not visible / fallback	Check enable and timeout, idle keyboard, preview style, and safe RAM.
Preferences not saving	Heed warning; avoid powering off; retain portable backup before repairs.
Validation and credits
Build 183's supplied README reports 4,929,120 host formatter combinations, shared RSSI cache checks, 107,136 calendar cases and 2,160 clock/text raster comparisons. Earlier builds tested preview clipping, moving geometry, saved options, and shared footer caching. These are host-side tests, not a complete Arduino compile or physical-board acceptance test. Check live TCP/TLS/SSH, switching, clock rollover, menu spacing, dBm, saver wake and persistence on the target board.
ESP3270 by Centar; TLS adaptation from ESP3270alt (Centar / Moshix). IBM 3483/3472 ROM-derived fonts fitted to eight-pixel cells; font source: https://github.com/moshix/ibm3483 (redistribution permissions not verified). FabGL and LibSSH-ESP32 (https://github.com/ewpa/LibSSH-ESP32). Documentation based on Build 183 source header, implementation, supplied README and earlier v2.10 User Guide; firmware sources have not been changed.

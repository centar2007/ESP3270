ESP3270 3.00 User Guide
Build 170 — TN3270 TCP/TLS and SSH terminal for the TTGO VGA32
ESP3270 turns a compatible ESP32 VGA board into a stand-alone terminal for IBM-compatible mainframe sessions and remote SSH shells. It uses a VGA monitor, a PS/2 keyboard and Wi-Fi; a separate computer is not needed during normal operation.
Build 170 retains the splash-free Build 165 connection system and adds an internet-synchronized clock with seconds, selectable time zones and 12/24-hour display, plus a moving digital clock screen saver. Saved connections and existing preferences are retained on normal updates.
Quick start
1.	Connect the VGA monitor and PS/2 keyboard with the board powered off; then apply power.
2.	On the first boot, scan for Wi-Fi and enter your network password.
3.	Select a saved connection with Up/Down and press Enter. For SSH, enter your username and password if prompted.
4.	Press Alt+F12 to return to the connection manager. Open another profile if you need a second terminal, then use Alt+Tab to switch.
Find a topic
Topic	Page
Installation, update and first boot	2
Wi-Fi and saved connections	3
Connection manager and two sessions	4
3270 and SSH keyboard reference	5
Auto-connect, Auto-login and Wi-Fi recovery	6
Display, clock and audio settings	7
Screen saver and local security	8
Connection security and trusted server identities	9
Configuration backup and restore	10
Troubleshooting and technical limits	11

Installation and updating
Hardware
⦁	TTGO VGA32 v1.4 with working PSRAM (4 MB recommended). Earlier releases also ran on v1.2; the current full-resolution build is not validated on v1.2 without PSRAM and may reboot at Wi-Fi startup. Other boards may require pin/configuration changes.
⦁	A 640×480, 60 Hz VGA monitor and PS/2 keyboard connected to keyboard port 0. A speaker or headphones on the board's audio jack are optional.
⦁	USB data cable and a computer with Arduino IDE for flashing and Serial Monitor.
Arduino configuration
Component	Tested/recommended configuration
Board	ESP32 Dev Module
ESP32 boards package	2.0.17 (not the 3.x core)
PSRAM	Enabled on PSRAM-equipped boards
FabGL	1.0.9; retain stock library settings
LibSSH-ESP32	5.10.0 baseline; required if SSH is enabled
Serial Monitor	115200 baud
Flash/partition scheme	Keep the settings known to work on your board
Compile and upload
1.	In Arduino IDE, install the ESP32 board package and the two libraries above. Select ESP32 Dev Module, the correct serial port and PSRAM setting.
2.	Open ESP3270_v3_00_Build170.ino. If prompted, allow Arduino to create a folder with the same base name as the sketch.
3.	Select Verify, then Upload. If the partition has insufficient application space, review the flash size and choose an appropriate larger application partition for your board.
4.	On update, keep Erase All Flash Before Sketch Upload disabled and the same partition layout to preserve saved settings. Export a portable backup first (page 10).
For a build without LibSSH-ESP32, set ESP3270_ENABLE_SSH to 0 in the sketch. The screen starts blank during initialization, then displays the manager (Wi-Fi setup on first boot). Full-resolution operation without PSRAM is not guaranteed.

Wi-Fi and saved connections
Join your network
1.	On first boot, select Scan for WiFi networks. Later, open Settings > WiFi settings, or press W in the connection manager.
2.	Choose a listed 2.4 GHz network. For a hidden network, choose Enter SSID manually. Press R to rescan if necessary.
3.	Enter the password, or leave it empty for an open network. F2 toggles password visibility while entering text.
4.	Wait for connection. The manager footer shows the device IP address and signal level in dBm.
Disconnect both sessions before changing Wi-Fi. Forget saved WiFi network removes the stored network and disconnects the radio. Normal boots use the saved network automatically.
Default profiles
Name	Host	Port	Type
Forum3270	www.moshix.tech	2023	3270 TLS
Forum3270	www.moshix.tech	2300	3270 TCP
Both profiles are supplied with Auto-connect and Auto-login OFF. They are editable and deletable. The addresses and ports are the built-in defaults, not a guarantee that an external service is reachable.
Add a profile
1.	Open Settings > Add connection. Select 3270 for a mainframe service, or SSH for an interactive shell.
2.	Enter a name, hostname or IPv4 address, and port (1–65535). Use the port configured on your host; common examples are 3270 and 22 for SSH.
3.	For 3270, press T or Left/Right to select plain TCP or TLS on the transport screen. Press U if you want startup Auto-connect. Enter saves the profile.
4.	For SSH, set Auto-connect with U or Left/Right, then Enter saves. The username is entered at login unless Auto-login is configured separately.
Saved profiles are limited to 12 TCP/TLS entries plus four SSH entries. To edit one, select the profile and press E. To remove one, open Settings > Delete connection, select it, and confirm Y.

Connection manager and sessions
The two numbered session rows at the top are independent terminal slots, not the saved profile list. Below them are saved connections and the Settings, System Information and Help actions.
Action	Key or selection
Open manager from either terminal	Alt+F12
Navigate rows	Up/Down
Open a new connection	Enter on saved profile
Resume a running connection	Enter on online slot
Reconnect last successful endpoint	Enter on offline slot (matching saved profile required)
Close one connection	Backspace on its numbered slot
Switch live terminals	Alt+Tab
Resume last terminal	Esc from manager
Local help	F1 in manager
Use two sessions
1.	Open a profile and complete login.
2.	Alt+F12, select another saved profile, and press Enter. Any mix of TCP, TLS and SSH is supported, including two connections to the same profile.
3.	Alt+Tab switches between the live sessions. Both may receive data while the other owns the display and keyboard.
4.	To disconnect, return to the manager and press Backspace on the appropriate numbered slot. The saved profile is not deleted.
The same endpoint may be opened twice, but available internal RAM, working PSRAM and the server determine whether the second connection can open. If the memory guard refuses or closes a connection, retain the working session rather than repeatedly forcing a retry.
Understand the slot states
ONLINE is established; PENDING is opening; CLOSING is releasing resources. OFFLINE is a recalled endpoint; RECONNECT is queued recovery; NO PROFILE means the remembered profile no longer matches. EMPTY has no recorded connection.
Use System Information for live memory/network details. Left/Right or PgUp/PgDn selects the second page with per-slot endpoint, state, dimensions and last known close reason for this boot.

Terminal keyboard reference
3270 keyboard
PC keyboard	3270 action
Enter, Right Ctrl, keypad Enter	ENTER (submit fields)
Left Ctrl	RESET (unlock keyboard)
Esc	CLEAR
F1–F12	PF1–PF12
Shift+F1–F12	PF13–PF24
PgUp / PgDn	PF7 / PF8
Shift+PgUp / Shift+PgDn	PF19 / PF20
Alt+1 / Alt+2 / Alt+3	PA1 / PA2 / PA3
Tab / Shift+Tab	Next / previous unprotected input field
Home / End	First input field / Erase EOF
Insert	Toggle insert mode (INS indicator)
Backspace / Delete	Delete left / at cursor
Arrow keys	Move cursor
The bottom status line shows host and port, local time with seconds, connection state, keyboard lock/error messages, insert state and cursor position. Long hostnames may be abbreviated; the port remains visible. X SYSTEM means the keyboard is locked; wait for the host or use Left Ctrl to reset when appropriate.
SSH keyboard and applications
SSH uses ordinary shell controls, including letters, cursor keys, Tab, Ctrl+C, Escape and function keys. Escape is forwarded to the remote application, including the Hercules console toggle. Alt+F12 remains local; Alt+Tab switches sessions.
The shell requests TERM=xterm and an 80-column terminal at the selected row count. The status line includes the same local clock with seconds as 3270. ANSI colors, alternate screens and scrolling are supported; busy Wi-Fi may slow htop or cmatrix. No full Unicode, full xterm graphics or scrollback.

Automatic connection and login
Feature	When it acts	Default
Auto-connect (U)	Open selected saved profiles at normal startup (up to two).	OFF
Auto-login (L)	Submit stored credentials when a connection requires login.	OFF
WiFi recovery	Open a fresh connection after confirmed Wi-Fi loss.	OFF
Set up Auto-login
1.	In the manager, select the saved profile, not a numbered slot. Press L. If administration is locked, unlock Settings, then return to the manager.
2.	For 3270, choose method 1 (username, Tab, password, Enter) for one formatted screen, or method 2 (username, Enter, password, Enter) for separate username and password screens. For SSH, press Enter for native login.
3.	Enter the username and password. At the confirmation screen, press Y to save and enable. The Login column shows ON.
4.	Disconnect and reconnect to test. If the 3270 layout does not match the expected input fields and hidden password field, finish login manually.
Press L, then D, to disable Auto-login and remove its saved credentials. The old Learn workflow is no longer needed. Editing the profile identity removes the previous saved login. Normal manual SSH login allows a different username each time when Auto-login is off.
Auto-connect and recovery
Press U on the saved profile to toggle startup Auto-connect. It is separate from Auto-login: with only U enabled, authentication is still manual. After a crash or the first boot following restoration, startup connection attempts are suppressed.
In Settings, enable WiFi recovery if desired. A confirmed Wi-Fi outage queues established sessions for one fresh reconnect per affected slot after Wi-Fi stabilizes. Host logoff, a manual disconnect, authentication or pin failure, and RAM-related closure do not trigger retries. Keyboard input cancels remaining recovery; the screen saver pauses it. A reconnect is not a restored server-side session.
Security: Saved credentials are stored in flash without additional encryption. Plain TCP exposes them on the network. Use encrypted transports for sensitive logins.

Display, clock and audio settings
Alt+F12 > Settings. Up/Down selects; Enter opens or changes; Left/Right adjusts. Esc returns. Saved settings persist between reboots.
Display
Setting	Options and behavior
Screen size	24, 32 or 43 rows × 80; default 32. Applies to the next connection.
Display font	IBM 3483 (default), IBM 3472, FabGL Standard. Changes menus and terminal font.
Display theme	IBM color (default), green, amber-style yellow, or white. Affects menus and 3270; SSH retains ANSI colors.
3270 models: 24 rows = IBM-3278-2-E; 32 = IBM-3278-3-E; 43 = IBM-3278-4-E.
All modes use 640×480 VGA. Select 24 rows for hosts requiring model 2.
Internet clock
Clock time zone defaults to GMT (UTC); Newfoundland adjusts for daylight saving. Enter or Left/Right cycles zones. Clock format toggles 24-hour (default, 21:35:42) or 12-hour (09:35:42 PM).
Both terminals and the saver use the saved selections. Wi-Fi starts SNTP sync (pool.ntp.org or time.nist.gov); dashes show until time is valid. Time continues through temporary outages.
Audio
Setting	Adjustment	Default
Alarm bell	Enter: bell or screen flash; Left/Right: volume	Bell, 100%
Key click	Enter: ON/OFF; Left/Right: volume	ON, 100%
Click frequency	100–2000 Hz, 50 Hz steps	450 Hz
Click duration	2–20 ms, 1 ms steps	6 ms
Volume: 0–100% in 5% steps, independently for bell and click. Flash screen is the silent host alarm.
SAVE FAILED: wait for a successful retry before powering off.

Screen saver and local security
Screen saver
1.	Open Settings > Screen saver and turn it ON. It is OFF by default, with a 10-minute timeout and Digital clock selected. A previously saved style is not overwritten.
2.	Set Idle hours and Idle minutes (1 min to 23 h 59 min). Select Blank screen, Moving text, Matrix rain or Digital clock. The clock moves continuously, bounces off the edges, and displays seconds using the selected 12/24-hour format.
3.	For Moving text, select Moving text and Enter to edit. Up to 32 printable ASCII characters are allowed; clear input to restore ESP3270.
4.	Select Preview selected style with Enter to test. Press any key to wake. If protection is enabled, enter the screen saver password.
The saver uses keyboard inactivity, not network inactivity. Connections continue in the background; server-side idle limits still apply. The wake key is not forwarded to the host.
Administrator password
Open Settings > Admin password. Protection is OFF by default. To enable it, enter and confirm an 8–64-character password to enable it. When ON, this password is required to open Settings and W, and blocks E, U, L and R profile actions until authorized.
After unlocking Settings, press Esc to return to the manager with administrator access still enabled. Reset Security appears under Settings only in this unlocked state. Select it and press Enter to relock; the menu item disappears. Reboot relocks administration as well.
Screen saver password
Screen saver password protection is OFF by default. Select Screen saver password within the saver menu to enable a separate 8–64-character password. It protects waking the display, not booting the device. Turning the saver off disables its automatic activation. The saver does not relock or unlock administration.
Changing passwords: Both password settings require the current password to change or turn protection off. There is no built-in recovery or master password.
Forgotten password: The recovery procedure is a full flash erase followed by reflash. In Arduino IDE, enable Erase All Flash Before Sketch Upload for that upload only. This deletes all local profiles, Wi-Fi settings, passwords, trust records and local backup; it is not a normal update.
These passwords are local interface locks, not protection against a person with physical flash access. The firmware uses a fast salted 64-round PBKDF2 verifier for responsiveness, not strong offline resistance.

Connection security
Choose the transport your server actually supports. ESP3270 does not silently switch an encrypted profile to unencrypted TCP.
Transport	What it provides
3270 TCP	Plain Telnet TN3270. No network encryption; login and screen data can be intercepted.
3270 TLS	Direct encrypted TLS on the host's TLS port. Pins the SHA-256 leaf certificate.
SSH	Encrypted interactive shell with a pinned SHA-256 server host key; password authentication.
First connection
TLS and SSH automatically trust and store the server identity on first use. There is no first-use confirmation screen and no independent certificate-authority or host identity verification. Make the first connection over a trusted network to a known endpoint. This is trust on first use (TOFU).
A certificate or host key changes
Later connections must match the stored identity. If a connection is refused because the fingerprint changed, do not simply clear the pin to bypass the warning. First confirm the change and the intended endpoint with the server administrator.
1.	For TLS, select the saved profile and press E. Retain the correct name, host and port. At the TLS transport screen, select TLS and press R. Confirm Y to forget the certificate, then press Enter to return with the same profile.
2.	For SSH, select the saved SSH profile in the manager and press R, then Y. This forgets the host key.
3.	Reconnect only after independently confirming the server change. The next connection automatically pins the new presented identity.
Pins are scoped to endpoints. Removing a pin affects future connections to that endpoint, including other profiles. Deleting a profile does not automatically remove its trusted server identity. Admin protection gates these actions.
Protect saved information
Wi-Fi and saved login passwords are stored locally without additional firmware encryption. TLS/SSH cannot protect against physical flash access. SSH supports password authentication only; public-key and keyboard-interactive/MFA are not implemented.

Configuration backup and restore
Open Settings > Configuration backup with both numbered slots disconnected and all connections fully closed. If Settings protection is enabled, authenticate first.
What is in a backup?
Included	Not included
Saved profile names, host addresses, ports and transport types; Auto-connect flags	Wi-Fi network name/password; SSH and 3270 Auto-login credentials or records
Wi-Fi recovery, screen size, font, theme, audio and saver options/text	Admin and saver password records, TLS certificate/SSH host-key pins, numbered slot history, clock time zone and 12/24-hour format
Save or restore a local snapshot
Choose Save / replace local snapshot and press Enter. This stores one verified snapshot on the board; a new snapshot replaces the old one. Restore local snapshot reads it and presents a confirmation. A local snapshot survives normal reboot but not full flash erase.
Export and import a portable backup
1.	Open Arduino Serial Monitor at 115200 baud before exporting. Choose Export to USB Serial on the VGA menu.
2.	Copy the entire single line beginning ESP3270CFG1: into a text file on your computer. Do not add spaces, change characters or include unrelated log messages.
3.	To import, choose Import from USB Serial. Set Serial Monitor line ending to Newline. Paste and send the complete saved line. An idle import times out after two minutes.
4.	Check the profile count and replacement warning on VGA. Press Y to restore, or Esc to cancel. Restoration validates the record, saves a journal and reboots. The first restored boot requires manual host selection; startup Auto-connect resumes on a subsequent normal reboot.
A restore replaces saved profiles and ordinary preferences, not existing passwords, Wi-Fi, saved logins, pins, slot recall or clock time zone/format. Matching endpoint-bound logins continue to apply. On a fresh board configure excluded items separately.
Interrupted restore: The journal is retained and retried at boot. If restoration fails, host connections are blocked; Enter retries by rebooting. Keep an external backup before considering a full flash erase.

Troubleshooting and technical limits
Symptom	What to check
Compile error / invalid object format	Confirm the tested board package and library versions (p. 2). Remove stale build cache or reinstall the affected library if necessary.
LibSSH compiler warnings	Warnings about discarded const qualifiers or deprecated SCP functions are non-fatal if Verify succeeds. Leave the working library unchanged.
Upload: COM port does not exist	Compilation succeeded but the board is not available on that port. Reconnect USB, check Device Manager, and select the current Tools > Port. Try another data cable if needed.
Wi-Fi missing or unstable	Use 2.4 GHz, check password and signal, and rescan. Try closer to the access point. Lower signal and packet loss can affect fast SSH screen updates.
TLS memory failure / second slot refused	Confirm PSRAM is enabled and reported in System Information. Close the other session, retry once, and keep the normal full-resolution VGA configuration.
SSH fails or pauses	Verify host/port, password authentication and supported key algorithms. Test one session alone; check Wi-Fi signal, then inspect the 115200-baud serial log.
3270 login layout incorrect	Try 24 rows for model-2 hosts. Check TCP vs TLS port and the correct Auto-login method. For X SYSTEM, wait for the host or press Left Ctrl.
Host key/certificate mismatch	Confirm the server change with its administrator before forgetting a pin. See page 9.
Settings SAVE FAILED or restore blocked	Wait for the save warning to clear. For failed restore/storage-open error, Enter reboots to retry. Keep portable backup; erasing flash is destructive.
Technical limits
Two slots are a maximum, not guaranteed on every board. Encrypted connections need sufficient internal RAM and working PSRAM. RAM guards may refuse or close a newer connection. TN3270 lacks TN3270E negotiation, printing, full graphics and APL; SSH lacks full Unicode and scrollback. Eight VGA colors approximate extended SSH colors.
Clock shows dashes: check Wi-Fi and internet access to the time servers.
Credit: ESP3270 by Centar. TLS integration adapted from ESP3270alt (Centar / Moshix). Built on FabGL and LibSSH-ESP32.

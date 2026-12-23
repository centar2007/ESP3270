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

ESP3270 by Centar
Version 3.10, Build 183
SCREEN SAVER GUIDE
========================================================================

This supplement accompanies the Version 3.10 User Guide and Technical
Manual for Build 183. The other terminal, connection, screen size,
keyboard, audio and security instructions are in the current guides.
TCP, TLS and SSH terminal status lines now show the same local date
and time as the shared menu footer when space permits. Version 3.10
also shows the cached WiFi RSSI reading in dBm on terminal status rows.

QUICK START
-----------
1. Press Alt+F12 to open the Connection Manager.
2. Open Settings, then Screen saver. Unlock administrator settings
   first if your current configuration requires it.
3. Highlight Display style and use Left/Right to choose a style.
4. Set the desired idle hours/minutes and turn Screen saver ON.
5. Watch the live preview in the right-hand box. It updates as you
   change styles, speed and colours, even with automatic activation OFF.
6. Press Esc or choose Back to Settings to leave the setup page.
7. When the real idle saver activates full-screen, press a key to wake.
   If the separate screen saver password is enabled, enter it to unlock.
   The wake key is not sent to the host.

During the screen saver, established TCP, TLS and SSH sessions continue
to be serviced in the background. Local administrator authorization
is not changed. The inset preview never activates password protection.

DISPLAY STYLES
--------------
Blank screen       Black display with no animation.
Moving text        Bouncing 32-pixel-high native-raster lettering
                   when the screen is wide enough. Edit Moving text
                   to use up to 32 printable ASCII characters.
Matrix rain        Descending animated streams of characters.
Digital clock      Bouncing HH:MM:SS clock, at the existing 80-pixel
                   cell height when space permits, with the local
                   YYYY-MM-DD date centered below it. Both lines bounce
                   together, including in the live preview. Respects
                   Settings > Date & time (source, zone and format).
Bouncing bubbles   Eight colored outline bubbles bounce around the screen.
                   Each moving bubble has a small moving highlight.
Starfield          Perspective star motion away from the centre.
Mystify            Bouncing coloured polygons with four trailing
                   outlines.
Comet trails       Eight comets and coloured tails travel diagonally,
                   wrapping beyond the display edges.
Fireworks          Launching rockets and moving particle bursts erupt
                   at changing, randomly selected screen locations.
Random             Picks one of the eight non-blank animated styles
                   and changes it after the selected rotation interval.
                   Avoids immediate repeats under normal conditions.

CLOCK WITHOUT NTP
-----------------
Open Settings > Date & time, choose the local time zone and select
Set date & time manually. Enter YYYY-MM-DD HH:MM:SS (24-hour input,
2020-2037). Delete clears the field; Enter applies; Esc cancels.
Manual entry selects Manual and stops NTP. Choose Automatic (NTP)
to resume synchronization. Clock mode and display settings are saved;
set the time again after a power outage if NTP is unavailable.

APPEARANCE SETTINGS
-------------------
Animation speed:     Slow / Normal / Fast
Saver colours:       Auto / Cyan / Green / White / Yellow / Blue /
                     Magenta / Red
Random rotation:     30 / 60 / 120 / 300 seconds

Auto colours preserves the original cyan moving text and digital clock,
green Matrix rain and multicolour geometric animations. A specific
colour makes the saver monochrome. The speed setting changes animation
pacing, not actual clock time. The live preview shows the chosen
appearance settings in a 256x180-pixel area on the right. No separate brightness control
is provided: the eight-colour VGA palette and terminal calibration stay
unchanged.

DEFAULTS AND SAVED SETTINGS
---------------------------
Fresh configuration: saver OFF, timeout 10 minutes, Digital clock,
Normal speed, Auto colours, random rotation 60 seconds.
Earlier saved timeout, enabled state, moving text and passwords
are retained on upgrade. Saved style IDs for the former analog clock,
mainframe monitor and radar automatically select Bouncing bubbles,
Comet trails and Fireworks respectively. Other style IDs are unchanged. The new appearance options are stored locally
in flash. The existing CFG1 portable configuration backup layout stays
the same, and includes the expanded style ID. Appearance options are
local-only and are not included in that legacy portable backup. A CFG1
backup containing a new style cannot be restored on an earlier firmware
that does not support it. The earlier styles still use their original
saved encoding.

BUILD / MEMORY NOTES
--------------------
Use the same ESP32 Arduino/FabGL/LibSSH-ESP32 setup as Build 171.
No additional display library and no second framebuffer are required.
Geometric effects use a small temporary scene allocation (approximately
2.0 KiB), preferably in PSRAM, released when waking, leaving a
geometric style or leaving the preview page. When insufficient safe memory is available, ESP3270
falls back to the digital clock instead of taking the last internal RAM
needed by an established session. A random rotation can encounter this
fallback. The legacy moving text and clock retain their native raster
font and changed-pixel rendering.

The full-screen geometric compositor uses only moving shapes, with no
stationary backdrop, dial, border, caption or telemetry readout. The
preview box has a thin border only while the settings menu is visible.
The moving text/digital clock retain native raster fonts and changed-
pixel rendering. Matrix rain, Starfield and Mystify are retained.
Animations reduce fixed-image exposure; they do not guarantee that
every possible display is immune to burn-in.

SUGGESTED HARDWARE CHECK
------------------------
In the live preview, select Bouncing bubbles, Comet trails and Fireworks.
Check motion, edge bounces and wrapping, and verify that options remain
visible and the highlight can be moved without flashing the preview.
Set a one-minute timeout and confirm the actual full-screen saver still
activates with no stationary preview border or other menu graphics.
Preview Random with 30-second rotation for several transitions. Test
the shared signal meter and date/time line on Settings, Connections,
System Information and Help while connected and
disconnected. Confirm there is no flicker during RSSI/clock updates.
Reboot to confirm appearance settings and password wake protection.
Full board compilation and physical VGA testing are still required.
========================================================================

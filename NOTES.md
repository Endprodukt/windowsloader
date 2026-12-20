# windowsloader: development notes

How windowsloader is developed, how it is built, what is left to do and the known bugs. What works, game by
game, is in [GAMES.md](GAMES.md); how to use it, in [README.md](README.md). The detailed journal kept until
16/12/2026 is in this file's git history.

## Principles

### Fix the cause

- Find why it fails before changing the code: the game's log, a debugger, the disassembly.
- Never hide a crash, an error box or a frozen game: correct the emulation instead.
- Say what is proven and what is only suspected. A fault that cannot be reproduced gets no blind fix.
- A patch of a game's code applies only to the known version, once the bytes in place are checked.

### Test

- Try every change in the game it is for, not only at compile time. When the game is missing, write a
  small program that makes the same calls.
- Build and test in 32 and 64 bits, without warnings.
- A change in shared code (display, controls, sound, files, network) is also tried on other games, of
  other platforms.
- What depends on hardware (wheel, force feedback, graphics card, link) is confirmed on a real cabinet.
  A link is confirmed with two.
- Write down what was not tested.

### Compare A/B whenever possible

- Run the version before and the version after in the same conditions: same machine, same settings,
  same sequence of keys.
- Change one thing at a time.
- Compare measurements: log lines, frames per second, captures, values sent to the wheel.
- Repeat the runs, and swap their order, when the fault does not happen every time.

### Support every screen, modern or CRT

- Modern screens: Full HD and above, 16:9 and the other wide formats.
- CRT screens in low 4:3 resolutions: 320x240, 512x384, 640x480.
- CRT super-resolutions, very wide modes that the screen shows in 4:3: 1024x384, 1280x240, 1920x240. The
  picture's shape comes from the screen's, not from the number of pixels.
- The game, the picker and the Tab menu must all stay whole and readable at each of these sizes.
- A change in the display is tried on at least one size of each kind.

### Document

- README.md: the options and how to use them. GAMES.md: one sheet per game. This file: the
  principles, the build and the roadmap.
- Comments in the code give the reason and the rule, not the story of the tests.
- A text shown to the user is marked `wl_tr` or `WL_N`, then translated in `lang/en.po`.
- A commit message says what changes for the user and why.

### Name the outputs

The same names as linuxloader's, so that BackForceFeeder finds them everywhere:

- `Lamp` + the use, in CamelCase: `LampStart`, `LampView1`, `LampBoost`, `LampBrake`. `LampStart`, `LampView1` to
  `LampView4` and `LampLeader` are Supermodel's names, not MAME's (`Start_lamp`); the others follow their style.
- The same use has the same name in every game: the nitro's lamp is `LampBoost`.
- Then the place, the colour or the number: `LampRingTop`, `LampSideRed`, `LampView2`. `L` and `R` for a side of the
  cabinet: `LampDriverL`; a direction button's is `LampLeft`, `LampRight`. A single view button's is `LampView1`.
  `LampLeader` is either of the driver's lamps.
- What is not a lamp has no `Lamp`: `CoinMeter`.
- `RawLamps` and `lampN` stay sent beside the names, unchanged: settings rely on them. A name once released does not
  change either.
- The value is 0 or 1; the brightness, where the game gives it, goes apart (`brightStart`), 0 to 255. The
  lamp is 1 from half of it on, so that a fading one flashes (the same in linuxloader).
- Name only what is known, from the game's output test or its code. Without a known use: the label of the game's test
  (`LampRed1`), or `LampCabinet1` for a lamp of the cabinet. The rest stays `lampN`.
- Taken in linuxloader, to use again for the same uses: `LampHead`, `LampKeypad`, `LampSeat`, `LampUp`, `LampDown`,
  `LampLeft`, `LampRight`, `LampRed1` and `2`, `LampBlue1` and `2`, `LampSpeakerRed`, `Green` and `Blue`, `LampTailA`
  and `B`, `LampTailpipe` (`White`, `Blue`), `LampIntrude`, `LampCabinet1` and `2`, `LampRing1` to `4`, `Lamp3D`,
  `LampTunes`, `LampTopSpeaker`, `LampDashRed`, `Orange` and `Blue`, `LampTopRed`, `White` and `Blue`.
- A lamp gets its name with `wl_outputs_lamp_outputs` (`outputs.h`), one that has a brightness with
  `wl_outputs_declare_value` (as Super Bikes 2's); list the names in the game's sheet in GAMES.md.

### Have the code reviewed before each commit

- A separate session, which did not write the code, reads the whole diff. It is given the diff and the
  goal, not the author's conclusions.
- It looks for errors, regressions on other games, missing bounds checks and comments that are wrong.
- Each remark is fixed or answered, and the tests concerned are run again, before the commit.

## Build

Visual Studio 2022 or 2026 with the C++ workload, CMake 3.21 or later, and vcpkg (the one bundled with
Visual Studio works). From a Visual Studio Developer Prompt, or with `VCPKG_ROOT` pointing to vcpkg:

```
cmake --preset msvc-x86
cmake --build --preset msvc-x86-release
cmake --preset msvc-x64
cmake --build --preset msvc-x64-release
```

Both presets are needed, since the DLL has the bitness of the game. Everything lands in `bin/Release`.
More in [README.md](README.md), "Build".

### Make a release

1. `python scripts/lang_update.py`, then `python scripts/lang_update.py --check`: no text may be left
   without a translation.
2. Configure both presets with the archive's number of the day, `-DWL_BUILD_NUMBER=<n>` (the highest
   one of that day plus one), then build both.
3. Put in the archive the five programs of `bin/Release` (`windowsloader.exe`, `windowsloader64.exe`,
   `windowsloader32.dll`, `windowsloader64.dll`, `wl_avsboot.exe`), `lang/en.po`,
   `lang/windowsloader.pot`, `README.md`, `GAMES.md`, `LICENSE` and `RELEASE.txt` (what is new, what was not
   tested). Its name: `windowsloader-<version>-<yyyymmdd>-<n>-njz3-windows.zip`.
4. Unpack it elsewhere, compare it with the source files, and run `--list-games` with both launchers.
5. Note its size and SHA-256.
6. Configure both presets again with `-DWL_BUILD_NUMBER=`, so that later builds do not take the
   release's number.

## Roadmap

### Next release

- Build and test the whole code with the real Sega card reader (pull request #10), and tell the users
  what it changes for existing profiles.
- Ship the completed English translation.

### To fix first

- The menu's texts that are out of date (see Shared code).

### To check next

- D1GP Arcade, Valve Limit R, Wasteland Racers: the link without DirectPlay's NAT helper.
- Mario Kart DX 1.18 and Initial D 6 to 8: a linked race played to its end.
- Initial D and SWDC without a server: a whole race.
- The picker, the Tab menu and the games at 320x240.
- AMD graphics cards.
- The picker's right-click menu, settings window and "Afficher les jeux absents" (17/12/2026): built in 32
  and 64 bits without warnings, translations complete, not yet seen on screen. To try: each page, Save and
  "Sauvegarder pour ce jeu" (the `<short name>.ini` copy), the `.bat` launch file, opening the folder and the
  ini, a write folder (both files copied there, nothing saved when it cannot be written), the missing games
  greyed and never started (Enter, double click, menu), Escape in an open list closing only the list.
- The picker's settings window offers 21:9 and sizes wider than 16:9 only to the games with a wide picture
  (wl_game_options_wide: The Fast and the Furious, Drift, SuperCars, Initial D 8), and the internal resolution to every game (the menu knows which modules take it; the picker does not).
- `[Launcher] SHOW_MISSING_GAMES` is not yet in the default `windowsloader.ini` text (display.cpp).
- `[Outputs] OUTPUTS_MODE = WINDOWS`, MAME's Windows outputs: MAMEHooker with real lamps, and the menu's list clicked in game.
- The picker's binding by pressing (17/12/2026): the Tab menu's binding page moved to `src/common/bindui.cpp`,
  drawn by both; controls.ini's syntax, defaults, player numbering and capture moved from controls.cpp to
  `src/common/controlsini.cpp`; the picker reads the controllers with SDL3 (`src/launcher/pads.cpp`) while its
  settings window is open. Built 32 and 64 bits without warnings. Seen on screen in the picker (64-bit): the
  devices listed (keyboard, three controllers as JOY0 to JOY2), the keyboard's page, Map, Add, Default, Escape
  cancelling the capture only, Enter captured (also by WM_KEYDOWN: a press too short for the polling), the
  text fields taking the new values. Not yet tried: a controller's capture (its axes, buttons, a pedal),
  Unmap and Reset, the JOY numbers against a game's log, a controller plugged in while the window is open,
  and the Tab menu's controls page after the move.

### To finish

- Raw Thrills games: the Tab menu, seen over Batman only, and the lamps, exported for Super Bikes 2 only.
- The lamps' names (`LampStart`...): which lamp is which, to read in the test menus of Sonic, K.O. Drive, Initial D
  6 to 8 and THE ARCADE, Storm Racer G, Mario Kart DX, Wangan Midnight, Battle Gear 4 and Tuned, D1GP Arcade,
  Wacky Races, Road Fighters 3D and Thrill Drive 4: their number only until then.
- Global VR games: the cabinet's menu and more than one race per start.
- Thrill Drive 4: its link.

## Known bugs and open points

State on 16/12/2026. "Seen once": not reproduced since. "(to confirm)": the point comes from an old note and
may be settled. Remove a line when it is settled, and correct the game's sheet in GAMES.md.

### Shared code

Bugs:

- `LINK = AUTO` does nothing for Daytona Championship USA, whose module reads `LINK` itself.
- `LINK` is missing from the options page of several games that take it: Daytona, Ford Racing, GRID, Showdown,
  Storm Racer G, Storm Rider, Crazy Ride, Crazy Speed, Mario Kart DX 1.05 and 1.06, the Raw Thrills games but
  Dirty Drivin'. Battle Gear 4 (first edition) and Wasteland Racers have no options page, so no `CABINET`.
- The default `controls.ini`'s comments give GRID and Showdown buttons that these games do not have, and name
  only Batman for `P1_Card`. Help texts say `P1_Card` puts the card for Initial D, which reads Insert only.
- The `CABINET` help of Sega Racing Classic and Sonic still asks for test menu settings that the link now makes.

Not checked:

- Links with more than two real cabinets.
- `LINK = AUTO` on cabinets, for most games.
- The real Sega card reader as a whole, and unplugging a reader during a game.
- Serial passthrough with a real I/O or wheel board.
- At a real wheel: the direction of the force in the games whose sheet says so; the strength of the servoboard's
  effects; the direction of DirectInput effects other than springs.
- The wheel's replugging and the change of `FFB_DEVICE` from the menu.
- The emulated mouse on a PC without a mouse with a 64-bit game. Raw input and DirectInput 7 are not covered.
- `VIRTUAL_DISPLAY` with GRID and Showdown; BORDERLESS with a game that has a menu bar.
- Sound at 192 kHz. XAudio2 2.8 and 2.9 are not handled.
- The write folder with a game that copies, hides or removes files there.
- The order of the LEDs' colours for Mario Kart DX and Crazy Ride.

Not done:

- Damper and friction: not played in some games.
- The minor points of the code audit of 27/11 (about 100). The priority and medium ones are fixed.
- Temporary copies when the write folder is refused: only the Wangan games say which files they need.
- The wheel's effects remain when the game's process is killed.

Limits:

- Direct3D 9 and 11 need an unlocked, connected Windows session: otherwise no device, or no display output.
- DirectPlay refuses 127.x addresses: the links of Wacky Races, Chase H.Q. 2, D1GP, Valve Limit R and Wasteland
  Racers need two PCs. Sega Rally 3 and Dirty Drivin' refuse a second copy on one PC.
- `PRESENT = DIRECT`: no barrel curvature; with Direct3D 11 no crop either.
- A file copied once to the write folder hides later changes of the original.
- What a game's DLL does while it is being loaded escapes the redirections (src/hook). Removing that guard made
  Crazy Speed stop.
- A game that pauses on the loss of the focus other than by WM_ACTIVATEAPP is not kept running.
- The menu's controls page shows the common sections, not `[Driving.<game>]`.
- A cabinet's reboot restarts the game three times at most.
- d3d8to9: `GetVertexShaderDeclaration` is not implemented.

To decide:

- Windows Defender's false alarms, caused by the way the game is started: report them to Microsoft, or sign
  the programs.
- Licences: check upstream's before copying code of segatools, MAME, Flycast or linuxloader.

### Sega

- **Sega Rally 3**
  - Bug: about one time in four, a cabinet goes to the car choice without waiting for the other. Cause unknown.
  - Bug: with Revo's Safari, wires are drawn stretched across the picture.
  - Bug: a wheel notch in the first 1.2 s of the environments page may be lost.
  - Not checked: Revo championships from one stage to the next, their results, and Safari's time limits, perhaps
    too short. `CHASE_CAM` and `HIDDEN_CAMERAS` linked or in a championship.
  - Not done: Revo's tracks in Classic Race.
- **Daytona Championship USA**
  - Bug: New Season Edition, linked: a user's second player saw only the wheels of the first one's car. Not
    reproduced. Lead: different files on the two PCs, or `shader_cache.bin`.
  - To fix: the wheel's calibration; the New Season Edition's display.
  - Not checked: the simulated drive board at a wheel; `VSYNC = ON` against the jumps in borderless.
  - Limit: no test menu; it crashes at the start without any screen.
- **Sega Racing Classic**
  - Limit: on an empty save, the first setting of GAME ASSIGNMENTS is lost; set it twice. A first press on
    Service may be lost too.
- **Ford Racing Full Blown**
  - Limit: the service menu needs the cabinet's iButton key; the force swings at full throttle (the game's own);
    no recovery from a lost Direct3D device.
- **GRID, DiRT Showdown**
  - Bug: Showdown: a user's crash at launch, cause never found (to confirm).
  - Not checked: GRID's force at a real wheel since Showdown's changes; Showdown's derby mode.
  - Limit: no service menu, it needs the shell's dongle.
- **Sonic & Sega All-Stars Racing**
  - Bug: a user's Fanatec wheel loses the force feedback after about 30 s. Cause unknown.
  - Limit: Test closes the game without opening the test program.
- **K.O. Drive**
  - Not checked: its title video on an Intel HD 4600, where the game stopped with an access violation (its copy of
    the video's colour planes went past their textures; corrected).
  - Limit: the 1080P program keeps its 2D screens in a corner; use the original one.
- **Initial D 6, 7, 8**
  - Bug: 7: CLEAN STOCKER and CLEAN ROLLER never end; View Change leaves them. It once went to the test menu by
    itself after that.
  - Not checked: an in-store battle to its end; `FREE_PLAY` in 7; the display modes and the Tab menu in 7 and 8.
  - Not done: battles between pairs and tag battles need a fuller server box than ArcServer's.
  - 8's size and 21:9 (2026-12-19, initiald8display.cpp): told 768 lines always (1360 columns in the menus, 1835 in
    a 3440x1440 race), its window's viewports scaled; "Create/Exit seq...Race" switch the width. Not checked: 4:3
    sizes, 64:27, co-op and in-store battles, the Tab menu's size change while it runs (next start only).
  - To look at: a crash of 8 itself is described elsewhere (its texture class' global +0x1063830 cleared by any
    descriptor's destructor, +0x754B70, then read at +0x754856); not seen here, no guard.
  - To do: the card's copy (cardrw.cpp, local_write) is written in place: a stop in the middle loses it.
- **Initial D Zero**
  - Bug: 1.31 with a server shows "ERROR 8008" (the ALL.Net router), then goes on. Not without a server.
  - Bug: 1.31: Test does not validate in GAME TEST MODE.
  - Bug: 1.31: "ERROR 8304" may show once when an earlier save is there; the game starts again by itself.
  - Not checked: 1.31's in-store battle.
- **Initial D THE ARCADE**
  - Not checked: on a cabinet, and linked.
- **Sega World Drivers Championship**
  - Bug: the service menu's force feedback test stays on "CHECKING..." (to confirm).
  - Not done: the matching server, so no network race; the LEDs' blinking and fading.
  - Limit: the wheel's buttons do nothing with `CABINET = MINI`.
- **Storm Racer G**
  - Not checked: the wheel's calibration, the service menu, the lamps, the force at a wheel.
  - Limit: black videos without the `wmv9vcm` codec.

### Namco

- **Mario Kart DX**
  - Bug: 1.10: "E05-11 ERROR DEVICE" in the test menu, without effect. 1.18: an error box seen once at 640x480.
  - Not checked: 1.06 (USA) at all; the link, the real camera and the card reader of 1.05 and 1.06; `TEXTURES` on
    1.05, 1.10 and AMD; what 1.18 does online.
  - Not done: hiding 1.18's red banner about the network.
  - Limit: 1.10 and 1.18 do not link together; a setting saved while linked keeps the link's PCB-ID.
- **Wangan Midnight Maximum Tune 5, 5 DX+, 6**
  - Bug: 6: the check of the game server never ends and is skipped; what works online is not known.
  - Bug: 6: error E0505 with one old save, and a crash while listing a USB device that refuses to answer (to
    confirm).
  - Not done: the cards of 5 and 5 DX+, the camera, the coin mode.

### Taito

- **Battle Gear 4, Tuned, Pro**
  - Bug: a 404 answer from the NESYS server crashes the game (to confirm). A user could not choose the manual
    gearbox with NESYS on.
  - Not checked: the real NESYS server; the clutch with a real pedal; Pro's second board and lever sensors.
  - Limit: the first start after a change of `CABINET` closes the game once. Tuned and the first edition do not
    link together.
- **D1GP Arcade**
  - To decide: its constant forces are probably about three times too strong; they need to be felt at a wheel.
  - Not done: the card reader and the card dispenser.
- **Valve Limit R**
  - Bug: a crash seen once at the first video, after a lost Direct3D device, which the game does not survive.
  - Not checked: the steering's direction in a race since it was turned the right way round; the strength of its
    force feedback.
- **Wacky Races**
  - Not checked: the wheel's calibration in the test menu; a coin's credit.

### Konami

- **GTI Club**
  - Bug: a user finds the opponents too fast and going through walls. Nothing found in windowsloader.
  - Not checked: the lamps since they are read in the game's memory (none was sent before, in LAMP CHECK nor in a
    race: the game skips them without its board).
  - Not done: the coins. XACT must be registered on the PC.
  - Not checked: `WIDTH` and `HEIGHT`, the wheel's calibration.
- **Thrill Drive 4**
  - Bug: on one cabinet the car and the timer freeze in the race while the picture and the sound go on. No thread
    is blocked; the game's tasks stop. Lead: the car's field at 0x808114 + n x 0x180.
  - Bug: the test menu answered after about 10 s on a cabinet (to confirm).
  - Not done: the link; the export version (F04:E:A:A).
- **Road Fighters 3D**
  - Not checked: the Tab menu, the whole service menu.

### Raw Thrills

- **The Fast and the Furious**
  - Fixed 2026-12-17: black bands on the grass (the Central Park hills) and the road, seen with Intel and
    NVIDIA (RTX 3060) GPUs alike: its textures are dynamic ones with 3 or 5 mip levels, whose lower levels
    came out black; the textures a game makes dynamic itself are now made managed ones on every GPU when
    d3dx9_43.dll is there (d3d8to9_device.cpp, levels_lost; on Intel each dynamic one, as before). To
    confirm on the Intel PC.
  - Not checked: a race of four.
- **Drift**
  - Bug: a crash at its start, seen once: `sdaemon.exe+0x637c3`, while it draws its loading screen. Cause not
    found: the log of that start is missing.
  - Seen in its switch test (3.03 copy, calibrated): no gear at the start, Gear3 / Gear1 give THREE / ONE,
    neutral once released; View1, Button2, Button3 light 1, 2, 3. Gear1..Gear4 also tried with a real
    4-speed H shifter in The Fast and the Furious, Drift and SuperCars. `FIRST_GEAR` (the lever in 1st at each
    race's start) tried in agent mode only. Not supported: Drift's `-6speed` switch (6 gears), not used by the cabinet.
  - The wheel's and pedals' calibration is kept in `rawart\prefs` (copy `prefsbak`). A test run with a write
    folder reads the game folder's `prefs` until the game writes its own: a calibrated copy starts straight in
    attract mode.
  - To confirm on a real wheel: the crash of the 3.03 copy (`8DB683D1`) in its wheel calibration, a write to
    address 0 at `sdaemon.exe+0x57292` (called from `+0x57431`, `+0x57693`, `+0xd9e4e`; the wheel moved at "Turn
    Right Then Hit Test/Start", or that screen left alone about a minute; seen in agent runs only). The game's own bug: `+0x457240`
    widens a channel's range by each sample, and its steering's call (`+0x45742c`) gives no min byte (NULL),
    which the first sample writes once the min slot is 0 (reset at `+0x4562c2`). The hook gives it a byte of
    its own. Not reproduced in agent mode, with or without the hook: the boot's automatic calibration, its
    manual one after "Calibration Error!", the test menu's, and the "Turn Right" step left alone 100 s.
  - Not checked: the `8467C744` copy against `8DB683D1` (none here). `scripts/pe_pages.py` on each copy, then
    `--diff`, gives the pages where they differ.
  - Not supported: Drift 3.09 (`sdaemon.exe` CRC-32 `CD0B374B`, built 2019, with a `gun.exe` boot shell).
    Its program is wrapped in a Sentinel LDK envelope (sections `.AKS1`/`.AKS2`, encrypted on disk), reads a
    WinUSB I/O board and drives the wheel motor without PortTalk; its data files are those of 3.03. A port
    needs the envelope passed at run time, every address found again and the WinUSB board emulated.
- **Super Bikes**
  - Bug: a crash seen once while a track loads, `sdaemon.exe+0x74391`, the route object being absent. Next:
    Start at different moments of the loading, then without the second Start.
- **Super Bikes 2**
  - Not checked: the lamps on a cabinet; two of them never lit in the light test.
- **SnoCross**
  - Bug: a crash in Windows' heap seen once in a link.
- **Dirty Drivin'**
  - Limit: CRANK FORWARD only comes from the cabinet's own board.
- **The Fast and the Furious, Drift, SuperCars: internal resolution and wide screen** (d3d8to9_scale.cpp)
  - Not checked: objects culled by the game at the race's widened sides (none seen in the shots); the service
    menu, the high score entry and a linked race at a larger size; SuperCars' demo race (its mode not seen yet).
  - Limit: a race piece is placed by where its draw lies (left third, right third, middle, whole width), as
    OutRun 2's in linuxloader; a draw that holds pieces of both sides would stay in the middle.
  - Limit (d3d8to9_scale.cpp, from the review): a state block that records a viewport or the projection
    keeps the menu's or the race's mapping of its recording; a pretransformed draw whose texture stage reads
    another stage's coordinates (D3DTSS_TEXCOORDINDEX) gets none through our shader; a render target texture
    of the game's size drawn full screen out of the race, in wide screen, would show the bars. None seen in
    the three games.
  - Limit: SuperCars at a larger size draws one screen (its triple screen width, 4080, not kept).
  - The race's vertex shaders (The Fast and the Furious' cars, 32 shaders) are widened too: the constant their
    position's x is the product with (`dp4 oPos.x`, `m4x4 oPos`, `dp4 rN.x` then `mov oPos, rN`) found when
    the shader is made, kept per shader, scaled for each of their draws in the race and put back after
    (fixed 2026-12-17: the cars were drawn 4:3 stretched across 21:9). A shader whose position is computed
    otherwise is logged ("a vertex shader whose position's x is not found") and drawn stretched; none in
    the three games. Limit: a shader writing only some of oPos' components, its y first, would get its y
    row widened (d3d8to9's swizzle rewrite); none seen.
  - Wide screen is the aspect ratio (2026-12-17, the game option `WIDE_SCREEN` gone): `[Display] ASPECT_RATIO`
    16:9 or 21:9 (21:9 only offered to these three games), taken at the next start (rawthrills.cpp's
    rt_wide_size): the internal resolution's height (the screen's without one), 21:9 the size's own shape when
    wider than 2.2:1 (3440x1440), else 64:27. A setting file still holding `WIDE_SCREEN = true` with
    `ASPECT_RATIO = ORIGINAL` now gets no wide picture. 16:9 in these games is always the wide race now (no
    plain 16:9 letterbox left for them). 21:9 left in the shared `[Display]` by a wide game is 16:9 in every
    other game (display.cpp's frame_aspect); their menus' aspect list shows no choice for it then.
  - Wide from the start (2026-12-17, it began at GO in The Fast and the Furious): each game's modes give 1 for
    the race, 2 for its start and finish (The Fast and the Furious 12 loading and countdown, 14 finish; Drift
    11 loading and fly-in, 13 finish; SuperCars 12 loading, 14 finish), wide in the frames that draw a 3D view
    through the whole picture (d3d8to9_scale.cpp's g_frame3D, a frame late), their loading screens kept at
    the game's shape. Seen in the three games at 21:9: fly-in, countdown, race and finish wide, continue and
    results screens in the middle.
  - The Fast and the Furious' tour results after a race (the S.F. Tour picture: 1ST, time, damage bonus,
    track record) were drawn wide (seen by the user 2026-12-18): the start's and finish's modes counted any
    vertex shader's draw or not pretransformed draw through the whole picture as a 3D view. Now only a
    shader whose position row was found (the game's 3D shaders) or a fixed function draw through a
    perspective projection (its _34 not 0). Seen again in the agent at 21:9: countdown, race and finish wide
    in all three games, their continue, name and highscore screens in the middle.
  - Still wide after that (the user, 2026-12-18: the results come after a lost race too): The Fast and the
    Furious' and Drift's results (Central Park 8TH, Shibuya 8TH PLACE) are drawn over the 3D view they keep
    drawing behind them (a camera flying on, fixed function, depth test on), as a textured pretransformed
    picture as wide as the game's, opaque (its vertices' alpha 255). Such a picture, half the height or more,
    drawn over the 3D view now leaves the frame at the game's shape (g_covered); in the race the full width
    pictures seen are transparent (alpha 0). A draw without the depth test through the race's projection the
    game leaves set no longer counts as a 3D view either. Seen in the agent at 21:9: both results at the game's
    shape, the finish before them wide. Limit: the results' first zoom in (about a second, its alpha rising)
    is still wide. The tour results after a won race (S.F. Tour) seen only through the same path (the place
    written 1st in memory showed 1ST in the same picture).
- **Drift: dark patches with hard edges in the sky at 21:9** (fixed 2026-12-17, seen by the user at Takayama):
  the game draws a picture of its own render target (512x512) as a 435 pixel square that slides across the
  screen; the wide race's HUD rule put it at the left edge while its middle was in the left third, in the
  middle otherwise, so it jumped and lay misplaced. Pretransformed draws textured with a render target the
  game made itself (marked at CreateTexture: d3d8to9 makes the default pool's textures render targets too)
  now stay with the 3D view (d3d8to9_scale.cpp's scene_texture). Seen in the agent's Takayama race at 21:9.
- **The Fast and the Furious, Drift, SuperCars: the car's shadow flickering** (fixed 2026-12-17): drawn on the
  road with ZBIAS 12 to 16 on a D24S8 depth buffer, which d3d8to9 turned into a bias of 1 / (2^20 - 1) a unit;
  now 1 / (2^16 - 1) for every depth format (d3d8types.cpp's CalcDepthBias), the shadow steady in consecutive
  frames. Affects every Direct3D 8 game using ZBIAS with a 24 or 32 bit depth buffer (decals, shadows: 16 times
  the bias they had).
- **Force feedback device, linuxloader's Fanatec handling** (2026-12-18, from linuxloader a3ec2bf, its PR #15;
  controls.cpp): `FFB_Device = AUTO` is player 1's device when it has a constant force, else the first connected
  device that has one (a button box or pedals as player 1 had none: no force at all). A named device: the first of
  that name with a constant force (a Fanatec base is two force feedback devices of one name, one without the motor,
  which has no constant force); the menu's list shows each name once. Each quarter second, a device that reports its
  effects' status (SDL_HAPTIC_STATUS) has each effect that stopped started again ("effect N had stopped on the
  device: started again", 20 lines at most; a status error leaves it alone, a device that tells stopped at
  8 checks in a row gets no more restarts): on linuxloader, Windows took a Fanatec ClubSport V2.5's exclusive
  DirectInput access away once the game's window drew, SDL acquired it again and reported success, and acquiring
  stopped every effect (no force, nothing in the log). Not checked here: no wheel on this PC; a game booted with the
  build only. To check on a Fanatec: forces from the start, the log's "force feedback on" line and any restarts.
- **The Fast and the Furious, Drift, SuperCars: lamps** (2026-12-18, the user: not hooked; rawthrills.cpp's
  RtLamp): The Fast and the Furious' and Drift's board lamp byte (+0x86760, +0xd9d40: cdecl, a mask sent to the
  JAMMA USB board only when it is open, so nothing went out) redirected to the outputs (Drift's copy at
  0x45b86be kept); SuperCars' SetControl hooked (0x10048 a mask of 16 lights, 0x1004a a light's brightness
  0..0xFFF). Named as each Lamp Test names them. Seen over the network outputs in the agent: the attract
  mode's lamps in all three, SuperCars' brightness ramps. Not exported: SuperCars' LED display (tachometer,
  speedometer: its serial LedDisplay, 48 bytes at 0x4790628 filled once it is open); Drift's LED Test drives
  nothing (0x59e5f8, read by nothing).
- **Initial D Arcade Stage 8: physics force feedback** (2026-12-19, initiald8ffb.cpp, `FFB_PHYSICS`)
  - The player's car is cMoriCar, its update +0x6e3f40 hooked and its fields read after it (listed in the file): the
    event bits of its sounds (+0x1bb0), the physics' block (+0x1018). The game's force comes through the servoboard
    (wl_servoboard_output), the effects are added to it.
  - On a real wheel (a Fanatec ClubSport V2.5, the user, 2026-12-19): the engine too fast, too strong and
    knocking. It was the wheel's sine, its period sent anew as the revs moved (12 to 50 Hz); now a wave of 7 to
    16 Hz made in the constant force, about a third as strong on the move. Standing good, but wanted stronger:
    near The Fast and the Furious' (0.16 at full revs, the revs' kick 0.18 at most). The gear changes (0.15
    swing, 0.17 sine) were not felt, though played (16 in the user's log): under the game's own centring (to
    0.35); now no swing to a side (nothing real pulls the wheel there) but a thump of 80 ms (the sine, 0.48 up,
    0.60 down) and the spring 35 % heavier for 140 ms, then, up a gear, 20 % lighter for 300 ms. To feel again;
    the other strengths are still first guesses.
  - Seen in the agent's races: revving at the countdown, gear changes, walls, guard rails and cars on the right side,
    the gutter's edge, slides to 30 degrees with the counter-steer to their side, braking; off and on again in a race.
  - Not met in those races (Lake Akina), only read in the code: landings, the road's joints, the gutter's covers, a
    wheel dropped in the gutter, the slowing strips, oil, grass, leaves, the rev limiter's and the turbo's bits.
  - Limit: only the program whose car update has the known bytes (compared at the start); Initial D 6, 7 and Zero
    have none. The wheels never lock in the game, and their speeds jump while a car or a wall is touched.
- **The Fast and the Furious, Drift, SuperCars: physics force feedback** (rawthrills_ffb.cpp, `FFB_PHYSICS`)
  - Not checked: on a real wheel. Tried in the agent mode only (2026-12-17): the effects logged in races of the
    three games (spring 0.15-0.3 at speed, counter-steer centre to 0.35, knocks, landings, gear changes);
    their strengths are first guesses from the logged telemetry, to tune on a wheel.
  - To check on a wheel: the game's own force (a centring by position) stays in the sum and pulls against the
    spring's centre moved to the counter-steer in a slide (FFB_PHYSICS_GAME lowers it).
  - Added 2026-12-17 (the user's wishes after a first drive): the steering heavier with the speed (the spring,
    and the game's own centring scaled 0.6x standing to 1.1x at 216 km/h), the effects from the start's
    countdown (The Fast and the Furious' mode 12), revving standing shaking and rocking the wheel harder, a
    knock at each gear change, the boosts (double gas and the start's: the car's boost floats, The Fast and the
    Furious +0x954, Drift +0x87c, SuperCars +0x894: rise, amount, seconds left), the nitro (the engine's power
    factor, The Fast and the Furious +0x938: 1.18-1.19 for 3.75 s, Drift +0x82c, SuperCars +0x844: 1.14-1.15
    for 3.5 s; Drift's and SuperCars' start boost 1.2, The Fast and the Furious' boosts leave it at 1), light knocks (a
    third of a knock's jerk: things run over, not told apart from a brush), the side push while touching a car or
    a wall (the acceleration across the car beyond the cornering's), stronger and longer knocks.
  - The Fast and the Furious' nitro needs the N2O upgrade (the car's upgrade screen, mode 6: the wheel's angle
    picks the item, +0.8 to +1.0 of the agent's steering is N2O, the gas chooses); found 2026-12-17 with it in
    the agent, its three Start presses logged as nitro.
  - Not checked: that the light knocks are the things run over (cones, bins): only their count seen (17 to 30
    in a two minute race of the agent, which hits the walls a lot).
  - Things of the track hit (2026-12-18, the user: hydrants, lamps, barriers gave nothing): each game's own
    signal, CarFields' objects. The Fast and the Furious: the HUD's TOTAL DAMAGE, 0x5af080 (copied from the
    player's +0x1fc, which 0x43f132, 0x43f1ea and 0x43f46a raise for the player's car only: 61 a bin, 280 to
    829 a lamp or a sign, 5000 the big ones); its rise sets the strength (0.35 to 1). Drift and SuperCars:
    the things' reaction scripts (the keywords explode, fly, sound, knockdown, poleshake...: Drift's table at
    0x53aef8, SuperCars' at 0x73b838) play their "sound" with a hold-back, writing the frame it ends at to
    0x59b24c (Drift: frame + 3) or 0x4797ba0 (SuperCars: frame + 5 to 14); a change is a hit, played at 0.6.
    A thud from the side of the jerk of these steps (most hits are head on, nearly no jerk: then a random
    side, 0.3), out in 120 ms, a 30 ms clatter for 350 ms; the light knock of that step not played on top (a
    heavy thing's jerk past a knock's still plays a knock with it). Seen in the
    agent: the counters rise with the shots of the hits (bins, lamps, signs, cones, the chequered barrier,
    the arrow boards); none of them changes with the player's car standing at the start while the others
    race (Drift, SuperCars); 9 hits in The Fast and the Furious' race, 17 to 19 in Drift's, the wheel
    knocked 0.5 to 0.8 after them. Not checked: whether the others' cars hitting things near the player
    count too in Drift and SuperCars (the scripts run for any car; none seen with the player standing).
  - Changed 2026-12-17 after a drive (no engine at the start, no damping standing, car contacts like small
    things): the start's countdown counted in Drift (mode 11) and SuperCars (12) too, their physics running
    there before GO (only The Fast and the Furious' 12 was); the cars' throttle is 0 until GO in all three, the
    revs tell. The engine as linuxloader's Cruis'n Blast's: a rumble at 12 to 50 Hz by the revs (it was at the
    revs' own frequency, up to 130 Hz, which a wheel's motor barely plays), up to 0.16 standing; the revs'
    rise rocks the wheel to the left (up to 0.28). The damper standing 0.34 (0.16). A jerk while the car
    touches a car or a wall (its flag) is a knock of at least 0.35 (it was 0.1, a thing's), shoved in within
    20 ms and out over 200 ms with a low thud (50 ms); light knocks only without that flag. A car whose physics
    stopped (the loading's last car) is not taken again until its steps move (it played in 200 ms pulses).
    Seen in the agent: forces sent through each game's countdown (up to 0.10 in The Fast and the Furious,
    0.28 in Drift and SuperCars).
  - Not checked: hard braking and the nitro's onset may count as light knocks in Drift and SuperCars (their
    jerk near the threshold); the side push is the acceleration beyond the car's yaw turning its speed, too
    big in a drift along a wall (Drift). To tune on a wheel.
  - Limit: the options are also shown for Drift 3.09, where they do nothing.
  - The options are on the force feedback page (the Tab menu's and the picker's: every game option `FFB_...`),
    no longer on the game options page.
  - Limit: the car's fields were found in the CRCs 9AEBF60F, 8DB683D1 and B01B9D7D; another build gets them only
    when its code reading the car is the same (checked at the start). Drift 3.09 (CD0B374B) reads it elsewhere:
    no physics there; Drift 8467C744 not checked.
  - Limit: the ground's material is read under each wheel in The Fast and the Furious only; Drift and SuperCars
    give the polygons the car touched, both sides the same (no pull to the grass's side).
  - Limit: the player's race is told by the mode after a choice of the player's (track, upgrades); a race
    entered otherwise (a continue straight into the next race is fine, it keeps the choice) gets no effects
    until mode 0.
- **All**
  - Not checked: the restart after a reboot asked by the game (Cars: Test in its test menu): the game
    is now ended with TerminateProcess, ExitProcess having left an access violation and a process that stayed.
  - Not done: the volume buttons are kept to the service menu in five games only (Dirty Drivin', The Fast and the
    Furious, Drift, Super Bikes and Super Bikes 2).
  - Not checked: the card profiles on a cabinet; `FIRST_GEAR` (The Fast and the Furious, Drift, SuperCars) in a
    race played by hand.
  - Limit: Drift, SuperCars and Super Bikes 2 run at 47 to 58 frames/s in 1920x1080 on a Core i5-4590.

### Other makers

- **Crazy Ride**
  - To fix: the picture of its attract mode.
  - Not checked: the meaning of its motor commands, guessed; its lamps.
  - Not done: the players' camera ("Camera Error").
- **Crazy Speed Arcade**
  - Bug: the camera during the race is wrong; what is wrong has still to be described.
  - Bug: a crash before the first picture, seen once.
  - Limit: 48 to 58 frames/s in 1920x1080 on a Core i5-4590.
- **Storm Rider**
  - Bug: with `PRESENT = GDI` the loading of a race hangs; use `DIRECT`.
  - Limit: no force feedback.
- **Wasteland Racers 2071**
  - Not checked: the lamps.
  - Limit: the calibration in the maintenance menu is refused and closes the game.
- **Frenzy Express**
  - Not checked: a real handlebar and the lamps.
  - Limit: FREE PLAY is saved only when the test menu is left by GAME MODE.
- **NASCAR, Need for Speed Underground**
  - Not checked: the end of a NASCAR race, a race finished in time in Need for Speed (its end with the time run out
    is), the wheel's direction.
  - Not done: the cabinet's menu, its database and its coins; the choice of track and car in Need for Speed.
  - Limit: NASCAR's fantasy tracks are refused by the race started alone.

### Games asked for, not started

They need a copy of the game: Wangan Midnight Maximum Tune 6R and 6RR; Chase Chase Jokers; Mighty Moto; Big Foot
Crush; Need for Speed GT, Carbon and Heat Takedown; Twisted; Redline Rampage; Hot Wheels (King of the Road and
Victory Lap); Re-Volt; Sega Rally 2; Arctic Thunder and Ultimate Arctic Thunder; Hydro Thunder; Offroad Thunder;
Pop Moto; Senninha GP; Extreme Off Road; Radikal Bikers; Ballistics; Photo Finish Racing; Super Alpine Racer;
X-Games Snowboarder.

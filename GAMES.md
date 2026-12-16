# Supported games

The games windowsloader runs, then one sheet per game: its own options, its controls, its force feedback and
its links. The programs, their versions and their CRC-32 are in [README.md](README.md), with the options
common to all games; the open points and known bugs are in [NOTES.md](NOTES.md).

## Reading the sheets

- **State**: "plays": whole games played; "with reservations": something is missing or unchecked, said in the
  sheet; "in progress": the race alone.
- **Own options** are in the game's section of `windowsloader.ini`, `[Game.<name>]`; the settings menu (Tab)
  and the picker show most of them. `LINK` is not shown for every game: then write it in the file.
- **Controls**: each key belongs to `controls.ini`. `P1_Steer` also takes `P1_Steer_Left` and
  `P1_Steer_Right`, a pedal `<key>_Digital`, for a keyboard.
- **Force feedback**, by what the game sends:
  - *game's torque*: the game computes the force and sends a signed torque. windowsloader plays it as a
    constant force.
  - *Sega servoboard*: the game sends commands (torque, spring, damper, vibration) to a board that
    windowsloader emulates.
  - *position servo*: the game sends a position to hold and a stiffness. windowsloader makes the spring.
  - *Model 2 drive board, simulated*: the game sends the commands of an older board, whose program is
    simulated.
  - *DirectInput effects*: the game's own effects are received by a virtual wheel and played.
- **Local link**: the most cabinets `LINK` takes. Links were checked with two real cabinets, unless the sheet
  says otherwise.
- **Link settings**, for all games: the same `LINK = address,address` line on every PC, cabinet 1 first,
  or `LINK = AUTO` where the sheet allows it. `OFF` or empty: alone.
- **Server**: what a server on the Internet or on the local network brings. No server address is set by
  default.

## The games

| Game | `--game` | Platform | State | Force feedback | Local link | Server |
|---|---|---|---|---|---|---|
| [Sega Rally 3 (and Revo's tracks)](#sega-rally-3-segarally3) | `segarally3` | Europa-R, 2008 | plays | game's torque | 4 | — |
| [Sega Racing Classic](#sega-racing-classic-src) | `src` | RingEdge, 2009 | plays | Model 2 drive board, simulated | 4 | — |
| [Daytona Championship USA](#daytona-championship-usa-daytona3-and-new-season-edition-daytona3nse) | `daytona3` | Sega PC, 2017 | plays | Model 2 drive board, simulated, or game's torque | 8 | — |
| [Daytona Championship USA New Season Edition](#daytona-championship-usa-daytona3-and-new-season-edition-daytona3nse) | `daytona3nse` | Sega PC, 2019 | plays | as above | 8 | — |
| [Ford Racing Full Blown](#ford-racing-full-blown-fordracing) | `fordracing` | Sega PC, 2006 | plays | game's torque | 8 | — |
| [GRID](#grid-grid) | `grid` | Europa-R, 2008 | plays | game's torque | 6 | — |
| [DiRT Showdown](#dirt-showdown-showdown) | `showdown` | Sega PC, 2015 | plays | game's torque | 8 | — |
| [Sonic & Sega All-Stars Racing](#sonic--sega-all-stars-racing-ssasr) | `ssasr` | RingWide, 2011 | plays | Sega servoboard | 8 | — |
| [K.O. Drive](#ko-drive-kodrive) | `kodrive` | RingWide, 2013 | plays | Sega servoboard | 6 | — |
| [Let's Go Safari](#lets-go-safari-lgs) | `lgs` | RingWide, 2014 | plays | vibration only | — | — |
| [Initial D Arcade Stage 6 AA](#initial-d-arcade-stage-6-aa-7-aax-and-8-infinity-initiald6-initiald7-initiald8) | `initiald6` | RingEdge, 2011 | plays | Sega servoboard | 2 (in-store battle) | cards, battle |
| [Initial D Arcade Stage 7 AAX](#initial-d-arcade-stage-6-aa-7-aax-and-8-infinity-initiald6-initiald7-initiald8) | `initiald7` | RingEdge, 2012 | plays | Sega servoboard | 2 (in-store battle) | cards, battle |
| [Initial D Arcade Stage 8 Infinity](#initial-d-arcade-stage-6-aa-7-aax-and-8-infinity-initiald6-initiald7-initiald8) | `initiald8` | RingEdge, 2014 | plays | Sega servoboard | 2 (in-store battle) | cards, battle |
| [Initial D Arcade Stage Zero Ver.1.31, Ver.2](#initial-d-arcade-stage-zero-ver131-and-ver2-idz) | `idz` | Nu, 2017 | plays, with reservations | Sega servoboard | 2 (in-store battle) | cards |
| [Initial D THE ARCADE](#initial-d-the-arcade-idac) | `idac` | ALLS, 2021 | to try | Sega motor board 838-15069 | 4, not checked | cards, matching |
| [Sega World Drivers Championship](#sega-world-drivers-championship-swdc) | `swdc` | ALLS | plays, with reservations | Sega servoboard | not checked | cards |
| [Storm Racer G](#storm-racer-g-srg) | `srg` | Sega PC | plays, with reservations | position servo | 8 | — |
| [Mario Kart Arcade GP DX 1.10, 1.18](#mario-kart-arcade-gp-dx-mkdx) | `mkdx` | System ES3 | plays | position servo and vibration | 4 | 1.18 only |
| [Mario Kart Arcade GP DX 1.05, 1.06, 1.06.35](#mario-kart-arcade-gp-dx-mkdx) | `mkdx` | System ES3 | plays, with reservations (1.06 USA never tried) | position servo and vibration | 4, not checked | — |
| [Wangan Midnight Maximum Tune 5](#wangan-midnight-maximum-tune-5-5-dx-and-6-wmmt5-wmmt5dxp-wmmt6) | `wmmt5` | System ES3X, 2014 | plays, with reservations | position servo and vibration | 4 | — |
| [Wangan Midnight Maximum Tune 5 DX+](#wangan-midnight-maximum-tune-5-5-dx-and-6-wmmt5-wmmt5dxp-wmmt6) | `wmmt5dxp` | System ES3X, 2016 | plays, with reservations | position servo and vibration | 4 | — |
| [Wangan Midnight Maximum Tune 6](#wangan-midnight-maximum-tune-5-5-dx-and-6-wmmt5-wmmt5dxp-wmmt6) | `wmmt6` | System ES3X, 2018 | plays, with reservations | position servo and vibration | 4 | see its sheet |
| [Battle Gear 4](#battle-gear-4-bg4eng) | `bg4eng` | Type X+, 2006 | plays | game's torque (Taito steering board) | 4 | — |
| [Battle Gear 4 Tuned, Pro](#battle-gear-4-tuned-bg4) | `bg4` | Type X+, 2007 | plays | game's torque (Taito steering board) | 4 | NESYS, not checked |
| [Chase H.Q. 2](#chase-hq-2-chasehq2) | `chasehq2` | Type X2, 2007 | plays | game's torque (JVS outputs) | 2 | — |
| [D1GP Arcade](#d1gp-arcade-d1gp) | `d1gp` | Type X2, 2009 | plays | DirectInput effects | 2 | — |
| [Valve Limit R](#valve-limit-r-vlimitr) | `vlimitr` | Type X, 2005 | plays | effects of the Taito steering board | 4 | — |
| [Wacky Races](#wacky-races-wacky) | `wacky` | Type X2 | plays, with reservations | game's torque (JVS outputs) | 4 | passwords kept |
| [GTI Club: Supermini Festa!](#gti-club-supermini-festa-gticlub3) | `gticlub3` | Konami PC, 2008 | plays | game's torque | 8 | — |
| [Road Fighters 3D](#road-fighters-3d-rf3d) | `rf3d` | Konami PC, 2010 | plays | game's torque | 4 | — |
| [Thrill Drive 4: Crazy Streets](#thrill-drive-4-crazy-streets-td4) | `td4` | Konami PC, 2007 | plays | game's torque and vibration | — | — |
| [The Fast and the Furious](#the-fast-and-the-furious-fnf) | `fnf` | Raw Thrills PC, 2004 | plays | game's torque | 8 | card profiles |
| [The Fast and the Furious Drift](#the-fast-and-the-furious-drift-fnfdrift) | `fnfdrift` | Raw Thrills PC, 2007 | plays | game's torque | 8 | card profiles |
| [The Fast and the Furious Super Bikes](#the-fast-and-the-furious-super-bikes-fnfsb) | `fnfsb` | Raw Thrills PC, 2006 | plays | none | 8 | — |
| [The Fast and the Furious Super Bikes 2](#the-fast-and-the-furious-super-bikes-2-fnfsb2) | `fnfsb2` | Raw Thrills PC, 2010 | plays | none | 8 | — |
| [The Fast and the Furious SuperCars](#the-fast-and-the-furious-supercars-fnfsc) | `fnfsc` | Raw Thrills PC, 2010 | plays | game's torque | 8 | card profiles |
| [Nicktoons Nitro Racing](#nicktoons-nitro-racing-nicktoons) | `nicktoons` | Raw Thrills PC, 2009 | plays | game's torque | 8 | — |
| [H2Overdrive](#h2overdrive-h2overdrive) | `h2overdrive` | Raw Thrills PC, 2009 | plays | game's torque | 8 | — |
| [Dirty Drivin'](#dirty-drivin-dirtydrivin) | `dirtydrivin` | Raw Thrills PC, 2011 | plays | game's torque | 8 | card profiles |
| [Cars](#cars-cars) | `cars` | Raw Thrills PC, 2012 | plays | game's torque | 8 | — |
| [Batman](#batman-batman) | `batman` | Raw Thrills PC, 2013 | plays | game's torque | 8 | card profiles |
| [Winter X Games SnoCross](#winter-x-games-snocross-snocross) | `snocross` | Raw Thrills PC, 2022 | plays | game's torque | 8 | — |
| [Crazy Ride](#crazy-ride-crazyride) | `crazyride` | UNIS PC | plays | spring and shake | 8 | — |
| [Crazy Speed Arcade](#crazy-speed-arcade-crazyspeed) | `crazyspeed` | UNIS PC, 2010 | plays | game's torque and vibration | 8 | — |
| [Storm Rider](#storm-rider-stormrider) | `stormrider` | Wahlap PC, 2013 | plays | none | 4 | — |
| [Wasteland Racers 2071](#wasteland-racers-2071-wasteland) | `wasteland` | Trio Tech PC, 2006 | plays | position servo | 8 | — |
| [Frenzy Express](#frenzy-express-frenzyexpress) | `frenzyexpress` | Uniana PC, 2001 | plays | game's torque | — | — |
| [NASCAR Team Racing, NASCAR Racing](#nascar-team-racing-nascar-racing-nascar) | `nascar` | Global VR PC, 2009 and 2007 | in progress: the race alone | spring and sines | — | — |
| [Need for Speed Underground](#need-for-speed-underground-nfsu) | `nfsu` | Global VR PC, 2005 | in progress: the race alone | spring and sines | — | — |

## Sega

### Sega Rally 3 (`segarally3`)

Sega Europa-R, 2008, 32-bit, Direct3D 9, `Rally.exe` (known copy CRC-32 `9228B72E`). It plays: quick race
and championship, alone and with two cabinets linked, checked on real cabinets. It can also race Sega Rally
Revo's tracks (PC, same engine) from a folder of that game; linked Revo quick races were checked on two
cabinets, the Revo championships only in part.

**Own options** (`[Game.segarally3]`):

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | text (empty) | Link between cabinets: `AUTO`, empty or `OFF` (alone), or the list of the cabinets' addresses, the same on each. |
| `CABINET` | 0 to 4 (0) | This cabinet's place in `LINK`; 0: found from the PC's address. Not used with `LINK = AUTO`. |
| `REVO_DIR` | folder (empty) | Folder of a full Sega Rally Revo (with `Main_release\tracks`), full or relative to `Rally`. Adds its tracks; empty: Sega Rally 3's only. |
| `CHASE_CAM` | `OFF`, `DAYTONA`, `CHASE`, `CHASE_FAR`, `DRONE` (`OFF`) | Profile of the camera behind the car: follows the car's path, with its own distance, height and field of view. Applied at once. |
| `HIDDEN_CAMERAS` | `true` / `false` (`false`) | Adds to the View Change cycle the far chase, cockpit, driver's seat and wheel cameras; their names are shown. Applied at once. |
| `FFB_DAMPER` | 0 to 100 % (25) | Damper played by the wheel itself, against its own speed; the game's force is unchanged. Applied at once. |
| `LINK_WAIT`, `LINK_NET` | ms (2500), address prefix (empty) | Outside the options page, for `LINK = AUTO`: the time it listens, the network card to use (`192.168.1`). |

`REVO_DIR`, `CHASE_CAM`, `HIDDEN_CAMERAS` and the coin input only work with the `Rally.exe` named above.
With `REVO_DIR`:

- Up to 24 tracks are added (tropical, canyon, alpine, lakeside, safari, arctic), read in place. Quick Race
  lists the environments, then the chosen environment's tracks, Sega Rally 3's own first.
- One four-stage championship is added per environment with four Revo tracks, two (A, B) with five. They are
  listed after the gearbox choice, and are off when linked.
- Time limits and sound events are those of the Sega Rally 3 track standing for the environment.
  Championship times that Desert does not have come from Canyon; checkpoints beyond the model's get the mean
  of its lap.

The game's render size follows `[Display] WIDTH` / `HEIGHT`.

**Controls**:

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0 to 255 or the calibration | Steers |
| Accelerator | `P1_Gas` | pedal, 0 to 255 or the calibration | Accelerates |
| Brake | `P1_Brake` | pedal, 0 to 255 or the calibration | Brakes, then reverses when held (automatic gearbox) |
| Start | `P1_Start` | button | Starts, confirms |
| ViewChange | `ViewChange` | button | Next camera |
| Handbrake | `Handbrake` | button | Handbrake |
| GearUp | `GearUp` | button | Gear up |
| GearDown | `GearDown` | button | Gear down |
| Coin | `P1_Coin` | button | Adds one credit to the game's own count (the board has no coin switch) |

Read from an emulated Sega Europa-R USB HID board (VID 1043, PID 0000, 15-byte reports, 24 switches). Its 19
other switches (`Bit5` to `Bit23`) have no key. The ranges come from `[CalibrationData]` of
`Rally\config.ini`. Free play is `[Credit] Freeplay` of `ShellData\ShellData.ini`.

**Force feedback**: computed by the game, sent as a signed torque. It is one byte written to I/O port 0x1020
through `inpout32` (emulated, the real driver is never loaded): the low nibble is the strength, 1 the
strongest to 14 the weakest, 0 none; bit 4 set pushes the wheel to the right. windowsloader turns it into 14
levels each way of a force from -1 to 1, at full scale, and plays it as one SDL constant force. It adds the
wheel's own damper (`FFB_DAMPER`, an SDL damper, or a friction on a wheel without one).

**Link**: 1 to 4 cabinets, the game's own LAN play (Demonware).

- Transport: discovery by UDP broadcast on port 50000, then a session on UDP 3074 and TCP 8086.
- Identity: the game's `[Network] CabinetID` is answered from `LINK`, `Enabled` is answered 1; the files are
  not changed. Alone, the number is 1. The lowest number hosts at once; the others wait their number plus 3
  seconds for a lower one, then join it.
- `LINK = AUTO`: the cabinets find each other on UDP 50765 and each takes the smallest free number, in any
  start order. The search was checked on one PC; a race on two cabinets is not recorded.
- To race together: one cabinet picks Quick Race, the other presses Start during its countdown (about 15 s).
- With Revo's tracks, every cabinet votes and the most chosen track wins. The game gets a network number
  made from the Revo tracks found, so a cabinet only links with those that have the same ones.
- Checked with two cabinets with a list of addresses, Revo's tracks included.

Online: none.

**Lamps and outputs**: none. The game sends nothing to its I/O board, and its motor byte is not sent to the
network outputs.

**Known limits**:

- No service menu: it belongs to the Europa-R shell, absent from the known copies.
- The second cabinet does not always get the invitation to join; seen with and without Revo.
- Revo championships: the passage from one stage to the next and the results were never seen; on Safari the
  time may be too short to finish.
- Revo's Safari village shows stray lines, probably its overhead wires.
- The cameras were not tried linked or in a championship.

### Sega Racing Classic (`src`)

Sega RingEdge, 2009, 32 bits, Direct3D 9, `d1a.exe` (CRC32 `FC87F309`; service menu: the game with `-t`).
Plays alone and linked; both were checked on real cabinets, as was the wheel's force, judged right by its
driver.

**Own options** (`[Game.src]`)

| Option | Values (default) | What it does |
|---|---|---|
| `DRIVE_DIP` | 0 to 7 (4) | The drive board's strength switches, +4 of 63 a step; taken at once |
| `PANEL_SPRING` | 0 to 100 % (20) | The centring spring of the cabinet's control panel; taken at once |
| `PALETTE_FIX` | true, false (true) | Colour RAM read in the middle of a texel: no red specks on NVIDIA boards |
| `CABINET` | 0 to 4 (0) | Number in the link; 0: found from the PC's address in `LINK` |
| `LINK` | empty, `AUTO`, addresses (empty) | The linked PCs, cabinet 1 first; in the file, not in the menu's table |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0-255, centre 128 | Steers |
| Accelerator | `P1_Gas` | pedal, 0-255 | Accelerates |
| Brake | `P1_Brake` | pedal, 0-255 | Brakes |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service button |
| Test | `Test` | button | Test button |
| Coin | `P1_Coin` | button | Coin |
| View1 to View4 | `View1` to `View4` | buttons | VR1 to VR4, the four view buttons |
| Gear1 to Gear4 | `Gear1` to `Gear4` | buttons | 4-speed H shifter |
| GearUp, GearDown | `GearUp`, `GearDown` | buttons | Sequential shift, turned into the H shifter's gears |

Read from an emulated JVS board (837-14572, COM4). The gear is kept by windowsloader from 1 to 4: there is
no neutral. No key section of its own.

**Force feedback**: the game sends one command byte to the Model 2 drive board of Daytona USA. That board's
program (EPR-16488A) is simulated by windowsloader as Supermodel does, with its calibration at the start:
commands 20-27 clutch, 30-3F centring, 40-47 uncentring, 50-57 roll left, 60-67 roll right, 70-7F power,
80 and 83 wheel position; 63 is full power. windowsloader adds the panel's spring and the motor's brake.
The wheel gets one SDL haptic constant force, their sum, every 4 ms; `FFB_GAIN_CONSTANT`, `FFB_GAIN_SPRING`
and `FFB_GAIN_DAMPER` weigh the three parts. Only with the known `d1a.exe` (its CRC is checked).

**Link**
- Local: 2 to 4 cabinets, UDP 26666 (to the main cabinet) and 26665 (frames). The game sees its own network,
  192.168.75.k, translated to the PCs of `LINK`. `LINK` takes the same addresses on every PC, or `AUTO`
  (cabinets found by UDP 50765). Cabinet 1 is MAIN, the others are SUB with their number as car number. Role,
  car number and TOTAL NODES come from the link: nothing to set in the test menu with the known `d1a.exe`
  (another build needs its GAME ASSIGNMENTS). TOTAL NODES is the number of cabinets linked when the game's
  link starts: start them together. Raced with two real cabinets, their test menus set by hand at the time.
- Online: none.

**Lamps and outputs**: `RawDrive` (the command byte); `RawLamps` VR4, VR2, Leader, VR3, VR1, Start;
`RawLamps1` the rear and woofer LEDs (blue, green, red each).

**Known limits**
- Motor, lamps and automatic link assignments: the known `d1a.exe` only.
- On an empty save, the first change of GAME ASSIGNMENTS may be lost, and so may the first Service press in
  the test menu.

### Daytona Championship USA (`daytona3`) and New Season Edition (`daytona3nse`)

Sega PC, 2017 and 2019, 32-bit, Direct3D 11, `Daytona.exe` (CRC-32 `08823BEF`, version 171221, and
`9650CBB4`, version 190306; told apart by `Install.ini`). Both editions play, and both raced linked on two
real cabinets. Differences: the program's addresses, and the New Season Edition waits for the cabinet's SKU
from the shell, which windowsloader gives.

**Own options** (`[Game.daytona3]` or `[Game.daytona3nse]`, the same table):

| Option | Values (default) | What it does |
|---|---|---|
| `FFB` | `BOARD`, `PORT` (`BOARD`) | `BOARD`: the Model 2 drive board simulated from the game's commands. `PORT`: the byte the game sends to the parallel port. Applied at once. |
| `DRIVE_DIP` | 0 to 7 (0) | The drive board's strength switches: each step adds 4 (of 63) to the effects' power. Applied at once. |
| `PANEL_SPRING` | 0 to 100 % (20) | The cabinet's mechanical centring spring, with `FFB = BOARD`. Applied at once. |
| `CABINET` | 0 to 8 (0) | This cabinet's place in `LINK`; 0: found from the PC's address. |
| `CAMERA` | `AUTO`, `PICTURE` or a camera's name (`AUTO`) | Camera for the players' photos. `AUTO`: the PC's, else the emulated one; `PICTURE`: the emulated one. |
| `CAMERA_PICTURE` | JPG or PNG file (empty) | Picture shown by the emulated camera; empty: black. |
| `LINK` | addresses (empty) | Outside the options page: the cabinets' addresses, cabinet 1 first, the same list on each. Empty: alone. |

**Controls**:

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0 to 255, centre 127, or the calibration | Steers |
| Accelerator | `P1_Gas` | pedal, 0 to 255 | Accelerates |
| Brake | `P1_Brake` | pedal, 0 to 255 | Brakes |
| Start | `P1_Start` | button | Starts, confirms |
| View1 to View4 | `View1` to `View4` | buttons | VR1 red, VR2 blue, VR3 yellow, VR4 green |
| Gear1 to Gear4 | `Gear1` to `Gear4` | buttons | H shifter, gears 1 to 4 |
| GearUp | `GearUp` | button | Gear up |
| GearDown | `GearDown` | button | Gear down |
| Coin | `P1_Coin` | button | Coin, given to the game by the emulated shell |
| Service | `P1_Service` | button | Service credit, given to the game by the emulated shell |

Read from an emulated DirectInput joystick named "SEGA IO Controller". The steering range comes from
`[CalibrationData]` of `ShellData\ShellData.ini`; the pedals are not calibrated. The cabinet's `Shell.exe`
(credits, security challenge, SKU) is played by windowsloader on TCP 127.0.0.1:18888; free play is `[Credit]
Freeplay` of the same file.

**Force feedback**: two ways, by the `FFB` option; both end as one SDL constant force.

- `BOARD`: the game still makes the one-byte commands of Daytona USA's Model 2 drive board (springs, pushes
  to one side, brake, boost). windowsloader reads them in the game's memory and simulates the board's
  program (EPR-16488A, after Supermodel), its power-up calibration included, against the wheel's position.
  It sums the motor's signed torque (63 is the full force), a brake against the wheel's speed and the panel
  spring, each under its general gain. The board's forces are turned over on a mirrored race.
- `PORT`: the game's own torque byte, which it sends to `InpWrapper.exe` (parallel port 0x378), played here
  by a hidden window. The low nibble goes from 1, the strongest, to 15, none (0: none), and bit 4 set pushes
  right. The game makes its centring from constant forces, one frame late, which can swing a strong wheel.

On a program of another build, only `PORT` works.

**Link**: up to 8 cabinets.

- Settings: the same `LINK` list on each cabinet; `CABINET` is found from it. Cabinet 1 is the main one; the
  checked races had it started first. `LINK = AUTO` is not read by this game's own link code: the cabinet
  stays alone.
- Transport: the game only knows the network 192.168.1.0/24, cabinet N being 192.168.1.N; windowsloader
  translates these addresses to the real ones of `LINK`. Discovery on TCP 26000, heartbeat on TCP 25000,
  ranking on TCP 5888, race data and photos by UDP broadcast, sent to each listed PC.
- `NumCabinets`, `CabinetID` and `TOTAL CABINETS` are answered from `LINK`; the files are not changed.
- The link needs a camera: without one, each cabinet drops the other after the network test. The PC's camera
  or the emulated one is enough.
- The firewall must let `Daytona.exe` in.
- Checked with two cabinets on both editions: lobby, same track, race together.

Online: none.

**Lamps and outputs**: `RawLamps`, the Model 2 lamp byte as the game makes it, with `lamp0` Leader, `lamp1`
VR4, `lamp2` VR3, `lamp3` VR2, `lamp4` VR1, `lamp5` Start; `RawDrive`, the drive board's commands.

**Known limits**:

- No test menu: it belongs to `Shell.exe`, of which only the messages are emulated.
- The simulated drive board has no recorded check at a real wheel in this game (the same program is approved
  in Sega Racing Classic). The wheel's calibration is on the list of things to fix.
- The New Season Edition's display is on the list of things to fix; its picture's placement and vJoy were
  not checked separately.

### Ford Racing Full Blown (`fordracing`)

Sega PC, 2006, 32-bit, Direct3D 9, `fordracing.exe` (known copy CRC-32 `EB788677`); `GameShell.exe` is its
service program. It plays whole races, in 4:3. Force feedback and a linked race were checked on real
cabinets.

**Own options** (`[Game.fordracing]`):

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 8 (0) | This cabinet's place in `LINK`; 0: found from the PC's address. |
| `FFB_STRENGTH` | 0 to 200 % (100) | Scales the game's force. Applied at once. |
| `FFB_DAMPER` | 0 to 100 % (50) | Damper played by the wheel itself, against its own speed. Applied at once. |
| `LINK` | addresses, `AUTO` or `OFF` (empty) | Outside the options page: the cabinets' addresses, the same list on each. Empty: alone. |
| `LINK_WAIT`, `LINK_NET` | ms (2500), address prefix (empty) | Outside the options page, for `LINK = AUTO`: the time it listens, the network card to use. |

The render size follows `[Display] WIDTH` / `HEIGHT`.

**Controls**:

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0 to 255 or the calibration | Steers |
| Accelerator | `P1_Gas` | pedal, 0 to 255 or the calibration | Accelerates |
| Brake | `P1_Brake` | pedal, 0 to 255 or the calibration | Brakes |
| Start | `P1_Start` | button | Starts, confirms |
| ViewChange | `ViewChange` | button | Changes the camera |
| GearUp | `GearUp` | button | Gear up |
| GearDown | `GearDown` | button | Gear down |
| Test | `Test` | button | Used by `GameShell.exe`'s service menu |
| Service | `P1_Service` | button | Used by `GameShell.exe`'s service menu |

Read from an emulated Happ Controls UGCI board, USB HID (VID 078B, PID 0010, 8-byte reports). Its 10 other
switches (`Bit6` to `Bit15`) have no key. The ranges come from `data\calibration.ini`. windowsloader has no
coin input for it: the known copy runs in free play (`data\gamesettings.ini`).

**Force feedback**: computed by the game, sent as a signed torque. It is one byte written to the parallel
port 0x378 through `inpout32` (windowsloader's, the real driver is never loaded): 0x01 the strongest to 0x0F
the weakest push the wheel to the right, 0x10 the strongest to 0x1E the weakest push it to the left, 0 none.
windowsloader makes 15 levels each way of it, scaled by `FFB_STRENGTH`, played as one SDL constant force,
and adds the wheel's own damper (`FFB_DAMPER`). The centring is stiff, and the force swings at its maximum
while the wheels spin: this is the game's.

**Link**: up to 8 cabinets in `LINK`; the game's own maximum is not known.

- Transport: the Sega protocol of `net_sega.c`. The cabinets find each other by UDP broadcast, sent to each
  PC of `LINK`; ports 53001 to 53003 seen in use, ports from 54001 in the game's code.
- Identity: `CabinetPostion` (the game's spelling) of `gamesettings.ini` is answered from `LINK` and
  `CABINET`; the file is not changed.
- The race is chosen in MULTIPLAYER. Whether the start order matters is not known.
- Checked with two cabinets: the same countdown, each sees the other. `LINK = AUTO` is accepted; a try in
  this game is not recorded.

Online: none.

**Lamps and outputs**: no lamps. `RawDrive` gives the force as a Sega servo board's frames.

**Known limits**:

- The service menu (`GameShell.exe`) stops at "SECURITY FAILURE 4": it wants the cabinet's iButton key, not
  emulated.
- No coins or credits outside free play.

### GRID (`grid`)

Codemasters for Sega Europa-R, 2008, 32-bit, Direct3D 9, `GRID.exe` (known copy CRC-32 `264E2CCF`, version
1.1). It plays alone and linked, the link checked on two real cabinets. The force feedback was checked
through vJoy; a check at a real wheel is not recorded.

**Own options** (`[Game.grid]`):

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 6 (0) | This cabinet's place in `LINK`; 0: found from the PC's address. |
| `LINK` | addresses, `AUTO` or `OFF` (empty) | Outside the options page: the cabinets' addresses, cabinet 1 first, the same list on each. Empty: alone. |
| `LINK_WAIT`, `LINK_NET` | ms (2500), address prefix (empty) | Outside the options page, for `LINK = AUTO`: the time it listens, the network card to use. |

The game renders at the desktop's size: it is told `[Display] WIDTH` x `HEIGHT`, or at most 1920x1080 on
`AUTO`, as it runs out of memory above.

**Controls**:

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 10 to 245 or the calibration | Steers |
| Accelerator | `P1_Gas` | pedal, 30 to 200 or the calibration | Accelerates |
| Brake | `P1_Brake` | pedal, 30 to 200 or the calibration | Brakes |
| Start | `P1_Start` | button | Starts, confirms in the menus |
| ViewChange | `ViewChange` | button | Changes the camera |
| ResetCar | `ResetCar` | button | Puts the car back on the track |
| GearUp | `GearUp` | button | Gear up |
| GearDown | `GearDown` | button | Gear down |
| Replay | `Replay` | button | Instant replay |
| Pause | `Pause` | button | Pauses the game |
| LookBack | `LookBack` | button | Looks behind |

Read from an emulated DirectInput joystick named "SEGA IO Controller", after the game's
`actionMapSEGAController.xml`. The ranges come from `[CalibrationData]` of `ShellData\ShellData.ini`. The
PC's own controllers are hidden from the game. No boost or music button. windowsloader has no coin input for
it: the known copy runs in free play.

**Force feedback**: computed by the game, sent as a signed torque. It is one byte written to I/O port 0x1020
through `inpout32` (windowsloader's, the real driver is never loaded). Bit 4 clear pushes left, strength (15
- nibble) / 14; bit 4 set pushes right, (15 - nibble) / 15; nibble 15 is no force. windowsloader plays it at
full scale as one SDL constant force, and lets it go when the game writes nothing for 300 ms. It has no
strength or damper option of its own; the general settings (`FFB_Strength`, `FFB_GAIN_CONSTANT`) apply.

**Link**: 1 to 6 cabinets, the game's "party".

- Transport: discovery by UDP broadcast on 12000 and 12001, then UDP and TCP on 7342 and 7343. The firewall
  must let them in.
- Identity: `CabinetID` of `ShellData.ini` is answered from `LINK`; the lowest number hosts. windowsloader
  corrects two fields of the game's discovery server (territory, track pack), without which no search is
  answered.
- To race together: Start on cabinet 1 ("WAIT TO START MULTIPLAYER"), then on the others.
- Checked with two cabinets: the same countdowns, one race with four computer cars. `LINK = AUTO` is
  accepted; a try in this game is not recorded.

Online: none.

**Lamps and outputs**: no lamps. `RawDrive` gives the force as a Sega servo board's frames.

**Known limits**:

- No service menu: the Europa-R shell needs a Dinkey hardware key, not emulated.
- No coins or credits outside free play.
- The picture's placement was not measured in every display mode.

### DiRT Showdown (`showdown`)

Codemasters for Sega Amusements, PC, 2015, 32-bit, Direct3D 11, `Showdown.exe` (known copy CRC-32
`879BB2CD`, version 1.2). It plays alone and linked; the force feedback was set at a real wheel and the link
checked on two real cabinets.

**Own options** (`[Game.showdown]`):

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 8 (0) | This cabinet's place in `LINK`; 0: found from the PC's address. |
| `FFB_DAMPER` | 0 to 100 % (100) | Damper played by the wheel itself, against its own speed. Applied at once. |
| `FFB_STRENGTH` | 0 to 200 % (70) | Scales the game's force. Applied at once. |
| `LINK` | addresses, `AUTO` or `OFF` (empty) | Outside the options page: the cabinets' addresses, cabinet 1 first, the same list on each. Empty: alone. |
| `LINK_WAIT`, `LINK_NET` | ms (2500), address prefix (empty) | Outside the options page, for `LINK = AUTO`: the time it listens, the network card to use. |

The render size follows `[Display] WIDTH` / `HEIGHT`, or the desktop, at most 1920x1080, on `AUTO`.

**Controls**:

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 10 to 245 or the calibration | Steers |
| Accelerator | `P1_Gas` | pedal, 30 to 200 or the calibration | Accelerates |
| Brake | `P1_Brake` | pedal, 30 to 200 or the calibration | Brakes |
| Start | `P1_Start` | button | Starts, confirms |
| ViewChange | `ViewChange` | button | Changes the camera |
| Boost | `Nitro` | button | Boost |
| MusicUp | `MusicUp` | button | Next music |
| MusicDown | `MusicDown` | button | Previous music |
| ResetCar | `ResetCar` | button | Puts the car back on the track |

Read from an emulated DirectInput joystick named "SEGA IO Controller", after the game's
`sega_controller.xml`; it is also shown as a HID device, without which the game drops it. The ranges come
from `[CalibrationData]` of `ShellData\ShellData.ini`. No gear, pause, replay or look-back button. The Sega
shell's messages (TCP 127.0.0.1:18888) are answered by windowsloader, which announces one credit in free
play.

**Force feedback**: computed by the game, sent as a signed torque. It is a stiff centring spring, a term of
the wheel's speed and a 10 Hz shake after some impacts, summed by the game into one byte written about 90
times a second to the parallel port 0x378 through `inpout32` (windowsloader's, the real driver is never
loaded). Bit 4 clear pushes left, strength (15 - nibble) / 14; bit 4 set pushes right, (15 - nibble) / 15;
nibble 15 is no force. windowsloader scales it by `FFB_STRENGTH`, plays it as one SDL constant force, lets
it go when the game writes nothing for 300 ms (loading), and adds the wheel's own damper (`FFB_DAMPER`): at
full scale and without damper, a quick wheel swings by itself.

**Link**: up to 8 cabinets in `LINK`; the game's own maximum is not known.

- Transport: discovery by UDP broadcast on 1240, then TCP and UDP on 1001; the race session on 1000 and
  1250, held by cabinet 1 in the race checked.
- Identity: `CabinetID` of `ShellData.ini` is answered from `LINK`; the file is not changed.
- To race together, choose MULTI-PLAYER; no screen waiting for opponents was seen.
- Checked with two cabinets: one race, the same points on both. `LINK = AUTO` is accepted; a try in this
  game is not recorded.

Online: none.

**Lamps and outputs**: no lamps. `RawDrive` gives the force as a Sega servo board's frames.

**Known limits**:

- No service menu: the Sega shell needs a Dinkey hardware key, not emulated.
- Free play only: with `[Credit] Freeplay = 0`, there is no coin input to add a credit.
- The game's Rapture3D sound driver is refused (it crashes without its registry settings); OpenAL's
  DirectSound one is used.

### Sonic & Sega All-Stars Racing (`ssasr`)

Sega RingWide, 2011, 32 bits, Direct3D 9, `game.exe` (CRC32 `CEDBD852`), 1280x720. Service menu:
`gametest.exe`, started separately. Plays; raced alone, and linked with two real cabinets.

**Own options** (`[Game.ssasr]`)

| Option | Values (default) | What it does |
|---|---|---|
| `FREE_PLAY` | true, false (true) | Free play; false: one game a coin |
| `CABINET` | 0 to 8 (0) | Number in the link; 0: from the PC's address in `LINK` |
| `VIRTUAL_DISPLAY` | `AUTO`, `<width>x<height>`, `OFF` (`AUTO`) | Screen size told to the game; `AUTO`: 1280x720 when the real screen is smaller |
| `LINK` | empty, `AUTO`, addresses (empty) | The linked PCs, cabinet 1 first; in the file, not in the menu's table |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0-255, centre 128 | Steers |
| Accelerator | `P1_Gas` | pedal, 0-255 | Accelerates |
| Drift | `P1_Brake` | pedal, 0-255 | The cabinet's drift pedal |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service button |
| Test | `Test` | button | Test button |
| Coin | `P1_Coin` | button | Coin |
| Item | `Action` | button | Uses the item |

Read from an emulated JVS board through the `mxjvs` driver (COM4 for `gametest.exe`). No key section of its
own.

**Force feedback**: computed by the game, sent to a Sega servoboard emulated on COM1 (same commands as
Initial D 6 to 8). The board answers the wheel's check made at the start ("KICKBACK INITIALIZE"). The wheel
gets an SDL haptic constant force and its own spring, damper and sine effects. The game's maximum force and
gain are kept: no option of its own.

**Link**
- Local: up to 8 cabinets, UDP 47616, 47872 (broadcast) and 48879 (presence), on the game's network
  192.168.88.k translated to the PCs of `LINK` (the same list on every PC, or `AUTO`). Each cabinet takes its
  address from its number in the link; the test menu's CABINET ID is no longer needed. Start is pressed on
  each cabinet to join the race. Raced with two real cabinets.
- Online: none.

**Lamps and outputs**: `RawDrive` (the servoboard's frames); the JVS board's outputs as `RawLamps`, not named.

**Known limits**
- The Test button closes the game without opening `gametest.exe`.
- The force's direction at a real wheel is not recorded as confirmed.
- More than two cabinets never checked.

### K.O. Drive (`kodrive`)

Sega RingWide, 2013, 32 bits, Direct3D 9, `M-DriveR_RingWide.exe` (CRC32 `0C2B0515`; service menu:
`TestMode.exe`, with `-t`). Plays; raced alone, and linked with two real cabinets.

**Own options** (`[Game.kodrive]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 6 (0) | Number in the link; 0: from the PC's address in `LINK`. Cabinet 1 leads the race |
| `LINK` | empty, `AUTO`, addresses (empty) | The linked PCs, cabinet 1 first; in the file, not in the menu's table |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0-255, centre 128 | Steers |
| Accelerator | `P1_Gas` | pedal, 0-255 | Accelerates |
| Brake | `P1_Brake` | pedal, 0-255 | Brakes |
| Start | `P1_Start` | button | The cabinet's single START/WEAPON button |
| Service | `P1_Service` | button | Service button |
| Test | `Test` | button | Test button |
| Coin | `P1_Coin` | button | Coin |

Read from an emulated JVS board through the `mxjvs` driver (COM4 for `TestMode.exe`). No key section of its
own.

**Force feedback**: computed by the game, sent to a Sega servoboard emulated on COM1 (same commands as
Initial D 6 to 8: signed torque, positive to the left, torque pages, spring, damper, sine). The board answers
the wheel test made at power-on, without which the game stops on Error 1001. The wheel gets an SDL haptic
constant force and its own spring, damper and sine effects. The game's maximum force and gain are kept: no
option of its own, only the common `FFB_Strength` and `FFB_GAIN_...`.

**Link**
- Local: 2 to 6 cabinets, UDP 11882, on the game's network 192.168.99.k translated to the PCs of `LINK` (the
  same list on every PC, or `AUTO`). LINK ID, TOTAL MACHINE and GROUP ID (A) come from the link: nothing to
  set in the test menu. TOTAL MACHINE is the number of cabinets in `LINK`: all of them must be running.
  Cabinet 1 leads. Raced with two real cabinets.
- Online: none.

**Lamps and outputs**: `RawDrive` (the servoboard's frames); the JVS board's outputs as `RawLamps`, not named.

**Known limits**
- The "1080P" program (CRC32 `9B1CC57C`) draws its 2D screens in the top left corner only; the original one
  draws at 1024x600.
- The force's direction at a real wheel is not recorded as confirmed.
- More than two cabinets never checked.

### Let's Go Safari (`lgs`)

Sega RingWide, 2014, 32 bits, Direct3D 9, `GameSampR_RingWide.exe` (CRC32 `02E0DDB6`), 1280x720. Service menu:
`GameTestR_RingWide.exe`. Plays on a PC (course choice, driving, quiz, next zone). On a real cabinet it starts
and its key bindings were read in the log; a game played there is not recorded.

**Own options** (`[Game.lgs]`): None.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0-255, centre 128 | Two switches for the game: left at 96 or less, right at 160 or more |
| Accelerator | `P1_Gas` | pedal, 0-255 | Not read by the game |
| Brake | `P1_Brake` | pedal, 0-255 | Not read by the game |
| Start | `P1_Start` | button | Not wired to the game: the course buttons choose |
| Service | `P1_Service` | button | Service button; next line in the test menu |
| Test | `Test` | button | Test button |
| Coin | `P1_Coin` | button | Coin |
| Course1 to Course4 | `View1` to `View4` | buttons | The four course buttons |
| ViewChange | `ViewChange` | button | Changes the view |
| Wiper | `Wiper` | button | Windscreen wiper |
| Horn | `Overtake` | button | Horn |
| Firework | `Action` | button | Firework |
| LeverUp, LeverDown | `GearUp`, `GearDown` | buttons | Lever up, down |

Read from an emulated JVS board (837-14895) through the `mxjvs` driver, switches only. No key section of its
own.

**Force feedback**: no motor and no computed force. The game switches the vibration output of its JVS board on
while driving; windowsloader plays it as a shake of 25 % at 10 Hz, an SDL haptic constant force that changes
sign, weighed by `FFB_GAIN_SINE`.

**Link**: None. The game is for two players on one cabinet. Online: none.

**Lamps and outputs**: the JVS board's outputs as `RawLamps`: the lamps of the course, firework, horn, wiper
and view buttons, and the coin blocker.

**Known limits**
- A game played on a real cabinet, with its wheel, is not recorded.

### Initial D Arcade Stage 6 AA, 7 AAX and 8 Infinity (`initiald6`, `initiald7`, `initiald8`)

Sega RingEdge, 32 bits, OpenGL, one module for the three games. 6 AA (2011): `id6_dump_.exe`,
`InitialD6_GLW_RE_SBUU.exe`. 7 AAX (2012): `InitialD7_GLW_RE_SBYD_dumped_.exe`, `InitialD7_GLW_RE_SBYD.exe`.
8 Infinity (2014): `InitialD8_GLW_RE_SBZZ_redumped_.exe`, `InitialD8_GLW_RE_SBZZ_redumped4k_.exe`.
Races played. On real cabinets the games start and find each other (see Link); no linked race was played to
its end. The player's card was checked on a PC.

**Own options** (`[Game.initiald6]`, `[Game.initiald7]`, `[Game.initiald8]`, the same for the three)

| Option | Values (default) | What it does |
|---|---|---|
| `TITLE_SERVER` | `LOCAL`, `ARTEMIS` (`ARTEMIS`) | Network services played on the PC, or taken from a server |
| `TITLE_HOST` | address (empty) | The server; empty: offline |
| `TITLE_PORT` | port (8088) | The server's HTTP port |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The card's number; empty: guest. A card bought in the game has its number written here |
| `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); device (empty) | Emulated card or real reader (MIFARE, FeliCa); device: PC/SC name or serial port, `COM5:38400` |
| `FREE_PLAY` | true, false (true) | Free play, written to the board's settings (`wl_eeprom.bin`); on an empty save, from the next start |
| `FFB_FULL` | true, false (true) | Board at full strength: the game's maximum force and gain are left out |
| `FFB_GAIN` | 0 to 400 % (100) | This game's torque and vibration |
| `LINK` | empty, addresses, `AUTO` (empty) | The PCs of the in-store battle, cabinet 1 first |
| `CABINET` | 0 to 8 (0) | Number in the link, the seat for 1 and 2; 0: from the PC's address |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0-255, centre 128 | Steers |
| Accelerator | `P1_Gas` | pedal, 0-255 | Accelerates |
| Brake | `P1_Brake` | pedal, 0-255 | Brakes |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service button; next line in the test menu |
| Test | `Test` | button | Test menu (a press is made at least 2.5 s long) |
| Coin | `P1_Coin` | button | Coin |
| ViewChange | `ViewChange` | button | Changes the view |
| ShiftUp, ShiftDown | `GearUp`, `GearDown` | buttons | Shift lever pushed up, down |
| ShiftLeft, ShiftRight | `ShiftLeft`, `ShiftRight` | buttons | Shift lever pushed left, right |

Read from an emulated JVS board (837-14572: COM4 for 6 AA, the `mxjvs` driver for 7 AAX and 8 Infinity). The
emulated card goes in with the Insert key, which is fixed: it is not a `controls.ini` action. No key section
of their own.

**Force feedback**: the game computes the force and drives a Sega servoboard by serial frames of 4 bytes
(command, two 7-bit values, checksum) on COM1; the board is emulated by windowsloader. Commands: 80 effects
on or off, 81 maximum force, 83 gain, 84 constant torque (signed, -128 to 127, positive to the left), 85 sine
(frequency, amplitude), 86 damper, 87, 88 and 8B spring (point, on or off, stiffness), 9D, 9E and FB pages of
torques. The wheel gets an SDL haptic constant force for the torque and its pages, and its own spring, damper
(friction when it has none) and sine effects. `FFB_FULL` and `FFB_GAIN` set the strength per game. The scales
of the damper, of the spring's point and of the pages are readings of the game, not measures.

**Link**
- Local, the in-store battle: two seats, cabinets 1 and 2 of `LINK`. windowsloader writes pair A, seats 1 and
  2, into the game's settings (on an empty save, at the second start) and takes it back without `LINK`. A
  third cabinet and up keep the settings of their test menu. Each cabinet has its own network card,
  192.168.1.(10+k), and its own board serial number. The games' UDP broadcasts go to `TITLE_HOST` and to the
  other PCs. A server with the shop's server box is needed, on a PC that is no cabinet. `LINK = AUTO` works,
  but written addresses are the advised setting. Checked on two real cabinets: 8 Infinity kept its pair and
  opened co-op and in-store battle, 7 AAX kept its pair, 6 AA found both sides, up to the screen before the
  race.
- Online: an ArcServer named by `TITLE_HOST`. It brings ALL.Net and the player's card (HTTP, `TITLE_PORT`),
  the events and the matching (51783, 51784), the shop's server box (UDP 51457) and billing (8443). Without it
  the games run offline, as a guest or with the card's file kept in the write folder (`cards\<number>.bin`).

**Lamps and outputs**: `RawDrive` (the servoboard's frames, for BackForceFeeder); the JVS board's outputs as
`RawLamps`, not named.

**Known limits**
- No linked race played to its end; no complete race checked without a server.
- The force's direction at a real wheel is not recorded as confirmed for these three games.
- 7 AAX: CLEAN STOCKER and CLEAN ROLLER of the card unit never end; ViewChange leaves them. The effect of
  `FREE_PLAY` is not recorded as checked in this game.
- 8 Infinity's `..._dumped_.exe` does not start: it lacks the Visual C++ 2008 manifest.

### Initial D Arcade Stage Zero Ver.1.31 and Ver.2 (`idz`)

Sega Nu, 2017, 64 bits, Direct3D 11, `InitialD0_DX11_Nu.exe` (CRC32 `CF32AFCE` for 1.31, `C7F92CFF` for 2.30).
The launcher also starts `amdaemon.exe` and the shop's `ServerBoxD8_Nu_x64.exe`. Both versions were raced as a
guest on a PC and start without a server on real cabinets; 2.30's in-store battle was played on two of them.

**Own options** (`[Game.idz]`, for both versions)

| Option | Values (default) | What it does |
|---|---|---|
| `LANGUAGE` | `ENGLISH`, `JAPANESE`, `CHINESE` (`ENGLISH`) | Language of amdaemon's messages, not of the game |
| `TITLE_SERVER` | `LOCAL`, `ARTEMIS` (`ARTEMIS`) | Network services played on the PC, or taken from a server |
| `TITLE_HOST` | address (empty) | The server; empty: offline |
| `TITLE_PORT` | port (80) | The server's ALL.Net port |
| `USERDB_PORT` | port (10000) | The server's user database port; in the file, not in the menu's table |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The emulated card's number; empty: no card. Taken at once |
| `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); device (empty) | Emulated card or real reader (MIFARE, FeliCa); device: PC/SC name or serial port, `COM5:38400` |
| `FREE_PLAY` | true, false (true) | Free play, written to the board's EEPROM; on an empty save, from the next start |
| `FFB_FULL` | true, false (true) | Board at full strength: the game's maximum force and gain are left out |
| `FFB_GAIN` | 0 to 400 % (100) | This game's torque and vibration |
| `LINK` | empty or addresses (empty) | The PCs of the in-store battle, cabinet 1 first; no `AUTO` for this game |
| `CABINET` | 0 to 8 (0) | Number in the link; 0: from the PC's address |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0-0xFFFF, centre 0x8000 | Steers |
| Accelerator | `P1_Gas` | pedal, 0-0x3000 | Accelerates |
| Brake | `P1_Brake` | pedal, 0-0x3000 | Brakes |
| Coin | `P1_Coin` | button | Coin |
| Test | `Test` | button | Test menu |
| Service | `P1_Service` | button | Service button; next line in the test menu |
| Start | `P1_Start` | button | Start |
| ViewChange | `ViewChange` | button | Changes the view |
| Up, Down, Left, Right | `SelectUp`, `SelectDown`, `SelectLeft`, `SelectRight` | buttons | Move in the menus |
| Gear1 to Gear6 | `Gear1` to `Gear6` | buttons | 6-speed H shifter |
| GearUp, GearDown | `GearUp`, `GearDown` | buttons | Sequential shift, turned into the H shifter's gears (0 to 6) |

Read by amdaemon from an emulated JVS board (837-14572, `mxjvs` driver); the inputs go from the game's process
to it. The emulated card is held on the reader with the Insert key, which is fixed: `P1_Card` is not read
here. No key section of its own.

**Force feedback**: computed by the game, sent to a Sega servoboard emulated on COM1 (same commands as
Initial D 6 to 8: signed torque, positive to the left, spring, damper, sine, torque pages). The wheel gets an
SDL haptic constant force and its own spring, damper and sine effects. The torque's direction was checked with
the game's FORCE FEEDBACK TEST. The game asks for half of the board's strength only, hence `FFB_FULL`; its
torques reached 104 of 127 in races.

**Link**
- Local, the in-store battle: addresses in `LINK` on every PC. Each cabinet has its own card,
  192.168.172.(10+k), and its own board serial number; the game's broadcasts are sent to each PC. The shop's
  server box runs on cabinet 1 only. SEAT NUMBER in the game's test menu must be the cabinet's number. Played
  with two real cabinets in Ver.2.30, ArcServer on a third PC. With 1.31: not known (the correction of the
  game's own address is made for 2.30). `CABINET` goes to 8; more than two never checked.
- Online: an ArcServer or ARTEMiS named by `TITLE_HOST`: ALL.Net (`TITLE_PORT`), Aime (22345) and the user
  database (10000). It brings the cards and the players' profiles. Without it ALL.Net and Aime are played on
  the PC and the game runs as a guest.

**Lamps and outputs**: `RawDrive` (the servoboard's frames). The LED board (837-15070, COM11) is answered, its
colours are not exported.

**Known limits**
- 1.31 with a server: "ERROR 8008" (the ALL.Net router) shows, then the game goes on to its attract mode; not
  without a server. Cause not known.
- Cards and profiles need a server.
- 1.31: the Test button did not confirm a line in GAME TEST MODE. A passing "ERROR 8304" may show when the
  save of an earlier run is there; the game starts again by itself.
- SYSTEM TEST MODE quits the game: the Nu's system menu is not in the copies. `FREE_PLAY` sets what it would.

### Initial D THE ARCADE (`idac`)

Sega ALLS, 2021, 64 bits, Unreal Engine 4 (graphics API not known), `GameProject-Win64-Shipping.exe`, with
`AMDaemon\amdaemon.exe` started by the launcher. Checked on a PC only, not on a real cabinet: 2.80 reaches a
race, 1.70 its attract mode and menu; 2.71 and 3.21 were run too, how far is not recorded. The game list marks
it "to try".

**Own options** (`[Game.idac]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CULTURE` | `JA`, `EN` (`JA`) | The game's language (`-culture=`) |
| `LANGUAGE` | `ENGLISH`, `JAPANESE`, `CHINESE` (`ENGLISH`) | Language of amdaemon's messages |
| `CABINET_TYPE` | `DZERO`, `SWDC` (`DZERO`) | Cabinet the kit is in: DIP 2 and the Aime reader's model (837-15286 or 837-15396) |
| `SEAT` | `S`, `1`, `2`, `3`, `4` (`S`) | DIP 1, 3, 4 and 5; `S`: alone, or `CABINET`'s seat when linked. Seat 1 is the delivery server |
| `FREE_PLAY` | true, false (true) | Free play, written to amdaemon's `sysfile.dat` |
| `TITLE_SERVER` | `LOCAL`, `ARTEMIS` (`ARTEMIS`) | Network services played on the PC, or taken from a server |
| `TITLE_HOST` | address (empty) | The server; empty: offline |
| `TITLE_PORT` | port (80) | The server's ALL.Net port |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The emulated card's number; empty: no card. Taken at once |
| `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); device (empty) | Emulated card or real reader (MIFARE, FeliCa); device: PC/SC name or serial port, `COM5:38400` |
| `FFB_CONSTANT` | 0 to 400 % (100) | The motor's torque |
| `FFB_RUMBLE` | 0 to 400 % (100) | The motor's vibration |
| `FFB_DAMPER` | 0 to 400 % (100) | The motor's damper |
| `FFB_CENTERING` | 0 to 400 % (100) | The pull to the centre made from the damper command |
| `INDRUN_PATCH` | file name (empty) | Fallback only: a patch file for `IndRun.dll`, segatools' format |
| `LINK` | empty, addresses, `AUTO` (empty) | The shop's PCs, cabinet 1 first |
| `CABINET` | 0 to 8 (0) | Number in the link; 0: from the PC's address. Only 1 to 4 are seats |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0-0xFFFF, centre 0x8000 | Steers |
| Accelerator | `P1_Gas` | pedal, 0-0xFFFF | Accelerates |
| Brake | `P1_Brake` | pedal, 0-0xFFFF | Brakes |
| Coin | `P1_Coin` | button | Coin |
| Test | `Test` | button | Test button |
| Service | `P1_Service` | button | Service button |
| Start | `P1_Start` | button | Start |
| ViewChange | `ViewChange` | button | Changes the view |
| Up, Down, Left, Right | `SelectUp`, `SelectDown`, `SelectLeft`, `SelectRight` | buttons | Move in the menus |
| Gear1 to Gear6 | `Gear1` to `Gear6` | buttons | 6-speed H shifter |
| GearUp, GearDown | `GearUp`, `GearDown` | buttons | Sequential shift, turned into the H shifter's gears (0 to 6) |

Read by amdaemon from an emulated USB HID board (837-15257 "IO4"). The emulated card is held on the reader
with the Insert key, which is fixed: `P1_Card` is not read here. No key section of its own.

**Force feedback**: computed by the game, sent to the 838-15069 motor board emulated on COM1 (the servoboard's
4-byte frames): 84 torque (signed, positive to the left), 85 vibration (strength of 127, period 0 to 40 for 10
to 170 ms), 86 damper (0 to 40). windowsloader adds a pull to the centre taken from the damper command
(`FFB_CENTERING`). The wheel gets an SDL haptic constant force and its own spring, damper and sine effects.

**Link**
- Local: `LINK` (addresses or `AUTO`) and `CABINET`, seats 1 to 4. Each cabinet has its own card,
  192.168.172.(10+k); the broadcasts are sent to each PC. Never checked with two cabinets.
- Online: an ArcServer or ARTEMiS named by `TITLE_HOST`: ALL.Net (`TITLE_PORT`), Aime (22345), title, matching
  and echo servers (the game's `*.sega-initiald.net` names are sent there). It brings cards and profiles.
  Without it ALL.Net and Aime are answered on the PC.

**Lamps and outputs**: the I/O board's 14 outputs as `RawLamps`. The LED board (837-15070, COM2) is answered,
its colours are not exported.

**Known limits**
- Never checked on a real cabinet, nor with a second one.
- With an empty write folder, the seat switches and free play are taken from the second start.

### Sega World Drivers Championship (`swdc`)

Sega ALLS, year not recorded, 64 bits, Unreal Engine 4 (graphics API not known),
`Todoroki-Win64-Shipping.exe` (CRC32 `3A971F3C`), started 5 s after `amdaemon.exe`. Plays alone as a guest
(race, results, game over) on a PC; its start, its steering adjustment and its inputs were checked on a real
cabinet. The game's texts are Japanese.

**Own options** (`[Game.swdc]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | `CABINET`, `MINI` (`CABINET`) | Type of cabinet, not a link number: full (dashboard, LED board) or mini |
| `LANGUAGE` | `ENGLISH`, `JAPANESE`, `CHINESE` (`ENGLISH`) | Language of amdaemon's messages, not of the game |
| `TITLE_SERVER` | `LOCAL`, `ARTEMIS` (`ARTEMIS`) | Title server played on the PC, or taken from a server |
| `TITLE_HOST` | address (empty) | The server; empty: offline |
| `TITLE_PORT` | port (80) | The server's port |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The emulated card's number; empty: no card. Taken at once |
| `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); device (empty) | Emulated card or real reader (MIFARE, FeliCa); device: PC/SC name or serial port, `COM5:38400` |
| `FREE_PLAY` | true, false (true) | Free play, written to amdaemon's `sysfile.dat` |
| `FFB_FULL` | true, false (true) | Board at full strength: the game's maximum force and gain are left out |
| `FFB_GAIN` | 0 to 400 % (100) | This game's torque and vibration |
| `LINK` | empty, `AUTO`, addresses (empty) | The shop's PCs, main cabinet first |
| `VIRTUAL_DISPLAY` | `AUTO`, `<width>x<height>`, `OFF` (`AUTO`) | Screen size told to the game; `AUTO`: 1280x720 when the real screen is smaller |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0-0xFFFF, centre 0x8000 | Steers |
| Accelerator | `P1_Gas` | pedal, 0-0xFFFF | Accelerates |
| Brake | `P1_Brake` | pedal, 0-0xFFFF | Brakes |
| Coin | `P1_Coin` | button | Coin |
| Test | `Test` | button | Test menu |
| Service | `P1_Service` | button | Service button; next line in the test menu |
| Start | `P1_Start` | button | Start |
| ViewChange | `ViewChange` | button | Changes the view |
| Up, Down, Left, Right | `SelectUp`, `SelectDown`, `SelectLeft`, `SelectRight` | buttons | Move in the menus |
| PaddleLeft, PaddleRight | `GearDown`, `GearUp` | buttons | The wheel's paddles: gear down, gear up |
| Blue, Green, Red, Yellow | `View2`, `View4`, `View1`, `View3` | buttons | The wheel's four colour buttons |
| Card | `P1_Card` | button | Holds the emulated card on the reader |

Read by amdaemon from an emulated USB HID board (837-15257 "IO4"). In a full cabinet the wheel's buttons and
paddles go through the dashboard (838-15415, COM20). No built-in key section; a user may add `[Driving.swdc]`.

**Force feedback**: computed by the game, sent to a Sega servoboard emulated on COM1 (same commands as
Initial D 6 to 8: signed torque, positive to the left, spring, damper, sine, torque pages). The wheel gets an
SDL haptic constant force and its own spring, damper and sine effects.

**Link**
- Local: `LINK` on every PC; a cabinet's place comes from its PC's address in the list, the first one being
  the main cabinet (with `AUTO`, the first one started). Each cabinet has its own card, 192.168.172.(10+k);
  the broadcasts (UDP 40257) are sent to each PC. `LINK` takes up to 8 addresses; the game's own limit is not
  known, and no linked race is recorded.
- Online: an ArcServer or ARTEMiS named by `TITLE_HOST` (title server on `TITLE_PORT`, Aime on 22345): cards
  and profiles. Without it ALL.Net, Aime and the title server are played on the PC and the game runs as a
  guest. The matching server is a local stand-in that finds no opponent: no online race.

**Lamps and outputs**: the I/O board's 14 outputs as `RawLamps` (`lamp0` Start). Full cabinet: `speed`,
`gear`, `rpm`, `dash_lamp0` to `dash_lamp7`, `led0_r` to `led8_b` (0 to 255), `fet0` to `fet2`. `RawDrive`:
the servoboard's frames.

**Known limits**
- No network race: the matching answers one player only.
- The wheel's buttons and paddles do nothing with `CABINET = MINI`.
- The service menu's force feedback test stays on "CHECKING...".
- STEER ADJUSTMENTS appears about two minutes after the first start of an empty write folder: hold Start.
- The LED board's blinking and fading are not played, the colour is sent as it is.

### Storm Racer G (`srg`)

Sega "Arcade PC Based", year not known, 32-bit, Direct3D 9, OpenAL, `racing.exe` (known copy CRC-32
`E5A27313`). It plays with reservations: coin, Start, menus and race work, and a linked race was checked on
two real cabinets, but its videos are black without their decoder and some buttons are not identified.

**Own options** (`[Game.srg]`):

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 8 (0) | This cabinet's place in `LINK`; 0: found from the PC's address. |
| `VIRTUAL_DISPLAY` | `AUTO`, `OFF` or a size (`AUTO`) | Screen size told to the game. `AUTO`: 1360x768, only when the real screen is smaller (on 1920x240 the race ran at 8 to 12 frames/s otherwise). |
| `LINK` | addresses, `AUTO` or `OFF` (empty) | Outside the options page: the cabinets' addresses, the same list on each. Empty: alone. |
| `LINK_WAIT`, `LINK_NET` | ms (2500), address prefix (empty) | Outside the options page, for `LINK = AUTO`: the time it listens, the network card to use. |

**Controls**:

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0 to 255, centre 128 | Steers |
| Accelerator | `P1_Gas` | pedal, 0 to 255 | Accelerates |
| Brake | `P1_Brake` | pedal, 0 to 255 | Brakes |
| Boost | `Nitro` | button | The boost lever, sent fully pressed or released |
| Coin | `P1_Coin` | button | Adds one to the board's coin counter |
| Start | `P1_Start` | button | Starts, confirms |
| Button1 (0x001) | `ViewChange` | button | Role not confirmed |
| Button8 (0x008) | `SelectUp` | button | Role not confirmed |
| Button10 (0x010) | `SelectDown` | button | Role not confirmed |
| Button20 (0x020) | `SelectLeft` | button | Role not confirmed |
| Button40 (0x040) | `SelectRight` | button | Role not confirmed |
| Button100 (0x100) | `Test` | button | Role not confirmed |
| Button200 (0x200) | `P1_Service` | button | Role not confirmed |

Read from the cabinet's USB board (EasyUSB214x) through `usb_io.dll`, whose functions windowsloader
replaces; the board is never opened. The players' camera (`usb_cam.dll`) is answered not connected.

**Force feedback**: the cabinet's motor is a position servo. The game does not send a force but a strength
and the window of the wheel's range (0 to 255) to hold the wheel in, and turns the motor's power on or off.
windowsloader computes a spring from them: the strength over 1000 (1 at most), times the wheel's distance
from the window's middle in half travels. It is worked out at each read of the controls, under the spring
gain (`FFB_GAIN_SPRING`), and played as one SDL constant force. The seat's shakes, the road and the
collisions, sent by other calls, are only logged.

**Link**: up to 8 cabinets, one hosting the race.

- Transport: discovery on the multicast group 234.7.7.7, UDP 5002 (`racing.cfg`, `[network] mcast`), sent to
  each PC of `LINK`; then TCP 5001 to the host.
- The cabinets are told apart by their addresses. Whether the start order matters is not known. A fixed host
  list in `racing.cfg` would be taken as it is.
- Checked with two cabinets: one race of 15 cars, the other cabinet's car seen. `LINK = AUTO` is accepted; a
  try in this game is not recorded.

Online: the game kept its records (tracks, incomes, selections) on Wahlap's servers through `NetDbSync.dll`.
No server replaces them: every request is answered offline, and the game plays without them.

**Lamps and outputs**: `RawLamps` with `lamp0` to `lamp5`, the USB board's six lamps; `pwm0` to `pwm5` (0 to
255), its PWM lights. What each one lights is not known. `RawDrive` gives the force as a Sega servo board's
frames.

**Known limits**:

- Videos are black unless the Windows Media Video 9 VCM decoder (`wmv9vcm`) is installed.
- The service menu, the wheel's calibration and the force at a real wheel have no recorded check.
- Multisampling is turned off, and the checkpoint signs are left out when the copy lacks their pictures.

## Namco

### Mario Kart Arcade GP DX (`mkdx`)

Namco System ES3, 32 bits, Direct3D 10, `MK_AGP3_FINAL.exe`. Five versions, told apart by the program's
build date: 1.05, 1.06 (USA), 1.06.35, 1.10 and 1.18 (1.10 also plays with a French translation mod). 1.18
and 1.10 play alone and were raced on two linked cabinets. 1.06.35 was raced alone on a real cabinet. 1.05
was raced on a PC only. 1.06 (USA) has its own code changes but was never tried. An unknown version starts
with the boards only, without the code changes for the key and the network: it may stop on an error.
1.05's program is limited to 2 GB, too little here: the launcher starts a copy of it without that limit, made in
`WRITE_DIR\mkdx\large-address` (beside the launcher without a write folder); the game's file is not changed.

| | 1.05 | 1.06 (USA) | 1.06.35 | 1.10 | 1.18 |
|---|---|---|---|---|---|
| Program's CRC32 | `C7BD1948`, `3CED423E` | `2A5F62F3` | `81D94584` | `4D386327` | `280295A6` |
| Protection key | Sentinel HASP, bypassed | Sentinel HASP, bypassed | Sentinel HASP, bypassed | Namco USB key, emulated | Namco USB key, emulated |
| Card reader | NFC on COM4 | NFC on COM4 | NFC on COM4 | NFC on COM4 | `bngrw.dll` |
| Emulated Banapass card | no | no | no | no | yes |
| Test input | press: on, press again: off | same as 1.05 | same as 1.05 | on while held | on while held |
| Brake | pedal, and a switch past half way | same as 1.05 | same as 1.05 | pedal | pedal |
| Wheel force and camera settings | given ON by `CAMERA_WHEEL_ON` | same as 1.05 | same as 1.05 | set in the test menu | set in the test menu |
| Online (ALL.Net) | no | no | no | no | yes |
| Link | same code, never tried | same code, never tried | same code, never tried | checked on two cabinets | checked on two cabinets |
| PCB-ID when linked | set in the test menu | set in the test menu | set in the test menu | set in the test menu | taken from the link |
| Memory | launcher starts a copy allowed over 2 GB | not known | over 2 GB as it is | not known | over 2 GB as it is |

**Own options** (`[Game.mkdx]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 4 (`0`) | The cabinet's number in the link; 0: found from the PC's address in `LINK` |
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The cabinets' PCs, cabinet 1 first. In the menu for 1.10 and 1.18 only; the other versions read it from the file too |
| `TEXTURES` | `AUTO`, `SMALL`, `FULL` (`AUTO`) | Large 3D textures at half size, about 500 MB less memory. `AUTO`: only on a GPU with less than 768 MB of its own |
| `CAMERA_WHEEL_ON` | true, false (`true`) | 1.05 and both 1.06: the game reads NAMCAM and STEERING WHEEL REACTION as ON; its settings file is not changed |
| `AUTH_SERVER` | address (empty) | ALL.Net server (ArcServer, ARTEMiS). Shown for 1.10 and 1.18, useful for 1.18 only. Empty: offline |
| `BANAPASS_ACCESS_CODE` | 20 digits (empty) | The emulated card's number (1.18 only; shown for 1.10 too). Empty: no card is ever put down |
| `BANAPASS_CHIP_ID` | 32 hex digits (empty) | The emulated card's chip ID (1.18 only). Empty: made from the access code |
| `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); name or port (empty) | A real card reader of the PC in place of the emulated one, all versions |
| `CAMERA`, `CAMERA_PICTURE` | `AUTO`, `PICTURE` or a camera's name (`AUTO`); picture file (empty: black) | Players' photos: the PC's camera, else a still picture |

`LINK_NET` and `LINK_WAIT` (read from the file, not in the menu) choose the network card and the search time
of `LINK = AUTO`.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0 (left) to 65535, middle 32768 | Steers, chooses in the menus |
| Accelerator | `P1_Gas` | pedal, 0 to 65535 | Accelerates |
| Brake | `P1_Brake` | pedal, 0 to 65535 | Brakes (1.05, 1.06: also a switch past half way) |
| Item | `Action` | button | Uses the item, confirms |
| Mario | `Nitro` | button | The Mario button |
| Start | `P1_Start` | button | Sent to the board; no use seen in 1.18's switch test |
| Coin | `P1_Coin` | button | One coin per press |
| Test | `Test` | button | Opens the test menu, which lasts while the switch is on (see the table of versions) |
| Service | `P1_Service` | button | Service |
| MenuUp | `SelectUp` | button | Test menu, up |
| MenuDown | `SelectDown` | button | Test menu, down |
| Enter | `SelectEnter` | button | Test menu, confirms |
| Card | `P1_Card` | button | Puts the emulated Banapass card on the reader (1.18 only) |

Read through a JVS board, Namco NA-JV (COM3, 115200 bauds, 10-bit analog channels). Calibrate the wheel and
the pedals in the test menu. The game also sees a DirectInput "Namco Steering Wheel" with the same wheel,
pedals and buttons: it is the only game controller listed, the PC's own ones are hidden from it.

**Force feedback**: the cabinet's motor board is emulated (COM1, 19200 bauds). The game sends it commands of
10 bytes, every 8 ms: a target position of the wheel (`0x200`: the middle), a stiffness (0 to 127), a damper
(0 to 127) and a signed vibration (-128 to 127). It is a position servo, not a torque. windowsloader
computes the force: stiffness x (wheel - target), which pushes the wheel towards the target, plus the
vibration. The wheel gets it as an SDL constant force, under `FFB_GAIN_SPRING` and `FFB_GAIN_SINE`. The
damper is received but not played. The game sends no force while the setting is OFF in its test menu:
ハンドル反力の使用 (1.18), Reaction force (French 1.10), STEERING WHEEL REACTION (1.05 and 1.06, turned ON by
`CAMERA_WHEEL_ON`).

**Link**

- Local link, up to 4 cabinets, all of the same version (1.10 and 1.18 do not link together).
- Transport: UDP. Each cabinet announces itself by broadcast on port 20199, then they talk on port 20100
  (plus the group's number). windowsloader carries these packets between the PCs of `LINK` only; the
  firewall must let them in.
- Settings: the same `LINK = 192.168.1.21,192.168.1.22` line on each PC, or `LINK = AUTO` (the first cabinet
  started is number 1; UDP 50765). The game sees cabinet N at 192.168.112.(10 + N).
- Each cabinet needs its own PCB-ID (1 to 4), else error E24-03. 1.18 takes it from the link's number. In
  the other versions, set it in the test menu (1.10: Game options, Board ID).
- 1.18: a setting saved in the test menu while linked also saves that PCB-ID, which stays when the cabinet
  plays alone.
- Checked: 1.18 (two players and two computer karts) and 1.10 (two players) raced on two cabinets.
- Online: 1.18 only. The game asks the cabinet's own ALL.Net program, `AMCUS\AMAuthd.exe`, which must be
  started with windowsloader a few seconds before the game. `AUTH_SERVER` in `[Game.mkdx]` gives the
  server's address to both. The game then reaches the title server which that server names. Which profiles
  and rankings it brings depends on that server: not known here.
- Without a server the game stays offline, shows its offline banner and plays normally: its 36-hour offline
  limit is taken as not reached in 1.10 and 1.18 (no such change is made for 1.05 and 1.06).

**Lamps and outputs**: the JVS board's outputs as `RawLamps`, `RawLamps1` and `lamp0` to `lamp15`; the
cabinet's 27 RGB LEDs as `led0_r`, `led0_g`, `led0_b` to `led26_b` (0 to 15, the order of the colours is
supposed).

**Known limits**

- The wheel's force was received in races, but its direction was not confirmed by hand on a wheel.
- The motor board's damper is not played.
- 1.18: a linked race has still to be played to its end.
- 1.18 runs at about 28 frames/s in a linked race on an old Intel GPU (HD 4600), 60 on an NVIDIA one.
  `TEXTURES` was not tried on 1.05 and 1.10, nor on an AMD GPU.
- 1.05 needs a place to write its copy of the program. With a write folder that cannot be used, it starts
  limited to 2 GB and may stay on a black screen after the attract mode.
- The card reader of 1.05, 1.06 and 1.10 (COM4) was never tried with a card.

### Wangan Midnight Maximum Tune 5, 5 DX+ and 6 (`wmmt5`, `wmmt5dxp`, `wmmt6`)

Namco System ES3X, 2014, 2016 and 2018, 64 bits, Direct3D 11, `wmn5r.exe` (5 and 5 DX+) and `wmn6r.exe` (6).
The three games share one module and the same boards. They play in Story mode, without a card, and their
two-player VS was raced on two real cabinets. 5 DX+ is told from 5 by its key library,
`hasp_windows_x64_106482.dll`.

| | 5 | 5 DX+ | 6 |
|---|---|---|---|
| Program's CRC32 | `51060B63` | `32E089BC` | `C4B9C773` |
| Files of its F: and G: drives | `F*`, `G*` beside the program | `F*`, `G*` beside the program | `TP` folder |
| Banapass reader | not played | not played | `bngrw.dll`: emulated or real card |
| Online | no | no | yes, not complete |

In the three, the HASP key and the arcade's terminal (the hall's card machine) are emulated, in free play.

**Own options** (`[Game.wmmt5]`, `[Game.wmmt5dxp]`, `[Game.wmmt6]`)

| Option | Values (default) | What it does |
|---|---|---|
| `HOLD_GEAR` | true, false (`false`) | The gear stays engaged when the H shifter is let go; taken at once |
| `CABINET` | 0 to 8 (`0`) | The cabinet's number in the link; 0: found from the PC's address in `LINK` |
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The cabinets' PCs, cabinet 1 first, the same line on each |
| `AUTH_SERVER` | IP address (empty) | 6 only: the ALL.Net server (ArcServer). Empty: offline |
| `BANAPASS_ACCESS_CODE` | 20 digits (empty) | 6 only: the emulated card's number. Empty: no card is ever put down |
| `BANAPASS_CHIP_ID` | 32 hex digits (empty) | 6 only: the emulated card's chip ID. Empty: made from the access code |
| `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); name or port (empty) | 6 only: a real card reader of the PC |

`LINK_NET` and `LINK_WAIT` are read from the file too, for `LINK = AUTO`.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0 (left) to 65535, middle 32768 | Steers, chooses in the menus |
| Accelerator | `P1_Gas` | pedal, 0 to 65535 | Accelerates, confirms in the menus (there is no Start button) |
| Brake | `P1_Brake` | pedal, 0 to 65535 | Brakes |
| View | `ViewChange` | button | Changes the view |
| Interruption | `Action` | button | The cabinet's 乱入切替 button (challenges from other cabinets); its effect in play was not noted |
| ShiftUp | `GearUp` | button | Next gear, up to 6 |
| ShiftDown | `GearDown` | button | Previous gear, down to neutral |
| Gear1 to Gear6 | `Gear1` to `Gear6` | buttons | H shifter's positions, held |
| Coin | `P1_Coin` | button | Counted by the board (the game is in free play) |
| Test | `Test` | button | Test menu, while held |
| Service | `P1_Service` | button | Service |
| MenuUp | `SelectUp` | button | Test menu, up |
| MenuDown | `SelectDown` | button | Test menu, down |
| Enter | `SelectEnter` | button | Test menu, confirms |
| Card | `P1_Card` | button | 6 only: puts the emulated Banapass card on the reader |

Read through a JVS board, Namco NA-JV (COM3). The gear lever is an H read by four switches, which
windowsloader makes from the gear engaged; a held `Gear1` to `Gear6` wins over the stepped gear.

**Force feedback**: the steering board ("STR3") is emulated (COM1, 115200 bauds). The game sends the same
10-byte commands as Mario Kart Arcade GP DX: target position, stiffness (0 to 127), damper (0 to 127) and
signed vibration. The board answers each one with the wheel's position. windowsloader makes a spring towards
the target plus the vibration, and the wheel gets them as an SDL constant force, under `FFB_GAIN_SPRING` and
`FFB_GAIN_SINE`. The damper is received but not played. The direction is right: the spring pulls the wheel
back to the centre, checked in a race on a cabinet. First turn the force ON in the test menu: ステアリング反力の使用 in
ゲーム設定 (5), STEERING POWER in GAME OPTIONS (5 DX+ and 6).

**Link**

- Local link: VS races, checked with two cabinets for each of the three games. `LINK` takes up to 8 PCs, but
  the game keeps 4 places for cabinets; more than two was never tried.
- Transport: UDP. The cabinets announce themselves to the multicast group 225.0.0.1 on port 50765;
  windowsloader sends these packets to each PC of `LINK`, and nothing to other machines.
- Settings: `LINK` and `CABINET` only, nothing in the test menu. Cabinet k is 192.168.92.(10 + k) to the
  game. Its board ID is k - 1 and its key has its own serial number. One cabinet may be started well after
  the other.
- To race: a player accepts VS in "Select VS acceptance". The player who starts on the other cabinet is
  asked "Challenge other racers?": hold the wheel to the right for YES.
- Online: 6 only, with `AUTH_SERVER`. As for Mario Kart Arcade GP DX 1.18, `AMCUS\AMAuthd.exe` must be
  started with windowsloader before the game. The game server then gets the game's connections. What it
  brings (cards, profiles) was not established.
- Without a server, the three games play offline as a guest. 6's server checks and its 36-hour offline limit
  are passed.

**Lamps and outputs**: the JVS board's outputs as `RawLamps`, `RawLamps1` and `lamp0` to `lamp15`. `lamp0`
is the steering motor's power, not a lamp; what the others are is not known.

**Known limits**

- 5 and 5 DX+: no card reader ("BANAPASSPORT CARDs cannot currently be used").
- 6 online: the game server's check at the start never ends by itself, so it is still skipped; what works
  online after that is not known.
- No camera.
- No coin mode: the emulated terminal only announces free play.
- The motor board's damper is not played.

## Taito

### Battle Gear 4 (`bg4eng`)

Taito Type X+, 2006, 32 bits, Direct3D 9, `game.exe` (v2.03, export version), 800x600, 30 frames/s.
It plays; the force feedback is partly checked. Checked on cabinets: a linked race of two. The force
feedback's direction on a real wheel is not confirmed.

**Own options** (`[Game.bg4eng]`)

None. `LINK` and `CABINET` (the cabinet's number) are read from the file only.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (0..255, centre 128) | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal (0..255) | Accelerator |
| Brake | `P1_Brake` | pedal (0..255) | Brake |
| Start | `P1_Start` | button | Start; chooses in the service menu |
| View | `ViewChange` | button | View |
| Hazard | `Hazard` | button | Hazard lights button |
| Overtake | `Overtake` | button | Overtake button |
| Side brake | `Handbrake` | button | Handbrake |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | Sequential lever; move in the service menu |
| Service, test, coin | `P1_Service`, `Test`, `P1_Coin` | buttons | Service, test menu, coin |

Read as Battle Gear 4 Tuned: JVS board on COM2, steering board on COM1, the PC's controllers hidden.
windowsloader's menu also lists `P1_Clutch` and `Gear1` to `Gear6`: without effect here (no Pro cabinet). No
keys of its own.

**Force feedback**

The same as Battle Gear 4 Tuned: one torque computed by the game, command 0x0D of the Taito steering board on
COM1, played as a constant force; nothing added.

**Link**

- Local: the same as Battle Gear 4 Tuned: up to 4 cabinets, UDP broadcast 8821 and TCP 9573, MACHINE NO set
  from the place in `LINK` or from `CABINET`. Checked with two cabinets, a race of two. It does not link with
  Tuned.
- Online: none supported.

**Lamps and outputs**: the JVS board's outputs are sent raw (`lamp<n>`); which lamp is which is not known.

**Known limits**

- A coin was not seen to credit: the copy checked is in FREE PLAY.

### Battle Gear 4 Tuned (`bg4`)

Taito Type X+, 2007, 32 bits, Direct3D 9, `game.exe` or `game4.exe` (v2.08, "2.8").
It plays, as the standard cabinet and as the Pro cabinet; the force feedback is partly checked. Checked on
cabinets: a full game and a linked race of two. The force feedback's direction on a real wheel is not
confirmed.

**Own options** (`[Game.bg4]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | `STANDARD`, `PRO` (`STANDARD`) | The cabinet's type, not its link number. Standard: 4:3, automatic or sequential gearbox. Pro: wide screen, clutch, H shifter, second JVS board |
| `HOLD_GEAR` | true, false (false) | Pro: the gear stays engaged when the H shifter is let go |
| `SPEAKERS` | `CABINET`, `STEREO` (`CABINET`) | `CABINET`: the game is told 7.1 speakers, Windows mixes them down. `STEREO`: no music |
| `NESYS_SERVER` | host[:port], `OFF` (`124.146.156.106`, port 80) | The NESYS server; `OFF` or empty: offline |
| `KEY_ID` | 7 letters or digits (empty) | The NESYS entry key's number. Empty: `OpenParrot\KeyId.txt` of the game's folder, else one is made |
| `ENTRY_KEY` | true, false (false) | The entry key is in its reader from the start. Read from the file, not in the options page |
| `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); reader name or serial port (empty) | With a real reader, a card put on it becomes a NESYS entry key |
| `ARCSERVER` | host:port (empty) | Keeps the key made for each card. Empty or not reached: the same key is computed on the PC |

The Pro and standard types share one program: the game rewrites its `config.bin` and closes itself once
after a change of type; start it again. With a write folder, Pro's saves are kept apart in `bg4pro`.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (0..255, centre 128) | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal (0..255) | Accelerator |
| Brake | `P1_Brake` | pedal (0..255) | Brake |
| Clutch | `P1_Clutch` | pedal (0..255) | Pro only, read in a race |
| Start | `P1_Start` | button | Start; chooses in the service menu |
| View | `ViewChange` | button | View |
| Hazard | `Hazard` | button | Hazard lights button |
| Overtake | `Overtake` | button | Overtake button |
| Side brake | `Handbrake` | button | Handbrake |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | Sequential lever; move in the service menu |
| Gear 1 to 6 | `Gear1` to `Gear6` | buttons | Pro only: H shifter, held; none held is neutral. With a 5-speed car the 6th position is reverse |
| Entry key | `EntryKey` | button | Puts the NESYS key in its reader, or takes it out |
| Service, test, coin | `P1_Service`, `Test`, `P1_Coin` | buttons | Service, test menu, coin |

Buttons and pedals are read on an emulated JVS board (COM2); steering on the emulated Taito steering board
(COM1), position 1024..2044. The PC's DirectInput controllers are hidden from the game. No keys of its own.

**Force feedback**

- Computed by the game, which streams one torque to the Taito steering board on COM1 (38400 baud, commands
  of 2 bytes). Command 0x0D carries it: 0x80 none, above 0x80 pushes left, below pushes right, scaled
  (value - 0x80) / 127. The other commands only set the board up and are logged.
- windowsloader adds nothing. The wheel receives one constant force, under `FFB_GAIN_CONSTANT`.

**Link**

- Local: up to 4 cabinets, UDP broadcast 8821 (each car's state) and TCP 9573. `LINK` lists the PCs; the
  MACHINE NO is this PC's place in it, or the number `LINK = AUTO` finds (`CABINET` is the type here). No
  start order known to be needed. Checked with two cabinets, a race of two. Tuned does not link with Battle
  Gear 4: their packets differ.
- Online: NESYS over HTTP, `NESYS_SERVER` (default: the NESYS Revival Project's). The player is known by the
  entry key. The game asks it for store and event data, news, cars, course records, rankings and ghosts, and
  sends its results; play with the real server has not been checked here. Without it the game plays, with a
  network error shown at the start.

**Lamps and outputs**: the JVS board's outputs are sent raw (`lamp<n>`); which lamp is which is not known.

**Known limits**

- Pro: the second JVS board's identity and the sides of the gate's sensors are supposed.
- A server that answers NESYS's requests with an HTTP error (404) was seen to crash the game.

### Chase H.Q. 2 (`chasehq2`)

Taito Type X2, 2007, 32 bits, Direct3D 9 (RenderWare), `game.exe` with `chq2.ini`, 800x600, 60 frames/s.
It plays; the force feedback is still marked partial. Checked on cabinets: a full game, the force feedback
(its default strength was chosen on a wheel) and a linked duel at 60 frames/s.

**Own options** (`[Game.chasehq2]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 2 (0) | This cabinet's number in the link; 0: its PC's place in `LINK` |
| `FFB_STRENGTH` | 0 to 200 % (50) | Strength of the game's motor force |
| `FFB_AVERAGE` | 0 to 200 ms (0) | Averages the motor force over this time; 0: as the game sends it |
| `FFB_DAMPER` | 0 to 100 % (100) | Damper added by windowsloader, held by the wheel itself |
| `SOUND_VOLUME` | 0 to 100 % (100) | The game's volume in Windows' mixer; 0: left to the game |
| `SOUND_GAIN` | 0 to 20 dB (0) | Gain added to the game's sounds |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (0..255, centre 128) | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal (0..255) | Accelerator |
| Brake | `P1_Brake` | pedal (0..255) | Brake |
| Start | `P1_Start` | button | Start; chooses in the test menu |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | Two-position lever: up is HIGH, down is LOW; it stays where it was put |
| Nitro | `Nitro` | button | PATO-NITRO button; down in the test menu |
| Shift nitro | `ShiftNitro` | button | SHIFT-NITRO button, on the lever |
| Service, test, coin | `P1_Service`, `Test`, `P1_Coin` | buttons | Service, test menu, coin |

Read on an emulated JVS board (COM2), analog channels 2 (steering), 3 and 4. The lever (SHIFT) moves up in
the test menu. The wheel and the pedals must be calibrated once there ("PLEASE CALIBRATE THE I/O FIRST"); the
result is kept in `rtc.dat`. The steering's calibration at each start is skipped. No keys of its own.

**Force feedback**

- Computed by the game for a steering motor driven by the JVS board's general purpose outputs (command 0x32):
  a force of 4 bits (0 to 15) and a direction bit. Strength: force / 15 x `FFB_STRENGTH`; direction bit set:
  pushes right. The game also gives full-force pulses one frame in two.
- windowsloader can average it (`FFB_AVERAGE`) and adds a damper (`FFB_DAMPER`).
- The wheel receives one constant force, and a damper effect it holds itself (a friction when it has no
  damper).

**Link**

- Local: 2 cabinets, DirectPlay 8 on UDP 13400. Windows' DirectPlay feature must be on. Cabinet 1 is the
  host, cabinet 2 connects to `LINK`'s first PC; the network ID is the cabinet's number less 1. Start cabinet
  1 first: without an answer, the other one hosts by itself. Checked with two cabinets, a duel.
- Online: none.

**Lamps and outputs**: `start_lamp`, `pato_lamp_r` and `analog1`, `analog2`, `analog4`, `analog5` (0 to 255);
PATO LIGHT 1 to 6 are `lamp11`, `lamp5`, `lamp6`, `lamp8`, `lamp12`, `lamp7`. `lamp2` to `lamp4`, `lamp9`
and `lamp10` are the motor's bits.

**Known limits**

- The test menu's BGM and SE volumes are the game's own: 1.7 dB a step, factory value 8, full at 18 (BGM) and
  16 (SE). Raise them there first when the sound is weak.

### D1GP Arcade (`d1gp`)

Taito Type X2, 2009, 32 bits, Direct3D 9, `game.exe` (v2.02, export version), 1360x768, 30 frames/s.
It plays; the force feedback is partly checked. Checked on cabinets: games, the spring's return to the centre
and a linked battle. The link has not been tried again since DirectPlay runs without its NAT helper.

**Own options** (`[Game.d1gp]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 2 (0) | This cabinet's number in the link; 0: its PC's place in `LINK` |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal | Accelerator |
| Brake | `P1_Brake` | pedal | Brake |
| Start | `P1_Start` | button | Start; also passes "Will you use a card?" without one |
| View | `ViewChange` | button | View |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | Sequential lever |
| Side brake | `Handbrake` | button | Handbrake |
| Service, test, coin | `P1_Service`, `Test`, `P1_Coin` | buttons | Service, test menu, coin |

Buttons are read on an emulated JVS board (COM2). The wheel and the pedals are read through DirectInput:
windowsloader shows one virtual "Immersion TouchSense Steering Wheel" (X: wheel, Y: accelerator, Z: brake).
The game does not run without a mouse: a still one is given when the PC has none. No keys of its own.

**Force feedback**

- Computed by the game with Immersion's library (`IFC23.dll`, effects of `game.ifr`), as DirectInput 7 effects
  on the virtual wheel: springs, dampers, sines and constant forces.
- windowsloader works out each effect: the constant, ramp and periodic ones, and the springs from the wheel's
  position, limited by their saturation. Each kind goes under its own gain. Dampers, frictions and inertias
  are left out, as they need the wheel's speed.
- The wheel receives their sum as one constant force. The game gives a direction as an angle: a constant force
  is played whole on the wheel's axis, where a DirectInput driver may give only part of it.

**Link**

- Local: 2 cabinets, DirectPlay 8 on UDP 55555 (the client's own port is left to DirectPlay, 2302 and up).
  Windows' DirectPlay feature must be on. Cabinet 1 is HOST, cabinet 2 CLIENT, whatever the test menu's
  CONNECTION METHOD; the client finds the host by broadcast. Then LINK BATTLE in Mode Select. No start order
  known to be needed. Raced with two cabinets.
- Online: none supported.

**Lamps and outputs**: the JVS board's outputs are sent raw (`lamp<n>`); which lamp is which is not known.

**Known limits**

- The magnetic card reader and the card vendor (COM1) are not emulated: the game reports their error, and is
  played without a card.
- Alone, the start waits about 35 s on "Connection: FAILURE".
- The strength and direction of the constant forces are not confirmed on a wheel; they may be too strong.

### Valve Limit R (`vlimitr`)

Taito Type X, 2005, 32 bits, Direct3D 9, `launcher.exe` (VL1.34JA), 640x480 in 16-bit colours.
Also known as Virtua R-Limit. It plays; the force feedback is partly checked. Checked on cabinets: games and a
linked race of two.

**Own options** (`[Game.vlimitr]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 4 (0) | This cabinet's number in the link; 0: its PC's place in `LINK` |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal (0..255) | Accelerator |
| Brake | `P1_Brake` | pedal (0..255) | Brake |
| Start | `P1_Start` | button | Start |
| Nitro | `Nitro` | button | Nitro button |
| View | `ViewChange` | button | View |
| Side brake | `Handbrake` | button | Handbrake |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | Sequential lever |
| Service, test, coin | `P1_Service`, `Test`, `P1_Coin` | buttons | Service, test menu, coin. Test is taken only on the screen that waits for it |

Buttons and pedals are read on an emulated JVS board (COM2), analog channels 1 (accelerator) and 2 (brake);
steering on the emulated Taito steering board (COM1). The PC's controllers are hidden from the game. The first
start asks "PLEASE CALIBRATE I/O DEVICE": calibrate the pedals in the test menu (I/O CHECK), again for each
new write folder. No keys of its own.

**Force feedback**

- The game sends the parameters of effects to the Taito steering board on COM1, as Battle Gear 3 does; on the
  cabinet the board makes the forces.
- Commands used: 0x01 constant torque (0x80 none, above pushes left), 0x03 spring, 0x05 and 0x06 the
  vibration's frequency (Hz) and amplitude. Left out: 0x02 friction and 0x04 damper.
- windowsloader plays the board: the spring from the wheel's position, the vibration as a sine, each under its
  own gain. The wheel receives their sum as one constant force.

**Link**

- Local: up to 4 cabinets, DirectPlay 8 on UDP 13400. Windows' DirectPlay feature must be on. The NETWORK-ID
  is this cabinet's number; cabinet 1 hosts and the others join it. Checked with two cabinets, a race of two;
  not known to have been tried again since DirectPlay runs without its NAT helper.
- Online: none supported.

**Lamps and outputs**: the JVS board's outputs are sent raw (`lamp<n>`); which lamp is which is not known.

**Known limits**

- The strengths of the spring and of the vibration are guesses: the board's own scales are not known.
- The game does not survive a reset of the graphics card: it crashes.

### Wacky Races (`wacky`)

Taito Type X2, year not known, 32 bits, Direct3D 9, `launcher.exe` with `wr.ini`, made for 800x600.
It plays with reservations: at other sizes its 2D screens are enlarged and centred, the 3D fills the screen.
The force feedback is partly checked. Checked on cabinets: games and a linked race of two.

**Own options** (`[Game.wacky]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 4 (0) | This cabinet's number in the link; 0: its PC's place in `LINK` |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The emulated card's number; empty: no emulated card |
| `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); reader name or serial port (empty) | The card reader |
| `ARCSERVER` | host:port (empty) | Also keeps each card's password on an ArcServer; empty: on this PC only |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (0..255, centre 128) | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal (0..255) | Accelerator |
| Brake | `P1_Brake` | pedal (0..255) | Brake |
| Start | `P1_Start` | button | Start |
| View | `ViewChange` | button | View; SELECT in the test menu |
| Lever | `Action` | button | The slot's lever: uses an item |
| Card | `P1_Card` | button | Puts the emulated card on the reader |
| Service, test, coin | `P1_Service`, `Test`, `P1_Coin` | buttons | Service, test menu, coin |

Read on an emulated JVS board (COM2), analog channels 2 (steering), 3 and 4. "STEERING HAS NOT CALIBRATED" is
shown until the wheel is calibrated in the test menu. No keys of its own.

The game itself knows no card: it gives a password of 12 hexadecimal digits at the end of a single-player
game. windowsloader keeps it, with the player's name, for each card in `RuntimeData\Profiles`. A card put on
the reader on the car's choice opens the password's entry and fills it in.

**Force feedback**

The same motor as Chase H.Q. 2: computed by the game, sent in the JVS board's general purpose outputs as a
force of 4 bits (0 to 15) and a direction bit (set: pushes right), at force / 15. No strength option and
nothing added. The wheel receives one constant force.

**Link**

- Local: up to 4 cabinets, DirectPlay 8 on UDP 13405. Windows' DirectPlay feature must be on. Cabinet 1 hosts,
  the others connect to `LINK`'s first PC; the LINKID is the cabinet's number less 1. Start cabinet 1 first: a
  client waits about a minute, then hosts by itself. Checked with two cabinets, a race of two with separate
  cars, also straight after a game played alone.
- Online: none. `ARCSERVER` only keeps the cards' passwords.

**Lamps and outputs**: the JVS board's outputs are sent raw (`lamp<n>`); which lamp is which is not known.

**Known limits**

- A coin was not seen to credit (checked in FREE PLAY only).

## Konami

### GTI Club: Supermini Festa! (`gticlub3`)

Konami PC, 2008, 32 bits, Direct3D 9, `gti3.exe` or `gti3japkey.exe`, 1360x768, made for 30 frames/s.
It plays; the force feedback is partly checked. Checked on cabinets: games and a linked race of two players
with two computer cars.

**Own options** (`[Game.gticlub3]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 8 (0) | This cabinet's number in the link; 0: its PC's place in `LINK` |

The common `[Display]` `WIDTH` and `HEIGHT` set the size the game draws at.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (0..255, centre 128) | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal (0..255) | Accelerator; also taken as a button in the menus |
| Brake | `P1_Brake` | pedal (0..255) | Brake; also taken as a button in the menus |
| Start | `P1_Start` | button | Start |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | Sequential lever |
| Action | `Action` | button | The cabinet's action button; its use in a race is not known here |
| Select up, down, left, right | `SelectUp`, `SelectDown`, `SelectLeft`, `SelectRight` | buttons | Move in the menus |
| Service, test, coin | `P1_Service`, `Test`, `P1_Coin` | buttons | Service, test menu, coin |

The Konami I/O board (ACIO "HBHI", COM2, `libacio.dll`) is not emulated: windowsloader writes the controls in
the game's memory at each frame and passes the board's checks at the start. The PC's controllers are hidden
from the game. No keys of its own.

**Force feedback**

- Computed by the game, its own centring included, as one motor byte meant for the I/O board: 0x00 and 0x80
  none; 0x81 (strongest) to 0xFF (weakest) to the left; 0x7F (strongest) to 0x01 (weakest) to the right.
- windowsloader reads that byte, adds nothing, and gives the wheel one constant force. None in the menus.

**Link**

- Local: up to 8 cabinets in the option; the game's own maximum is not established. The cabinets find each
  other by UDP broadcast, ports 50002 and 50006. The CABINET ID is kept at this cabinet's number. Choose the
  in-store matching (STORE) on each. No start order known to be needed. Checked with two cabinets.
- Online: none (the maker's network is not emulated).

**Lamps and outputs**: the board's 8 lamps, `lamp0` to `lamp7`, and their brightness, `bright0` to `bright7`
(0 to 31).

**Known limits**

- The board's coin counter is not emulated; the copy checked is in free play.
- One report of computer cars too fast and passing through walls: no cause found.

### Road Fighters 3D (`rf3d`)

Konami PC, 2010, 32 bits, Direct3D 9, `jgt.dll` run by windowsloader's `wl_avsboot.exe`, 60 frames/s.
`jgt_link_cab2.dll` is accepted too. It plays. Checked on cabinets: full games at 60 frames/s, the force
feedback and a linked race of two. Start it with `windowsloader "<game folder>\jgt.dll"`; `--avs-log` after it
adds Konami AVS's own log to windowsloader's.

**Own options** (`[Game.rf3d]`)

| Option | Values (default) | What it does |
|---|---|---|
| `VIEW` | `2D`, `3D` (`2D`) | The view at the start. `3D`: both eyes' views, one line in two, for the cabinet's polarized screen and glasses |
| `CABINET` | 0 to 4 (0) | This cabinet's number in the link; 0: its PC's place in `LINK` |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (0..65535, centre 32767) | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal (0..65535) | Accelerator; starts and confirms (the cabinet has no Start button) |
| Brake | `P1_Brake` | pedal (0..65535) | Brake |
| View | `ViewChange` | button | View; confirms in the test menu |
| 2D/3D | `View1` | button | Changes between 2D and 3D, until the next start |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | The H shifter one gear up or down, neutral to 6th |
| Gear 1 to 6 | `Gear1` to `Gear6` | buttons | H shifter, held |
| Lever up, down, left, right | `SelectUp`, `SelectDown`, `SelectLeft`, `SelectRight` | buttons | The shifter's four switches themselves |
| Card | `EntryKey` | button | Presents the e-Amusement card, or takes it away |
| Service, test, coin | `P1_Service`, `Test`, `P1_Coin` | buttons | Service, test menu, coin |

Read through the Konami ACIO boards windowsloader plays: HBHI (`libacio.dll`), HGTH (`libacioEx.dll`) and the
ICCA card reader, whose keypad is the PC's numeric keypad. No keys of its own.

**Force feedback**

- Computed by the game as one torque for the HGTH board: 12 bits centred on 0x800, 0 for off. Full force is
  248 steps from the centre (0x708 to 0x8F8); above the centre pushes left.
- windowsloader adds nothing. The wheel receives one constant force, at (value - 0x800) / 248.

**Link**

- Local: up to 4 cabinets, matching by UDP broadcast 5836, then TCP. The CABINET ID is kept at this cabinet's
  number whatever the test menu says (two equal ones give ERROR 5-1551). Choose the in-store battle (MATCHING
  LOCAL AREA) on each. Either DLL serves any cabinet. No start order known to be needed. Checked with two
  cabinets.
- Online: none. e-Amusement stays offline: its start error 5-2002 is read as no error and the game starts.

**Lamps and outputs**: the HBHI board's 8 lamps, `lamp0` to `lamp7`, on or off. The LED board (HDXS) is
absent.

**Known limits**

- The e-Amusement card has one fixed number, and without a server nothing is kept on it.
- A damaged calibration in the game's `rfs.dat` is given to the game as a calibrated one.

### Thrill Drive 4: Crazy Streets (`td4`)

Konami PC, 2007, 32 bits, Direct3D 9, `td4.exe` (export version), 640x480, about 30 frames/s.
It plays, but the race can freeze (see the limits). Checked on cabinets: races and the force feedback. The
other program of the game's folder, `td4_go.exe`, is not supported.

**Own options** (`[Game.td4]`)

None.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (0..65535, centre 32767) | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal (0..65535) | Accelerator |
| Brake | `P1_Brake` | pedal (0..65535) | Brake |
| Start | `P1_Start` | button | Start; nitro in a race; confirms in the test menu |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | Shift lever; move in the test menu |
| View | `ViewChange` | button | View |
| Service, test, coin | `P1_Service`, `Test`, `P1_Coin` | buttons | Service, test menu, coin |

Read through the Konami ACIO board "PJEI" (`libacio.dll`), whose functions windowsloader answers, with the
axes fitted to the game's own calibration. No keys of its own.

**Force feedback**

- Computed by the game for the motor board "D44H" (`libtd4io.dll`), which windowsloader plays. Byte 0: the
  torque, signed, -127 to 127, negative pushes left. Byte 1: the vibration, 0 to 63.
- The wheel receives a constant force (byte 0 / 127), and a vibration it holds itself: a sine of 50 ms, at
  byte 1 / 63.
- The motor's calibration at the start (about 40 s) is simulated: no force reaches the wheel during it.

**Link**

None supported. The game has its own network code, not examined.

**Lamps and outputs**: the PJEI board's 8 lamps, `lamp0` to `lamp7`; the game uses 0, 1, 3 and 4.

**Known limits**

- The race can freeze: the picture is still drawn and the controls still answer, but the cars no longer move.
  Seen on one cabinet, shortly after the start; the cause is not known.
- The card reader is present, but no card can be put in. The moving seat's board (D44S) is absent.
- Where Windows no longer has the I3DL2 reverberation, the "Waves" one takes its place.

## Raw Thrills

### What the Raw Thrills games share

**Program.** The eleven games all run a 32-bit program named `sdaemon.exe`. windowsloader tells them apart by
the program's CRC-32, and checks the bytes of the places it changes: a build it does not know runs without
emulation, and the log says so. `D:\` (audits, settings, calibration, best times) is the game's folder. When a
game reboots its cabinet to take new settings, it ends and the launcher starts it again (three times at most).
A calibration left by another loader may have to be made again in the test menu.

**I/O boards.** No real board is opened; each game gets its inputs in its own way:

- JAMMA USB board, its 4-byte reports given every 4 ms to the game's parser: The Fast and the Furious, Drift,
  Super Bikes, Nicktoons. H2Overdrive has the same board as an object of the game.
- H2O USB board, through the game's `SetControl` function: SuperCars, SnoCross. In Super Bikes 2, the inputs
  are written in the game's own tables.
- RIO board (USB, VID 0C70, PID 0780, behind `libusb0.dll`): Cars, Batman.
- Dirty Drivin': its developer keyboard and its coin callback.

The cabinet's 12-key keypad is the PC's numeric keypad: 0 to 9, `.` or `*` for `*`, `+` or Enter for `#`. In
`controls.ini`, `Test`, `P1_Coin`, `P1_Start` and `P1_Service` are in `[Common]`, the other keys in
`[Driving]`; a `[Driving.<short name>]` section, absent by default, replaces them for one game. Where a game
has a 4-position gear lever, GearUp and GearDown move a position kept by windowsloader, first gear at the
start.

**Force feedback.** Every game that has a motor computes one signed torque itself. windowsloader takes it in
the game, limits it to -1..1 (above 0: to the left) and plays it as an SDL haptic constant force. These games
have no force option of their own: the strength, the direction and the gain are the general ones
(`FFB_Strength`, `FFB_Invert`, `[ForceFeedback] FFB_GAIN_CONSTANT`).

**Link.** Up to 8 cabinets. Put the same `LINK = address,address` line in
each PC's `[Game.<short name>]` section, cabinet 1 first, or `LINK = AUTO`: the cabinets find each other by a
broadcast on UDP 50765 and take the free numbers. `LINK_WAIT` (2500 ms) and `LINK_NET` (the network card's
network) adjust AUTO. `LINK` is set in the file only, except for Dirty Drivin'. `CABINET = 0` finds the number
from the PC's address; 1 to 8 sets it. `LINK` empty or `OFF`: alone. The games use UDP broadcasts, sent by
windowsloader to the PCs of `LINK` only; the firewall must let the game in. The ports given below are those
seen in the link's logs; others may exist. All eleven games were played with two linked cabinets.

**Aime card profiles** (The Fast and the Furious, Drift, SuperCars, Dirty Drivin', Batman). These games open
a player's profile by a PIN typed on the keypad. Here an Aime card takes its place: `P1_Card` (Insert) puts
the emulated card on the reader, or `CARD_READER` names a real one. windowsloader makes an 8-digit PIN from
the card's number and types it when the game accepts one; the card waits 60 s for that. The profile stays in
the game's files; with `ARCSERVER = host:port` it is also taken from ArcServer when the card is put, and sent
back each time the game writes it. ArcServer brings the same profile on every cabinet; no rankings, no online
race. A profile that could not be sent is tried again every 30 s. Checked on a PC; on a cabinet, not known.

**Not recorded as checked**: the settings menu (Tab) over these games, except Batman.

### The Fast and the Furious (`fnf`)

Raw Thrills PC, 2004 (built 2006), 32 bits, Direct3D 8, `sdaemon.exe` (CRC-32 `9AEBF60F`). Plays. On a
cabinet: solo race, linked race, every input in the game's switch test (simulated inputs).

**Own options** (`[Game.fnf]`)

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The emulated Aime card's number |
| Card reader: `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); reader's name or port (empty) | The emulated card, or a real reader |
| `ARCSERVER` | host:port (empty) | The server that keeps the profiles; empty: this PC only |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0..255 (centre 128) | Steers |
| Accelerator | `P1_Gas` | pedal, 1..255 | Accelerates |
| Brake | `P1_Brake` | pedal, 1..255 | Brakes |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start; chooses in the service menu |
| Service | `P1_Service` | button | Service; leaves the service menu |
| Test | `Test` | button | Opens the service menu |
| Handbrake | `Handbrake` | button | Handbrake switch |
| View | `ViewChange` | button | Changes the view; up in the service menu |
| Tunes | `MusicUp` | button | Music; leaves the service menu |
| GearUp | `GearUp` | button | Next gear (4-position lever); down in the service menu |
| GearDown | `GearDown` | button | Previous gear; up in the service menu |
| VolumeUp | `VolumeUp` | button | Moves in the service menu only |
| VolumeDown | `VolumeDown` | button | Moves in the service menu only |
| Button2 | `View2` | button | The panel's button 2 |
| Button3 | `View3` | button | The panel's button 3; down in the service menu |
| Card | `P1_Card` | button | Puts the emulated Aime card on the reader |

Read from the JAMMA USB board's reports (0x80 switches, 0xA0 pedals, 0xC0 wheel, buttons and gears, 0xE0 DIP
switches). The game's developer keyboard is off.

**Force feedback**: a torque computed by the game, a signed constant force. The original motor receives one
byte by the parallel port (7 bits of strength, 1 of direction); windowsloader replaces that function and plays
its -1..1 value. No spring, no damper. No force option of its own.

**Link**: local: up to 8 cabinets, UDP 47916. The machine ID and the networking switch are the JAMMA board's
DIP switches (1 to 3 and 8), set from `CABINET`. Raced with two cabinets; with four on one PC, the four
players see each other, but a four-player race was not obtained. Online: ArcServer, for the card profiles
only.

**Lamps and outputs**: none exported.

**Known limits**

- The force reaches the wheel; its direction was never checked.
- The volume buttons no longer change the game's volume outside the service menu: Windows' volume sets it.

### The Fast and the Furious Drift (`fnfdrift`)

Raw Thrills PC, 2007 (built 2010), 32 bits, Direct3D 8, `sdaemon.exe` (CRC-32 `8467C744`). Plays. On a
cabinet: solo race, linked race, force feedback in the right direction, inputs in the switch test.

**Own options** (`[Game.fnfdrift]`)

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The emulated Aime card's number |
| Card reader: `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); reader's name or port (empty) | The emulated card, or a real reader |
| `ARCSERVER` | host:port (empty) | The server that keeps the profiles; empty: this PC only |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0..255 (centre 128) | Steers |
| Accelerator | `P1_Gas` | pedal, 1..255 | Accelerates |
| Brake | `P1_Brake` | pedal, 1..255 | Brakes; past a third, also closes the brake switch |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start; chooses in the service menu |
| Service | `P1_Service` | button | Service |
| Test | `Test` | button | Opens the service menu |
| Handbrake | `Handbrake` | button | Brake switch |
| View | `ViewChange` | button | Changes the view; up in the service menu |
| Tunes | `MusicUp` | button | Music |
| GearUp | `GearUp` | button | Next gear; down in the service menu |
| GearDown | `GearDown` | button | Previous gear; up in the service menu |
| VolumeUp | `VolumeUp` | button | Moves in the service menu only |
| VolumeDown | `VolumeDown` | button | Moves in the service menu only |
| Button2 | `View2` | button | The panel's button 2 |
| Button3 | `View3` | button | The panel's button 3; down in the service menu |
| Card | `P1_Card` | button | Puts the emulated Aime card on the reader |

Read from the JAMMA USB board's reports. The lever has 4 positions, or 6 when the game runs with `-6speed`.

**Force feedback**: as The Fast and the Furious: a signed torque computed by the game, meant for a motor on
the parallel port, played as a constant force. No spring, no damper. No force option of its own.

**Link**: local: up to 8 cabinets, UDP 46948 (4370 is opened too). The machine ID and the networking switch
are the JAMMA board's DIP switches, set from `CABINET`; windowsloader puts back their reading, removed in the
known copy. Raced with two cabinets. Online: ArcServer, for the card profiles only.

**Lamps and outputs**: none exported.

**Known limits**

- The game's screen is always made 640x480, the size its menus are drawn for, then scaled.
- The calibration left in the known copy by another loader (wheel and accelerator) must be made again in the
  test menu (Calibration).
- 53 images a second measured in 1920x1080 on an i5-4590: the game's own computing.

### The Fast and the Furious Super Bikes (`fnfsb`)

Raw Thrills PC, 2006 (built 2010), 32 bits, Direct3D 8, `sdaemon.exe` (CRC-32 `25ED956B`). A motorbike game.
Plays. On a cabinet: solo race, linked race, inputs in the switch test.

**Own options** (`[Game.fnfsb]`)

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | handlebar axis, 0..255 (centre 128) | Steers |
| Accelerator | `P1_Gas` | throttle, 1..255 | Accelerates |
| Brake | `P1_Brake` | analog brake, 1..255 | Brakes; past a third, also closes the brake switch |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service; leaves the service menu |
| Test | `Test` | button | Opens the service menu |
| Handbrake | `Handbrake` | button | Brake switch |
| View | `ViewChange` | button | Changes the view; up in the service menu |
| Tunes | `MusicUp` | button | Music; down in the service menu |
| GearUp | `GearUp` | button | SHIFT, next gear; down in the service menu |
| GearDown | `GearDown` | button | Previous gear in a race, the brake switch elsewhere; up in the service menu |
| VolumeUp | `VolumeUp` | button | Moves in the service menu only |
| VolumeDown | `VolumeDown` | button | Moves in the service menu only |
| Button2 | `View2` | button | The panel's button 2 |
| Button3 | `View3` | button | The panel's button 3 |
| Card | `P1_Card` | button | In the table, no effect: no card profile in this game |

Read from the JAMMA USB board's reports. In a race, GearDown drives an input made from a key of the game's
developer keyboard (0x1006), which its switch test does not show.

**Force feedback**: none: windowsloader knows no motor function in this game.

**Link**: local: up to 8 cabinets, UDP 46948 (4370 is opened too). The machine ID and the networking switch
are the JAMMA board's DIP switches, set from `CABINET` (also in the byte the known copy writes by itself at
its start). Raced with two cabinets. Online: none.

**Lamps and outputs**: none exported.

**Known limits**

- One crash seen while a track loaded (`sdaemon.exe+0x74391`: the track's route object is null). Not
  reproduced in 12 starts; cause unknown.
- 53 images a second measured in 1920x1080 on an i5-4590; 60 on another cabinet.

### The Fast and the Furious Super Bikes 2 (`fnfsb2`)

Raw Thrills PC, 2010, 32 bits, Direct3D 8, `sdaemon.exe` (CRC-32 `66E8AD40`). A motorbike game. Plays. On a
cabinet: solo race, linked race, inputs in the switch test, LED bars.

**Own options** (`[Game.fnfsb2]`)

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | handlebar axis, 0..255 (centre 128) | Steers |
| Accelerator | `P1_Gas` | throttle, 1..255 | Accelerates |
| Brake | `P1_Brake` | analog brake, 1..255 | Brakes; past a third, also closes the brake switch |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service |
| Test | `Test` | button | Opens the service menu |
| View | `ViewChange` | button | Changes the view |
| Tunes | `MusicUp` | button | Music |
| GearUp | `GearUp` | button | SHIFT, next gear; down in the service menu |
| GearDown | `GearDown` | button | Previous gear; up in the service menu |
| Handbrake | `Handbrake` | button | Brake switch |
| VolumeUp | `VolumeUp` | button | Up, in the service menu only |
| VolumeDown | `VolumeDown` | button | Down, in the service menu only |

The cabinet has an H2O USB board; here windowsloader replaces the game's input poll and writes its tables (a
byte per key, a value per axis). GearDown is the Down key of the game's developer keyboard.

**Force feedback**: none: windowsloader knows no motor function in this game.

**Link**: local: up to 8 cabinets, UDP 46348. The machine ID ("Current Machine ID") and "Network enabled" of
the game's `prefs` file are read as `CABINET` gives them, the file left as it is. Raced with two cabinets.
Online: none.

**Lamps and outputs**: its serial LED board is emulated. `lamp0` to `lamp15` are the lights, also sent as
0-255 values: `start_lamp`, `light1`, `view_lamp`, `light3`, `plate`, `tunes_lamp`, `leader`, `top1` to
`top3`, `dash1`, `sub1` to `sub3`, `dash2`, `dash3`. `lamp16` to `lamp19` are the LED bars, with their share
of LEDs lit (0-255): `speedo` (48 LEDs), `brake` (32), `tailpipe1` and `tailpipe2` (16 each).

**Known limits**

- The 16 lights, in the attract mode and the race, were checked on a PC only; the LED bars on a cabinet.
- What `light1` and `light3` are is not known.
- The handlebar's calibration left by another loader must be made again in the test menu.
- 50 images a second measured in 1920x1080 on an i5-4590 (the game's own computing); 60 on another cabinet.

### The Fast and the Furious SuperCars (`fnfsc`)

Raw Thrills PC, 2010 (2014 build), 32 bits, Direct3D 8, `sdaemon.exe` (CRC-32 `B01B9D7D`). Plays. On a
cabinet: solo race, linked race, inputs in the switch test.

**Own options** (`[Game.fnfsc]`)

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The emulated Aime card's number |
| Card reader: `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); reader's name or port (empty) | The emulated card, or a real reader |
| `ARCSERVER` | host:port (empty) | The server that keeps the profiles; empty: this PC only |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0..4095 (centre 2048) | Steers |
| Accelerator | `P1_Gas` | pedal, 1..4095 | Accelerates |
| Brake | `P1_Brake` | pedal, 1..4095 | Brakes; past a third, also closes the brake switch |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service |
| Test | `Test` | button | Opens the service menu |
| View | `ViewChange` | button | Button 1, changes the view |
| Button2 | `Nitro` | button | The panel's button 2 |
| Music | `MusicUp` | button | MUSIC |
| Button3 | `View3` | button | The panel's button 3 |
| Handbrake | `Handbrake` | button | Brake switch |
| GearUp | `GearUp` | button | Next gear (4-position lever) |
| GearDown | `GearDown` | button | Previous gear |
| VolumeUp | `VolumeUp` | button | Volume up |
| VolumeDown | `VolumeDown` | button | Volume down |
| Card | `P1_Card` | button | Puts the emulated Aime card on the reader |

Given every 4 ms to the game's `SetControl(code, value)` function, in place of its H2O USB board.

**Force feedback**: a torque computed by the game, a signed constant force (-1..1, above 0 to the left), taken
from the function that drives its motor by the parallel port. No spring, no damper. No force option of its
own.

**Link**: local: up to 8 cabinets, UDP 46948. "Current Machine ID" and "Network enabled" of the game's `prefs`
file are read as `CABINET` gives them, the file left as it is. One cabinet starts, the others join on "JOIN IN
NOW!". Raced with two cabinets, and with four on one PC. Online: ArcServer, for the card profiles only.

**Lamps and outputs**: none exported.

**Known limits**

- The force reaches the wheel; its direction was never checked.

### Nicktoons Nitro Racing (`nicktoons`)

Raw Thrills PC, 2009, 32 bits, Direct3D 8, `sdaemon.exe` (CRC-32 `EC2F7B39`). A kart game. Plays, once the
wheel is calibrated in the test menu at the first start. On a cabinet: solo race, linked race, inputs in the
switch test. Its 3DNow! calculations, which today's processors lack, are translated to SSE2; its HASP key
check is answered.

**Own options** (`[Game.nicktoons]`)

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0..255 (centre 128) | Steers |
| Accelerator | `P1_Gas` | pedal, 1..255 | Accelerates |
| Brake | `P1_Brake` | pedal, 1..255 | Brakes |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service |
| Test | `Test` | button | Opens the service menu |
| View | `ViewChange` | button | Changes the view |
| VolumeUp | `VolumeUp` | button | Volume up |
| VolumeDown | `VolumeDown` | button | Volume down |
| Card | `P1_Card` | button | In the table, no effect: no card profile in this game |

Read from the JAMMA USB board's reports.

**Force feedback**: as The Fast and the Furious: a signed torque computed by the game, meant for a motor on
the parallel port, played as a constant force. No spring, no damper. No force option of its own.

**Link**: local: up to 8 cabinets, UDP 46948. The machine ID and the networking switch are the JAMMA board's
DIP switches, set from `CABINET`; the game may restart once to take them. Raced with two cabinets. Online:
none.

**Lamps and outputs**: none exported (what the game sends to its board is accepted and dropped).

**Known limits**

- The force feedback is only partly checked; its direction on a real wheel is not known.
- 53 images a second measured in 1920x1080 on an i5-4590; 60 on another cabinet.

### H2Overdrive (`h2overdrive`)

Raw Thrills PC, 2009 (2010 build), 32 bits, Direct3D 9, `sdaemon.exe` (CRC-32 `30E58AB0`). A boat game. Plays,
once the throttle lever is calibrated at the first start (forward: accelerator, back: brake, then the middle;
Boost confirms each step). On a cabinet: solo race, linked race, inputs in the switch test.

**Own options** (`[Game.h2overdrive]`)

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0..255 (centre 128) | Steers |
| Accelerator | `P1_Gas` | pedal, 0..255 | Pushes the throttle lever forward (128 to 255) |
| Brake | `P1_Brake` | pedal, 1..255 | Pulls the throttle lever back, into reverse (128 to 0) |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start, and the boost in a race |
| Service | `P1_Service` | button | Service; leaves the calibration's first screen |
| Test | `Test` | button | Held 2 s, opens the test menu |
| View | `ViewChange` | button | Changes the view |
| View2 | `View2` | button | Second view input |
| View3 | `View3` | button | Third view input |
| Boost | `Nitro` | button | The same input as Start |
| VolumeUp | `VolumeUp` | button | Volume up |
| VolumeDown | `VolumeDown` | button | Volume down |

Both pedals make one throttle lever, at rest in the middle. They are read from the JAMMA USB board's reports,
given at each poll of the game's board object. Its PortTalk driver is emulated.

**Force feedback**: computed by the game, in two parts read from its memory: a signed torque (above 0 to the
right in the game, reversed for the wheel), played as a constant force, and a centring spring (stiffness
0..1.25, brought to 0..1), played as the wheel's own spring effect. `FFB_GAIN_SPRING` adjusts the spring. No
force option of its own.

**Link**: local: up to 8 cabinets, UDP 9084 and 9096. The game expects player k at 192.168.1.(10 + k):
windowsloader translates these addresses to `LINK`'s PCs, whatever their real ones. The player number comes
from `CABINET`, and the PC's network card settings are left alone. Raced with two cabinets. Online: none.

**Lamps and outputs**: none exported.

**Known limits**

- The force feedback is only partly checked; its direction on a real wheel is not known.
- In its test page, View2 and View3 light the same VIEW as View.

### Dirty Drivin' (`dirtydrivin`)

Raw Thrills PC, 2011 (build 1.14), 32 bits, Direct3D 9, `sdaemon.exe` started with
`-WinPC -Windowed -r 1360x768` (CRC-32 `A933D4E5`; `2163043D`, another copy of the same program). Plays; its
loading takes 2 to 3 minutes. On a cabinet: solo race, linked race, force feedback received, coins and keypad.

**Own options** (`[Game.dirtydrivin]`)

| Option | Values (default) | What it does |
|---|---|---|
| `VIRTUAL_DISPLAY` | size, `AUTO`, `OFF` (`1360x768`) | The screen told to the game, then scaled to the real one; its menus are drawn for this size |
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; also on the options page |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The emulated Aime card's number |
| Card reader: `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); reader's name or port (empty) | The emulated card, or a real reader |
| `ARCSERVER` | host:port (empty) | The server that keeps the profiles; empty: this PC only |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, -1000..1000 (centre 0) | Steers |
| Accelerator | `P1_Gas` | pedal, 0..1000 | Accelerates |
| Brake | `P1_Brake` | pedal, 0..1000 | Taken away from the accelerator: negative throttle |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start, as the crank pulled |
| Service | `P1_Service` | button | Service |
| Test | `Test` | button | Held 2 s, opens the service menu |
| View | `ViewChange` | button | Changes the view |
| Crank | `Nitro` | button | The crank pulled (CRANK BACKWARD), as Start |
| VolumeUp | `VolumeUp` | button | Up, in the service menu only |
| VolumeDown | `VolumeDown` | button | Down, in the service menu only |
| Card | `P1_Card` | button | Puts the emulated Aime card on the reader |
| ShiftUp | `GearUp` | button | The lever pulled back: the crank pulled; down in the service menu |
| ShiftDown | `GearDown` | button | The lever pushed: up, in the service menu only |

windowsloader writes the steering and throttle values of the game's developer keyboard, gives it Space and V
for Start, the crank and View, and calls its coin function. Of the PC's keyboard, the game itself still reads
only the numeric keypad and Enter.

**Force feedback**: a torque computed by the game, a signed constant force read in its memory every 4 ms and
limited to -1..1. The sign is reversed, except on the mirrored tracks (8 to 14). No spring, no damper. No
force option of its own.

**Link**: local: up to 8 cabinets, UDP 9000 and 9000 + the cabinet's number. `CABINET`, or the number found by
`AUTO`, becomes the game's `Network.MachineId` (1 to 8), whatever `LocalSettings.txt` says, the file left as
it is; alone, 0 closes its network. Raced with two cabinets; `LINK = AUTO` was checked on one PC only. Online:
ArcServer, for the card profiles only.

**Lamps and outputs**: none exported.

**Known limits**

- CRANK FORWARD is not available: only the cabinet's own board gives it.
- The direction of the force on a real wheel is not known.
- A `d3d9.dll` left in its folder by another loader is ignored; its picture is drawn without multisampling.

### Cars (`cars`)

Raw Thrills PC, 2012, 32 bits, Direct3D 9, `sdaemon.exe` (CRC-32 `E0444E25`). Plays, once calibrated at the
first start. On a cabinet: solo race, linked race, inputs in the switch test, intro videos. Its HASP key is
answered.

**Own options** (`[Game.cars]`)

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0..4095 (centre 2048) | Steers |
| Accelerator | `P1_Gas` | pedal, 0..4095 | Accelerates |
| Brake | `P1_Brake` | pedal, 0..4095 | Brakes; past a third, also closes the brake pedal's switch |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service |
| Test | `Test` | button | Opens the test menu |
| VolumeUp | `VolumeUp` | button | Volume up |
| VolumeDown | `VolumeDown` | button | Volume down |
| View | `ViewChange` | button | In the table, no effect: its switch test has no view button |
| Jump | `Action` | button | Jumps |
| Flip | `Nitro` | button | Flips |
| Chatter | `Overtake` | button | Chatter |

Read from the RIO board's USB packets: switches as 4-bit change counters, axes on 12 bits.

**Force feedback**: a torque computed by the game, a signed constant force (above 0 to the left) read in its
memory. Its motor is on the parallel port, behind the PortTalk driver, which is emulated: without it, the game
computes no force. The known copies have the wheel's effects off; windowsloader has the game read
`STG_ALLOW_WHEEL_EFFECTS` as 1. No spring, no damper. No force option of its own.

**Link**: local: up to 8 cabinets, UDP 46332. `STG_NETWORK_ENABLED` is read as 1 and `STG_NETWORK_ID` as
`CABINET` - 1 in the game's `save_settings.txt`, the file left as it is. Raced with two cabinets. Online:
none.

**Lamps and outputs**: none exported (what the game sends to its board is accepted and dropped).

**Known limits**

- Without gas at the start of a race, the game drives by itself until the pedal is pressed again: its own
  behaviour. The force comes only while the player drives.
- The direction of the force on a real wheel is not known.

### Batman (`batman`)

Raw Thrills PC, 2013, 32 bits, Direct3D 11, `sdaemon.exe` (CRC-32 `0F66E24E`). Plays. On a cabinet: a mission
with its race, linked play, force feedback, inputs in the switch test. The check of the cabinet's HASP key is
answered.

**Own options** (`[Game.batman]`)

| Option | Values (default) | What it does |
|---|---|---|
| `VIRTUAL_DISPLAY` | size, `AUTO`, `OFF` (`1360x768`) | The screen told to the game, then scaled to the real one; it always draws at this size |
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |
| `AIME_ACCESS_CODE` | 20 digits (empty) | The emulated Aime card's number |
| Card reader: `CARD_READER`, `CARD_READER_DEVICE` | `EMULATED`, `PCSC`, `PN532`, `SEGA`, `PICO` (`EMULATED`); reader's name or port (empty) | The emulated card, or a real reader |
| `ARCSERVER` | host:port (empty) | The server that keeps the profiles; empty: this PC only |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0..4095 (centre 2048) | Steers |
| Accelerator | `P1_Gas` | pedal, 0..4095 | Accelerates |
| Brake | `P1_Brake` | pedal, 0..4095 | Brakes; past a third, also closes the brake button |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service |
| Test | `Test` | button | Opens the test menu |
| VolumeUp | `VolumeUp` | button | Volume up |
| VolumeDown | `VolumeDown` | button | Volume down |
| Fire | `Action` | button | Fires |
| View | `ViewChange` | button | Changes the view |
| Handbrake | `Handbrake` | button | The brake button |
| Card | `P1_Card` | button | Puts the emulated Aime card on the reader |

Read from the RIO board's USB packets, the keypad too.

**Force feedback**: a torque computed by the game, a signed constant force read in its memory, divided by 1.2
and limited to -1..1. No spring, no damper. No force option of its own. Found good on a cabinet.

**Link**: local: up to 8 cabinets, UDP 9000. windowsloader sets no machine number in this game: how it tells
the cabinets apart is not known. Played with two cabinets: each shows the other's Batmobile with the RIVAL
label, and its score. Online: ArcServer, for the card profiles only.

**Lamps and outputs**: none exported (what the game sends to its board is accepted and dropped).

**Known limits**

- The game sets Windows' general volume from its test menu's: windowsloader applies it to the game's own
  volume in the mixer instead (checked on cabinets).

### Winter X Games SnoCross (`snocross`)

Raw Thrills PC, 2022 (build 1.58), 32 bits, Direct3D 8, `sdaemon.exe` (CRC-32 `873E033B`). A snowmobile game.
Plays. On a cabinet: solo race, linked race, inputs in the switch test. The launcher runs it from a copy of
its program, kept in the write folder, that may use more than 2 GB: its textures did not load otherwise.

**Own options** (`[Game.snocross]`)

| Option | Values (default) | What it does |
|---|---|---|
| `LINK` | addresses, `AUTO`, `OFF` (empty) | The linked cabinets; in the file only |
| `CABINET` | 0 to 8 (0) | This cabinet's number; 0: found from `LINK` |

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Handlebar | `P1_Steer` | handlebar axis, 0..4095 (centre 2048) | Steers |
| Throttle | `P1_Gas` | throttle, 1..4095 | Accelerates |
| Brake | `P1_Brake` | analog brake, 1..4095 | Brakes |
| Coin | `P1_Coin` | button | Coin 1 |
| Start | `P1_Start` | button | Start |
| Service | `P1_Service` | button | Service |
| Test | `Test` | button | Opens the test menu |
| View | `ViewChange` | button | Changes the view |
| Snowballs | `Action` | button | SNOWBALL |
| Nitro | `Nitro` | button | The same input as Start |
| Bill | `Overtake` | button | The bill acceptor's input |
| VolumeUp | `VolumeUp` | button | Volume up |
| VolumeDown | `VolumeDown` | button | Volume down |

Given every 4 ms to the game's `SetControl(code, value)` function. The game runs on its own path without an
I/O board, its "board missing" reboot removed.

**Force feedback**: a torque computed by the game for the handlebar, a signed constant force read in its
memory every 4 ms (-1.2401..1.2401, above 0 to the left, brought to -1..1). No spring, no damper. No force
option of its own.

**Link**: local: up to 8 cabinets, UDP 46364. The machine ID of the game's `prefs` file is read as `CABINET`
gives it, the file left as it is. One cabinet starts the race, the other joins on "JOIN IN NOW!". Raced with
two cabinets. Online: none.

**Lamps and outputs**: none exported.

**Known limits**

- The force feedback is only partly checked; its direction on a real wheel is not known.
- 49 images a second measured in 1920x1080 on an i5-4590; 60 on another cabinet.

## Other makers

### Crazy Ride (`crazyride`)

UNIS PC, version 1.9.0, year not known, 64 bits, Direct3D 11 (Unreal Engine 4.19),
`CrazyTaxiGame-Win64-Shipping.exe`. It plays alone and linked: a race with two linked cabinets was checked
on real cabinets.

**Own options** (`[Game.crazyride]`)

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 8 (`0`) | The cabinet's number in the link; 0: found from the PC's address in `LINK` |
| `VIRTUAL_DISPLAY` | `AUTO`, a size, `OFF` (`AUTO`) | The screen told to the game. `AUTO`: 1920x1080 when the real screen is smaller; under that size the 3D view fills only three quarters of the picture |
| `LINK` | addresses, `AUTO`, `OFF` (empty) | Read from the settings file, not shown in the menu: the cabinets' PCs, cabinet 1 first |

`LINK_NET` and `LINK_WAIT` are read from the file too, for `LINK = AUTO`.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 1 (left) to 127, middle 64 | Steers, chooses the car |
| Accelerator | `P1_Gas` | pedal, 0 to 255 | Accelerates |
| Brake | `P1_Brake` | pedal, 0 to 255 | Brakes |
| Coin | `P1_Coin` | button | One coin per press |
| Enter | `SelectEnter` | button | Red button: confirms in the test menu |
| MenuDown | `SelectDown` | button | Black button: next line in the test menu |
| Test | `Test` | button | Green button: opens the test menu |
| Start | `P1_Start` | button | Starts a game, then the nitro |
| SeatPause | `SeatStop` | button | "Pause Seat Motion" |

The game reads its serial I/O board and wheel through `Plugins\UsbPluginsDll_R.dll`: windowsloader answers
that DLL's functions itself and opens no port. The wheel's range is the one calibrated in
`Setting_Test_Input.ini`.

**Force feedback**: the game drives the motor of its wheel board by a function of four numbers
(`BIND_SetSteeringWheelData`), not by a computed torque. windowsloader takes the first one at 3 as "centring
spring on", the second as its strength (out of 127; the game sends 108) and the third as a shake, sent at
crashes (divided by 20, its sign changed at each reading of the wheel). This meaning is a guess. The wheel
gets the spring and the shake as an SDL constant force, under `FFB_GAIN_SPRING` and `FFB_GAIN_SINE`. The
seat shaker's commands are only logged.

**Link**

- Local link: `LINK` takes up to 8 PCs; checked with two cabinets, in a race of 8 (the computer drives the
  other 6). More than two was never tried.
- Transport: the game's `Plugins\McastUDP.dll`, multicast 234.2.2.1 on UDP 8888, sent by windowsloader to
  each PC of `LINK`. The DLL can also open TCP connections; none was seen in a race.
- Settings: `LINK` and `CABINET` only. When linked, windowsloader gives the game its `bEnableOnline` setting
  as true, which opens its "Searching for other players" screen before the race, and answers its network
  ping.
- To race: start the game on each cabinet, choose a car, and the cabinets meet in the search screen.
- Online: none. The game's connections to outside servers are refused.
- Without `LINK`, the cabinet plays alone with computer drivers.

**Lamps and outputs**: `BoxLight_r`, `_g`, `_b`, `EdgeLight_...`, `SideLight_...`, `MachineSideLight_...` (0
or 1, the order of the colours is supposed), `SpeedLight`, `StopLight`, `BrakeLight` (0 to 3),
`GameStateLight` and `StartLight`.

**Known limits**

- The meaning of the motor's commands is supposed, and not confirmed against the real board.
- The picture of its attract mode has an open problem.
- The camera is not given to the game ("Camera Error"; Start goes on), so players have no photo.
- Loading takes from 10 s to 2 min 30 s.

### Crazy Speed Arcade (`crazyspeed`)

UNIS PC, 2010, 32 bits, Direct3D 9 (Ogre engine), `release\Client_r.exe` (CRC32 `42B6AC2D`). It plays
offline (Tournament and Time Attack) and linked: both were raced on real cabinets. The code changes for its
dongle, licence and network are made only for that program; another build is left as it is.

**Own options** (`[Game.crazyspeed]`)

| Option | Values (default) | What it does |
|---|---|---|
| `VIRTUAL_DISPLAY` | a size, `AUTO`, `OFF` (`1360x768`) | The screen told to the game, whose 2D screens are drawn for 1360x768 only |
| `CABINET` | 0 to 8 (`0`) | The cabinet's number in the link; 0: found from the PC's address in `LINK` |
| `LINK` | addresses, `AUTO`, `OFF` (empty) | Read from the settings file, not shown in the menu: the cabinets' PCs, cabinet 1 first |

`LINK_NET` and `LINK_WAIT` are read from the file too, for `LINK = AUTO`.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 1024 (left) to 0, middle 512 | Steers, chooses in the horizontal menus |
| Accelerator | `P1_Gas` | pedal, 1024 (released) to 0 | Accelerates |
| Brake | `P1_Brake` | pedal, 1024 (released) to 0 | Brakes |
| Coin | `P1_Coin` | button | One coin per press |
| Start | `P1_Start` | button | START/NOS: confirms, and the nitro in a race |
| View | `ViewChange` | button | Changes the camera; renews the game card on the title screen |
| MenuUp | `SelectUp` | button | Vertical menus, up |
| MenuDown | `SelectDown` | button | Vertical menus, down |

Read through UNIS's "game232" board, emulated on COM1 (19200 bauds, frames `AA AA`, 10 bytes,
CRC-16/Modbus). The PC's controllers are hidden from the game's DirectInput. The board's operator button,
which quits the game, is not given.

**Force feedback**: the game computes the force itself and sends it to the game232 board on COM1. Frames of
kind 6 are a signed constant force (-10000 to 10000, above 0 to the right), sent again while it lasts.
Frames of kind 7 are a vibration (strength up to 10000, frequency in 1/25 Hz). The wheel gets an SDL
constant force (`FFB_GAIN_CONSTANT`) and an SDL sine (`FFB_GAIN_SINE`). windowsloader adds no spring and no
damper, and lets the force go after 300 ms without a frame.

**Link**

- Local link: the game's own LAN mode. `LINK` takes up to 8 PCs; raced with two cabinets, more was never
  tried.
- Transport: a broadcast to find the host, then TCP, between the PCs of `LINK` only. The ports are not
  known.
- Settings: `LINK` and `CABINET` only.
- To race: on each cabinet, choose IN-STORE TOURNAMENT in GAME MODE with one short turn of the wheel to the
  right (two turns lead to TIME ATTACK, which has no link). The host chooses the track, and both start
  together.
- Online: none. The connections of the game to its maker's internet server are refused and it shows OFFLINE.

**Lamps and outputs**: none exported; the board's lamp frames are ignored.

**Known limits**

- The camera during the race was reported wrong; not understood yet.
- The direction of the force was not confirmed by hand on a cabinet. A pull to one side was reported; the
  force left on after the last frame was corrected since, and the result is not known.
- 48 to 58 frames/s in a race on an older PC (Core i5-4590), limited by the game itself; 60 in the menus.
- A white rectangle in the race display comes from a picture missing in the game's data.
- No test menu.

### Storm Rider (`stormrider`)

Wahlap PC, 2013, 32-bit, Direct3D 9, OpenAL, `motobike.exe` (known copy CRC-32 `ED34CEB0`, version 1.2.6), a
motorbike. It plays, alone and linked, checked on real cabinets. The cabinet's HASP key is answered by
windowsloader (`Lock.dll`).

**Own options** (`[Game.stormrider]`):

| Option | Values (default) | What it does |
|---|---|---|
| `CABINET` | 0 to 4 (0) | This cabinet's place in `LINK`; 0: found from the PC's address. |
| `LINK` | addresses, `AUTO` or `OFF` (empty) | Outside the options page: the cabinets' addresses, the same list on each. Empty: alone. |
| `LINK_WAIT`, `LINK_NET` | ms (2500), address prefix (empty) | Outside the options page, for `LINK = AUTO`: the time it listens, the network card to use. |

**Controls**:

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0 to 1023, centre 512 | The handlebar |
| Accelerator | `P1_Gas` | pedal, 0 to 1023 | The throttle |
| Brake | `P1_Brake` | pedal, 0 to 1023 | The game reads an on/off brake: on past half way |
| Coin | `P1_Coin` | button | Coin, the board's slot 0 |
| Test | `Test` | button | Opens the test menu, enters |
| Service | `P1_Service` | button | Service credit |
| Start | `P1_Start` | button | Starts, confirms |
| Boost | `Nitro` | button | The boost switch; no effect seen in a race |
| View1 | `ViewChange` | button | Next choice in the menus, camera in a race, test menu's cursor up |
| View2 | `SelectRight` | button | Test menu's cursor down; nothing seen in the game |
| Up | `SelectUp` | button | Previous choice in the menus, camera in a race |
| Down | `SelectDown` | button | Nothing: no bit of the board is known for it |

Read from Wahlap's board through `motobikeio.dll`, whose functions windowsloader replaces; the board is
never opened. Its memory (coins per credit, free play, bookkeeping) is kept in `wl_motobikeio.bin`, in the
write folder when there is one, else beside the game.

**Force feedback**: none. None of the board functions windowsloader emulates (`motobikeio.dll`) drives a
motor.

**Link**: up to 4 bikes.

- Transport: discovery by UDP broadcast on 9000, sent to each PC of `LINK`; then TCP 5001 and UDP 5002.
- The bikes are told apart by their addresses. The first to start a race serves it, the others join.
- Checked with two cabinets: 1P and 2P on the choice screen, one race of 12 bikes. `LINK = AUTO` is
  accepted; a try in this game is not recorded.

Online: none.

**Lamps and outputs**: none exported. The lights' 16-byte packets are only logged.

**Known limits**:

- The cabinet's lights are not decoded.
- With `[Display] PRESENT = GDI` in agent mode, the race's loading blocked; `DIRECT` did not.

### Wasteland Racers 2071 (`wasteland`)

Trio Tech PC, 2006, 32 bits, Direct3D 8 (played on Direct3D 9 by d3d8to9), `Arcade.exe` (1.6).
It plays. Checked on cabinets: races, the force feedback and a linked race of two.

**Own options** (`[Game.wasteland]`)

None. `LINK` and `CABINET` (the cabinet's number) are read from the file only.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (0..65534, centre 32767) | Steers, moves in the menus |
| Accelerator | `P1_Gas` | pedal (0..65535) | Accelerator |
| Brake | `P1_Brake` | pedal (0..65535) | Brake |
| Boost | `Nitro` | button | Boost; starts the game (the cabinet has no Start button) |
| Camera | `ViewChange` | button | View |
| Cheat 1 to 4 | `View1` to `View4` | buttons | The four CHEAT buttons |
| Gear | `GearUp` | button | GEAR button |
| Stop | `SeatStop` | button | Stops the moving seat |
| Maintenance, coin | `Test`, `P1_Coin` | buttons | Maintenance menu, coin |

Read through the functions of `SDC2.dll` (a serial board on the cabinet), which windowsloader answers. The
game does not run without a mouse: a still one is given when the PC has none. No keys of its own.

**Force feedback**

- The cabinet's wheel is a position servo. The game gives `SDC2.dll` a stiffness (`SetForce`) and a target
  position (`SetSteeringPos`, 16 bits signed).
- windowsloader computes the force: stiffness x (wheel position - target), towards the target. The damping the
  game sets (`SetDGain`) is not played.
- The wheel receives one constant force, under `FFB_GAIN_SPRING`.

**Link**

- Local: `LINK` takes up to 8 cabinets; the game's own maximum is not established. The cabinets elect a host
  by UDP broadcast 2070 (the lowest address), then race with DirectPlay 8 on UDP 5600; Windows' DirectPlay
  feature must be on. They are told apart by their addresses. Press Boost on one, then on the other while the
  first chooses its track. No start order known to be needed. Raced with two cabinets; not known to have been
  tried again since DirectPlay runs without its NAT helper.
- Online: none.

**Lamps and outputs**: `lamp0` to `lamp15`, named after the cabinet's `Inputs.xml` (such as BOOST, CAMERA,
CHEAT1, BRAKES).

**Known limits**

- Holding the Stop button was seen to crash the game.
- The introduction film runs about 90 s before the first menu, and stayed black on one test PC.
- The calibration program the maintenance menu starts is refused.

### Frenzy Express (`frenzyexpress`)

Uniana PC, 2001, 32-bit, OpenGL, 640x480, `xwin.exe` (known copy CRC-32 `DBAF1475`). A handlebar and two
pedals pushed in turn, left and right. It plays: controls, test menu and a game up to the race were checked
in agent mode; it also starts and calibrates on a real cabinet. A real handlebar with its motor was not
checked.

**Own options**: None.

**Controls**:

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis, 0 to 255, centre 128 | The handlebar |
| Accelerator | `P1_Gas` | pedal, 0 to 255 | Pushes the two pedals in turn, faster when pressed further |
| Brake | `P1_Brake` | pedal, 0 to 255 | Brakes |
| PedalLeft | `PedalLeft` | button | Left foot push |
| PedalRight | `PedalRight` | button | Right foot push |
| Test | `Test` | button | Opens the test menu |
| Service | `P1_Service` | button | Service; also counts a coin |
| Coin | `P1_Coin` | button | Coin |
| Start | `P1_Start` | button | Starts, confirms |
| Left | `SelectLeft` | button | Choice to the left |
| Right | `SelectRight` | button | Choice to the right |

Read through `xio.dll`: windowsloader replaces its `update` function and fills the variables the game reads,
once a frame. The accelerator is windowsloader's addition; the cabinet only has the two pushes. At power-on
the game calibrates the handlebar with its motor; windowsloader gives it the positions it expects, so it
passes with any wheel.

**Force feedback**: computed by the game, sent as a signed torque. It calls `setSteeringBar` of `xio.dll` at
each frame with 0 for none, or one of seven strengths: odd values 0x0B to 0x17 push the handlebar to the
left, even values 0x0A to 0x16 to the right. The game makes a pull to the middle with it, harder the further
and the faster. windowsloader plays it as one SDL constant force, 1/7 to 7/7, with no strength or damper
option of its own. The game's handlebar vibration (`setVibration`) goes to the network outputs only, not to
the wheel.

**Link**: None: no program or library of the game uses the network.

**Lamps and outputs**: `lamp` (pattern 1, 2, 4, 8), `start_lamp`, `select_lamp` (0 or 1), `vibration` (3 at
rest), `handlebar_motor` (0, 10 to 23); `RawDrive` gives the force as a Sega servo board's frames.

**Known limits**:

- A real handlebar, vJoy and the lamps have no recorded check on a cabinet.
- Another build of `xwin.exe` keeps the game's own calibration, which fails on a wheel the motor does not
  turn.

### NASCAR Team Racing, NASCAR Racing (`nascar`)

Global VR PC, 32 bits, Direct3D 9, `NASCAR_GVR.exe`: NASCAR Team Racing 2.0.2 (2009) and NASCAR Racing 1.1
(2007). Marked in progress: the race alone plays, one race for each start, without the cabinet's own menus.
Checked on cabinets: the track list and races starting. The force feedback was only checked by what is sent,
not on a wheel.

**Own options** (`[Game.nascar]`)

| Option | Values (default) | What it does |
|---|---|---|
| `TRACK` | a folder of `GameData\Tracks` (`daytona`) | The track raced, or the one first selected in the list |
| `CAR` | car number (`20`) | The player's car |
| `PICK_TRACK` | true, false (true) | windowsloader's list of the copy's tracks before the race |
| `PICK_TIMEOUT` | 0 to 300 s (0) | Takes the selected track after this time without a choice; 0: waits |

In the list: the wheel or the shift lever moves, Start chooses. It is not shown when the command line has
`-track`. Keep the disc's folders: the race needs `NASCAR\Shell\bin` and `WINDOWS\system32`. Team Racing has 13 tracks, NASCAR Racing 6; the fantasy tracks are left out, the race refuses them.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (-127..127) | Steers |
| Accelerator | `P1_Gas` | pedal (0..255) | Accelerator |
| Brake | `P1_Brake` | pedal (0..255) | Brake |
| Start | `P1_Start` | button | Start |
| View | `ViewChange` | button | View |
| Look back | `LookBack` | button | Looks behind |
| Nos | `Nitro` | button | Nitrous button |
| Music | `MusicUp` | button | Music button |
| E-brake | `Handbrake` | button | Handbrake |
| Operator | `Test` | button | The cabinet's operator button |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | The 4-position lever one gear up or down |
| Gear 1 to 4 | `Gear1` to `Gear4` | buttons | Set that gear |

No coin and no service button. windowsloader takes the place of the message functions of Global VR's
`GvrIO.dll` and gives the controls as its events, 60 times a second. The race starts with an automatic
gearbox. No keys of its own.

**Force feedback**

- The race asks `GvrIO.dll` for effects: a spring (message 0x1D: force 0 to 100, centre -90 to 90, 90 fully
  right) and two sines (0x19 and 0x1B, 0 to 100). Shocks against a wall are the spring with its centre thrown
  from one side to the other. The damper (0x35) is not played; the race was not seen to ask for it.
- The wheel receives a spring and a vibration (the stronger sine, period 50 ms), both held by the wheel
  itself.

**Link**

None. Team Racing's network library (`gvrNetComm.dll`) is left as it is; version 1.1 has none.

**Lamps and outputs**: none; the race commands no lamp.

**Known limits**

- The cabinet's menus, its database and its player accounts are not played.
- What happens after the finish has not been checked.
- The game does not cap its frame rate: on a fast PC it goes above 60 frames/s.
- The sides of the offset spring are not confirmed on a wheel.
- Richmond is drawn without its sun shadow, which made it black.
- The motion seat is refused.

### Need for Speed Underground (`nfsu`)

Global VR PC, 2005, 32 bits, Direct3D 9, `UndergroundGVR.exe` (1.1), 800x600, 60 frames/s.
Marked in progress: the race alone plays, one race for each start, without the cabinet's own menus. It needs
Windows' .NET Framework 3.5 feature. Checked on a cabinet: the picture, the frame rate and the effects sent;
the force feedback was not judged on a wheel.

**Own options** (`[Game.nfsu]`)

None. windowsloader starts the race with `-nosql`, without its database. Keep the disc's folders: the race needs
`WINDOWS\system32`.

**Controls**

| Game's control | controls.ini key | Type | What it does |
|---|---|---|---|
| Steering | `P1_Steer` | wheel axis (-128..127) | Steers |
| Accelerator | `P1_Gas` | pedal (0..255) | Accelerator |
| Brake | `P1_Brake` | pedal (0..255) | Brake |
| Start | `P1_Start` | button | Start; resets the car in a race |
| View | `ViewChange` | button | View |
| Look back | `LookBack` | button | Looks behind |
| Nitrous | `Nitro` | button | Nitrous |
| Music | `MusicUp` | button | Music button |
| E-brake | `Handbrake` | button | Handbrake |
| Operator | `Test` | button | The cabinet's operator button |
| Shift up, shift down | `GearUp`, `GearDown` | buttons | The lever one gear up or down |
| Gear 1 to 6 | `Gear1` to `Gear6` | buttons | Set that gear |

No coin and no service button. windowsloader answers the functions of Global VR's `GVRInputRaw.dll`, from
which the game reads one block of controls. No keys of its own.

**Force feedback**

- The race writes in the same block the strength of a spring (0 to 100, always centred) and of two sines (0 to
  100).
- The wheel receives a spring and a vibration (the stronger sine, period 50 ms), both held by the wheel
  itself.

**Link**

None.

**Lamps and outputs**: none; `GVRInputRaw.dll` has no lamp function.

**Known limits**

- The cabinet's menus, its database and its player accounts are not played; the track and the car are the
  race's own defaults.
- What happens after the finish has not been checked.

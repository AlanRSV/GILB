# GILB handoff (2026-11-27)

Start here in a new session, and read this file again after every context compaction (CLAUDE.md). This file covers where the project stands, how the user works, and how to build,
install and check changes. (`docs/HANDOVER.md` is an older history from October 2026. Don't use it for the current state.)

## The project

- **GILB** is a custom firmware for the SNOWSKY Echo Mini music player. It is a fork of ReChord,
  which is itself a decompile of RECHO, the first custom firmware.
  - Local folder: `C:\Users\loy\Documents\GitHub\ReChord`. GitHub: **AlanRSV/GILB** (`origin`).
  - Internal identifiers (`RECHORD_*` macros, `rechord_app.c` and so on) keep the old name on purpose.
- **Echo Library** is the companion web app.
  - Local folder: `C:\Users\loy\Documents\GitHub\musicorganizer`. GitHub: AlanRSV/musicorganizer. It runs on Railway.
  - It manages the library, covers and tags, and has a Themes page that writes GILB theme files.
  - Run the tests in WSL with Node from `~/.local/node/bin` (not on the PATH): a script that sets
    `PATH="$HOME/.local/node/bin:$PATH"`, cds to `/mnt/c/Users/loy/Documents/GitHub/musicorganizer` and runs
    `npm test`; 114 pass. `.claude/launch.json` in this repo starts its dev server the same way (its script path
    points at an old scratchpad: update it if the server won't start).
  - The dev server is launch config `echo-library` (port 5173) in `.claude/launch.json`. Restart it to see file changes.
- **Hardware:** the user owns two Echo Minis, both the **8 GB board**. One runs GILB. The other is still on
  stock 4.0.0 (drive `D:` in USB disk mode), and the user plans to flash it.
  - The user's music is on a 128 GB microSD card. Through the card reader it shows up as drive `G:`.
  - In USB disk mode the GILB player's internal storage is drive `F:` (check the label and the `GILB` folder:
    letters can change).
  - `GILB/CJK.BIN` (Japanese/Chinese/Korean glyphs) is on the GILB player; a copy is in `build/CJK.BIN`.

## How the user works

- The user picks the next item from the to-do list ("What's next on the list?"), tests each build
  on the player, and replies "Looks right", "All works" and so on.
- **Commit straight to `main`, and only when the user says "Commit and push."** End every commit message with
  `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`.
- **Release v2026.12.01, both boards (the user, 2026-12-01; published 2026-12-01):** the 512 MB board is
  out of beta; one release with `HIFIEC90.IMG` (SHA-256 FE16C956...2F722) and `MINIV900.IMG` (B6A6D013...4329),
  `CJK.BIN`, `OFL.txt`, built clean from 0bfe80d in a WSL clone (`~/gilb-rel`; 8 GB 4316 B free, 512 MB 4388),
  copied with the notes to `build/release-2026.12.01/`. 8 GB as Latest; the early beta (v2026.11.27-early-2) and
  the 512 MB beta 2 pre-releases removed (tags kept). The download site shows both boards from the release
  and one "Beta" section for any pre-release (site/public); README updated.
- **Release v2026.12.03 (2026-12-03):** both boards from **96667c3** in `~/gilb-rel`: `HIFIEC90.IMG` 72696E0D...4CF5 (8 GB 3376 B free, RAM 436), `MINIV900.IMG` 545FE00E...13FA (512 MB 3468 free, RAM 468), `RETRO.BIN` 1CEB4B37...4B3A (78 glyphs), in `build/release-2026.12.03/`. New: Cyrillic in Retro from `GILB/RETRO.BIN` (96667c3) and the steadier battery percent (07c4ea3; not yet confirmed on Nya's player). Simulator: `build/retro-cyrillic/release-check.png` (both boards). Published on GitHub as Latest (the user's word); the download site shows it with RETRO.BIN and its new note. Discord: #8gb-builds 1578121612337750086, #512mb-builds 1578121619472257107 (update 2 posts marked replaced). Copied to the user's player 2026-12-03 (F:HIFIEC90.IMG and F:GILBRETRO.BIN, hashes checked). **The user's 8 GB player: Cyrillic shows in Retro** (test album `F:Кириллица тест`, from `build/cyrillic-test/`: 4 tone tracks with Cyrillic tags).
- **Release v2026.12.02.2 (2026-12-02, "update 2"):** both boards rebuilt from **c0be532** in `~/gilb-rel`: `HIFIEC90.IMG`
  C55AC3EF...CDA9 (8 GB 3804 B free, RAM 560), `MINIV900.IMG` 7DBAA252...D8E7 (512 MB 3896 free, RAM 596), in
  `build/release-2026.12.02.2/` (NOTES.md: a "Fixed" list, then v2026.12.02's). Fixes: Huge-font titles showed
  boxes (d28 has only digits, A-Z, "dB" and a few signs: such text falls back to t17 in ui/layout.c and
  ui/nav.c lay_font; likyhosecondsoul in #bug-reports), plus Nya's cable question, spectrum lag and idle photo
  log (183bb37). Simulator: `build/huge-title/release-check.png` (both boards). GILB's Land 8648878 (live): the
  preview draws such text in Large, the font is labelled "Huge (numbers and capitals)". Published on GitHub as
  Latest (the user's word); the download site shows it. Discord: #8gb-builds 1577793152704712871, #512mb-builds
  1577793202948276266 (2026.12.02 posts marked replaced); reply to the reporter 1577793273722835049. Not yet
  flashed on the user's player (the 8 GB test image with Nya's fixes was).
- **Release v2026.12.02 (2026-12-02):** both boards rebuilt clean from 953e7f7 (with the idle-screen fix) in
  `~/gilb-rel`: `HIFIEC90.IMG` 52B34C6E...8705 (8 GB 3880 B free), `MINIV900.IMG` 083A8A73...FFA6 (512 MB 3972
  free), in `build/release-2026.12.02/` with NOTES.md updated; simulator check of both boards (Chainsaw + Retro
  amber, `sim-check/`) looks right. **Posted on Discord** (the user's word) in #8gb-builds (msg 1577602435138981968)
  and #512mb-builds (1577602467053437008), each with its image, CJK.BIN, OFL.txt and two screenshots. **Published
  on GitHub** as Latest (v2026.12.02, the user's "Publish it"); the download site shows it.
  **The user's 8 GB player, 2026-12-02: looks right, the idle screen fades.** The 2026.12.01 Discord posts
  are marked as replaced. The site's "The looks" section is in a0177e7.
- **Keys for the next releases (the user, 2026-12-01): both boards `REVERSE_LISTS=1 SWAP_VOLUME=0`** (VOL-
  moves up in lists, VOL+ louder: as the user's own player and v2026.11.25; `release/build.sh` already does
  this). This changes the 512 MB beta's lists from stock's direction; the user waits for testers' feedback.
- **512 MB tester builds, from 2026-11-29: `REVERSE_LISTS=0 SWAP_VOLUME=0`** (Nya in #feature-ideas: both
  follow the on-screen bar; VOL+ up in lists and VOL+ louder). Sent as build/test-512m-keys/MINIV900.IMG
  (SHA-256 37255247...fccb) in #bug-reports, replacing build/test-512m-batch; the note below is older.
  **Since 2026-11-30 the public 512 MB beta 2 is a clean build of ee88617** (the SD fix too; SHA-256
  428231174FA5BE105D5DB34F2DD606DB068A6B6F6ECC0A72D27A6868914C6274, in `build/release-512m/`, built in a
  fresh WSL clone, ~/gilb-clean, because `make clean` deletes all of build/; GitHub asset and notes
  replaced, a new #512mb-builds post, the previous one marked replaced; the site and the download link
  checked). Before that, the image from 7361cc9 was beta 2 (2026-11-29: the GitHub asset and notes
  replaced, a new post in #512mb-builds, the old one marked replaced; the site reads it from GitHub).
- **SD card put in while on (2026-11-29; arcmlr confirmed it on a 512 MB player 2026-11-30):** an empty slot reads "card in", so a card put in
  later was never seen. `services/sdcard.c` now retries the card every 2 s while "in" and unmounted (no
  internal block queued); +68 B (512 MB: 3164 B free). Simulator: `--cd-stuck`, script `sdin FILE` /
  `sdout`; passed (mounted 1.4 s after sdin, the library found it; normal pin path and no-card runs fine).
  Sent to Nya and arcmlr as build/test-512m-sd/MINIV900.IMG (SHA-256 6B1A9125...A30F); confirmed.
  The 8 GB + Programs build had 4 B to spare. It is dev only now (below), so that does not block.
- **Base 8 GB test image with every current fix (2026-11-30; superseded by v2026.12.01):** a fresh clone of 3ddfcaa in
  WSL (`~/gilb-8g`), `make cfw-img BOARD=8g REVERSE_LISTS=1` with stock 4.0.0's HIFIEC40.IMG:
  `build/test-8g-fixes/HIFIEC90.IMG`, SHA-256 A2F25B3F...957B3D. Core A **3100 B free, 28 above the
  3072 floor** (RAM 508 B free): F2 (30-50 B) would not fit without the core A cleanup batch. It has the
  24/192 FLAC point, POWER hold wake, DAC power and SD card fixes (all shared code). 8 GB simulator
  (`rechord_sim_8g`, `--cd-stuck`): boot, browse, FLAC plays, POWER screen off/on, POWER held 700 ms
  with the screen off wakes it (not a power-off), a card put in is found 2 s later. Not covered by the
  simulator: core B's FLAC decoding, USB DAC, the 8 GB storage chip's start-up. Not yet on a player.
- Always build with **`REVERSE_LISTS=1`**, because the user wants VOL- to move up in lists. **Except the
  512 MB tester's builds:** `REVERSE_LISTS=1 SWAP_VOLUME=1` (the tester's ask, 2026-11-28: lists as
  before, the volume the other way: VOL- raises it; `SWAP_VOLUME` also flips sliders, EQ bands,
  seeking and the brightness shortcut). The public 512 MB beta is built the same way (the user's
  choice, 2026-11-28; its notes say so).
- **Fix batch for the 512 MB tester (2026-11-28, committed 1d0567f; the user: test each fix in the
  simulator, build the image only when the batch is done):** (1) `SWAP_VOLUME` (above); (2) **`cpu_b=auto` is now
  the default on both boards** (`services/config.c`; saved only when not auto). The tester's 24/192
  stutter was core B at 96 MHz (35-50 M cycles/s decoding, input still buffered at each underrun), not
  storage. The FLAC point has never run on a 512 MB player; the self-test falls back to 96 if it fails.
  (3) **POWER held with the screen off wakes it** (`ui/nav.c` nav_key: IG_HOLD as well as IG_TAP when
  off). The tester's USB DAC wake presses were 500+ ms holds, and the DAC loop runs nav_tick (the
  power menu's wake) only while the screen is on. Simulator: a 700 ms hold wakes at 500 ms; taps as before.
  Core A after all three: 8 GB+Programs 3160 B free (88 above the floor), 512 MB 3340. The batch's
  image: `build/test-512m-batch/MINIV900.IMG` (`REVERSE_LISTS=1 SWAP_VOLUME=1`, SHA-256
  2E9222EB...2323), not yet on a player.
- **The FLAC point failed on the 512 MB player (Nya's log, 2026-11-28):** "core B did not finish", every
  core-B value 0. A study of stock (MINIV400 vs HIFIEC40) found the same 1344/224/448 point and no
  voltage step on both boards; GILB's point has likely never run with core B awake on any board
  (every log: "0 boots tried"). Suspect: GILB's hold/wake (core B in WFI for a mailbox ping), never run
  on a device; stock's core B polls through the switch. **Fix 1 (uncommitted):** `as_ping_b` writes
  A2B_CMD0 then A2B_DATA0 as stock; `b_hold` polls every few us instead of WFI; the self-test logs
  core B's st_b_state/state/cmd/hold/rel, and a failure no longer overwrites the switch's register
  lines (they show the FLAC point's). Test image `build/test-512m-wake/MINIV900.IMG` (SHA-256
  615E9505...1787). Core A: 8 GB+Programs 3128 B free (56 above the floor), 512 MB 3308. Not
  testable in the simulator (no core B). If B wakes but hangs at 448: a 512 MB-only b_div 4 (336 MHz).
- **8 GB + Programs is a dev-only build** (the user, 2026-11-30): a test of how far the player goes for
  games, later its own game-playing port. New fixes and features need not fit it; the base 8 GB and the
  512 MB builds are the targets and should match each other.
- **Programs are a beta** (the user's ask, 2026-11-26): only images built with **`PROGRAMS=1`** have
  Settings › System › Programs. Build the user's own test images with it; normal and release builds leave it out.
- Publish nothing (GitHub releases, pre-releases) without the user's yes in the chat.
- **GitHub account was hidden (2026-11-28, about 16:00):** the AlanRSV account answered 404 to the
  public; public again by 2026-11-29 ~02:00. The site's "GitHub is down" bar is removed (deployed); the
  Discord nav link stays and the beta sections link both Discord and GitHub issues. If pushes still
  don't reach Railway, deploy with its CLI: `~/.local/node/bin/railway` in WSL (signed in), from a clean
  copy (`git archive HEAD` plus the working `site/`) in `~/gilb-site-upload`, linked to project
  vivacious-optimism, service GILB: `railway up --ci`.
- **Alef's ECHOLOG (issue #3, 2026-11-29, a second 512 MB board, beta 2):** the FLAC point self-test fails
  exactly like Nya's: "core B did not finish in 320199 us", B 0.000 MHz, B code 00000000 (core B never
  ran at all). Bluetooth, USB DAC, microSD and the self-test (bar keys) were fine.
- **Fix 1 works (Nya's ECHOLOG_6, 2026-11-29):** the FLAC point self-test passed on the 512 MB board
  (A 224, B 448 MHz, st_b_state 2); 14 tracks of 24/192 played, 4 single underruns right after key
  presses. **Batch 2026-11-29 (uncommitted, sent to #bug-reports as build/test-512m-batch/MINIV900.IMG,
  SHA-256 942f9aa9...1902):** fix 1; POWER in USB DAC mode (uac_tick now does the main loop's POWER
  arming: from boot straight into DAC, every press was ignored); DAC power reads "Always charges"
  where `board_usb_switchable()` is 0 (8 GB, and the 512 MB board with strap 0, which both testers
  have); the shortcut chord only works VOL+ first (VOL- reads 0 on the ladder and hides VOL+): KEYS.md
  and the lock toast say so. Core A 512 MB: 3232 B free. The 8 GB + Programs build was 3128 B before
  this batch and probably drops under the 3072 floor now: check before the next 8 GB build.
- **Build in WSL's own disk (the user, 2026-12-01):** the Windows checkout stays the one edited and
  committed; `~/gilb-dev` is a copy that `rsync -a --delete` (excluding .git, build, archive) refreshes
  before each build (script: the session's scratchpad `devsync.sh`, args `sim 8g 512m`). Three builds
  took 78 s there against 22 min from `/mnt/c`, and timestamps are reliable (incremental builds).
- **Gradients, A + B + dithering (2026-12-01; tested on the user's 8 GB player: looks good; in v2026.12.02):** theme keys `background2` (the body, rows
  20..169, from background) and `header_bg2` (rows 0..18, from header_bg), each turning its gradient on
  (`theme_t.grad` bits; theme_file.c). `ui/frame.c` `ui_fill` draws any background or header fill as
  `display_fill_grad` (drivers/display.c `OP_GRAD`, 4x4 ordered dither in RGB565 steps,
  `display_grad_row`), so partial redraws match; `ui/spectrum.c` draws its back from the same rows.
  Older firmware skips the keys (flat). Core A: 8 GB 3912 B free (was 4316), 512 MB 3984 (was 4388);
  RAM -4 B. Simulator photos `build/grad-shots/` (Aurora test theme: Home, Folders, Now Playing,
  Lyrics, Up Next, Spectrum; Classic unchanged). GILB's Land (uncommitted): Colours › All 25 ›
  Gradients, preview, lint, `test/gradients.test.js` (61 tests). Test image build/test-8g-grad (282B9D86...0AEA).
- **Selected row styles (gradient batch C, 2026-12-01):** theme keys `sel_bg2` (the row fades
  sel_bg to it; alone it means gradient), `sel_style=flat|gradient|outline` (outline: a 1-px frame in
  sel_bg) and `sel_line` (1 px along the row's top), grad bits 2..4; `ui/frame.c` `ui_sel`, used by
  `draw_row` (every list) and the album grid's cell. +184 B (8 GB 3728 B free, 512 MB 3800), RAM -4 B.
  Simulator photos `build/grad-shots/sel_*`. GILB's Land: Colours › All 25 › Selected row (Flat /
  Gradient / Outline, the bottom colour, the highlight line), preview, lint; the colour spots skip the
  extras (they crashed on a gradient's foot colour). 62 tests. Tested on the user's 8 GB player
  (build/test-8g-rows, 7F566EDA...393A): looks good. Not in a release yet.
- **Idle screen, steps 1-3 (2026-12-01; the user's design; steps 1-2 tested on the user's 8 GB player; in v2026.12.02):** a clock face while nothing plays (paused
  counts): at start-up (also over a resumed folder: the user's choice; Folders still opens there), on waking the screen (playing: straight to
  Now Playing), and on BACK at Home; any key opens Home. Settings > Display > Idle screen (On by default,
  `idle=` in GILB.CFG). Drawn from a layout section `[idle]` (fields clock, date, battery, song; LS_IDLE,
  LF_CLOCK/DATE/BATTERY) by `ui/idle.c` in the viz overlay (`ap_idle_draw`); `ui/nav.c` `g_idle`,
  `nav_idle`, `nav_wake`; built-ins for Modern and Retro in `ui/layout_text.c`. Core A: 8 GB 3332 B free
  (was 3728, -396), 512 MB 3416; RAM -4 B. Simulator photos `build/grad-shots/i*, j*, r1*`. **Step 2 done
  in the simulator:** the bundle's photo `GILB/PHOTOS/<the current theme's name>.RGB` (320 x 170 RGB565 LE,
  SPLASH.RGB's format, faded on the PC) drawn behind it by `ui/idle.c` `photo_band` (reopened per band,
  only the band's columns); Retro's built-in [idle] has a frame instead of its panel so a photo shows.
  Core A unchanged (all in viz). Test image `build/test-8g-idle/` (HIFIEC90.IMG SHA-256 D10E290D...515C, and
  GILB/PHOTOS/Aurora.RGB for the Aurora test theme). Next: GILB's Land (Idle preview, [idle] editing,
  photo picker with crop and fade, Save writes the photo), then gallery photos.
- **Idle screen, step 4 (2026-12-01, gilbs-land 0efb591):** gallery uploads carry the bundle's photo (a JPEG,
  /data/photos/<id>.jpg, .next while a new version waits); /admin shows it; the Gallery's Idle screen, Add to
  player and Remix use it. **Next (the user's idea, 2026-12-01): a redesign of the player's whole UI, kept fast**;
  open questions sent (the look wanted, how far it goes, what feels slow); plan: mock up directions in the
  simulator with layout files first (no firmware cost), as core A has ~250 B above the floor on 8 GB.
- **UI redesign (the user's choice, 2026-12-01): Modern = "Spine", Retro = "Ghost"**, both replacing the
  current built-in layouts. Specs: the user's design-system artifact
  https://claude.ai/artifact/W798uUPfsrNapaknAsXh99 (`project/modern-specs.md`, `project/retro-specs.md`;
  reference captures and the prompt in `build/ui-reference/`). Plan: (1) memory, (2) Spine as layouts,
  (3) firmware: header height/boxes/page counter, (4) toast and Now Playing tabs, (5) Ghost, (6) GILB's Land.
  **Step 1 done (uncommitted): the icons left core A**: `tools/icons_bin.py` makes the image's `icons`
  module from `drivers/fonts/icons_data.c` (no longer in ap.mk), `drivers/text_load.c` loads it after the
  fonts and sets `g_icons` (`drivers/icons.h`; NULL: icons not drawn; the simulator and host tests link
  icon_table). Core A: 8 GB 4276 B free (was 3328), 512 MB 4368; the CJK cache ~1.5 KB smaller. Test image
  `build/test-8g-icons/` (72173A85...E524): **the user's 8 GB player, 2026-12-02: all icons fine.** (Committed 6db3cf5.)
  **Step 2 done (simulator):** the test layout `build/spine-shots/Spine.txt` (`[np]`, `[list]`, `[idle]`,
  `[lyrics]`, `[next]`, `[header]`); shots by the scratchpad's `spineshots.sh`. **Step 3 done in the
  simulator (uncommitted, 2026-12-02):** `[header]` takes `height N` (20..32, `g_hdr_h` in ui/frame.c),
  `box` lines, the title's `x=`/`ix=`/`iy=` and `count=` (the "3/17" from nav_tick, while a list
  scrolls); part icons follow their baseline. `HOLD_Y`/`LIST_Y` follow the height; `BODY_Y` stays 20 and
  nav_draw draws the header last, over the body. Lists and the album grid refit (`LIST_ROWS`, `GRID_H`).
  Toasts sit in the taller header's middle (their Spine style is step 4). Built-in Modern unchanged.
  Core A: 8 GB 3740 B free (-536), 512 MB 3832. docs/LAYOUTS.md updated. Not on a player yet.
  **Step 4 done in the simulator (uncommitted, 2026-12-02):** the title's `toast=W` (frame.c draw_overlay:
  the header becomes the toast, a cell in success/warn/danger with the icon, the words before ": " in
  t17, the rest in b13); `icon x y name=` (14 names, layout.c k_icon_names; drawn in `[np]` by lay_np and
  in screens by nav.c lay_screen_draw). Spine's view tabs are boxes and named icons in `[np]`, `[lyrics]`,
  `[next]` (from y 26: the header's cell is above them); idle strip icons the same. Core A: **8 GB 3432 B
  free (360 above the floor), 512 MB 3524**. Test image `build/test-8g-spine/HIFIEC90.IMG` (08311009...595d)
  with `Spine.txt` in GILB/LAYOUTS: **the user's 8 GB player, 2026-12-02: steps 3 and 4 all work.** (Committed 12c385f.)
  **Step 5 in the simulator (uncommitted, 2026-12-02): Ghost**, the test layout `build/ghost-shots/Ghost.txt`
  (Retro's look: `retro_layout=Ghost`; shots by the scratchpad's `ghostshots.sh`). Room first: the 8x8
  diagnostic font left core A (`display_draw_text` draws in the built-in s8 now, opaque as before;
  font8x8_data and font_glyph are the prg overlay's, for programs' glyphs): +1000 B. Then: `[header]`
  frames and `style=dots` boxes (frame.c ui_dots), the glass frame from the header; `toast=dialog`
  (frame.c toast_dialog, drawn after the header); `select style=outline`; `on=` for label/value/chev
  (the chosen row's colour); `seg=WxHxT` texts (ui/seg.h, a static copy in the lay overlay for Now
  Playing and in idle.c, viz, for the clock; nav.c's lay_screen_draw skips them); NP `bar style=steps`
  (cells); LHDR_MAX 12. Core A: **8 GB 3888 B free (816 above the floor), 512 MB 3980**. Test image
  `build/test-8g-ghost/HIFIEC90.IMG` (5761327F...723E), copied to the player with Ghost.txt and Spine.txt
  (2026-12-02). The user found the USB disk screen cut under Spine's header (Retro look + Spine): the
  built-in screen sections are parsed 6 px lower under a taller header (layout.c lay_screen, not the idle
  screen; a layout's own sections stay as written), a question's list starts at LIST_Y + 43. Spine.txt's
  rows now say `on=text`/`on=accent` (the selected name was sel_text, unreadable on LCD). Rebuilt:
  7EA73689...3ED5, copied to the player with both layouts (2026-12-02). **The user: the USB disk screen
  works now**, and Ghost looks right on the player. (Committed 00a1318.)
  **Built-ins (committed, 2026-12-02, the user's "make them built-in"; tested on the player: looks right):** `ui/layout_text.c` Modern =
  Spine, Retro = Ghost (made by the scratchpad's `mkbuiltin.py` from Spine.txt / Ghost.txt; the old
  question, slider, info, spectrum, eq and rename sections kept; Spine's lyrics and next written 6 px
  higher, since built-in screens move down by g_hdr_h - 20). `[header20]` holds the old header: a layout
  file with sections but no `[header]` gets it (layout.c parse skip bit 16; lay_screen skips 23). Core A
  unchanged (8 GB 3888, 512 MB 3980); layb 9368 of 12288 B. Simulator: `build/builtin-shots/` (modern,
  retro, modern-old). Image `build/test-8g-builtin/HIFIEC90.IMG` (0C15C133...BEDB), on the user's 8 GB player. Committed fe22308, pushed.
  **Step 6 (gilbs-land 3f80ae7, pushed, 2026-12-02): GILB's Land knows the redesign.** builtins.gen.js and the starters
  regenerated (Spine, Ghost). `src/layouts.js`: `height` (an element {kind:'height', h}), header boxes and
  frames, the title's x/ix/iy/count/toast, `seg=`, `icon name=` (in [np] too), `style=dots`, NP bar
  `steps`, select `style=outline`, `on=` for label/value/chev; previews draw them (header drawn last,
  lists under it: `listY`, `listRows`); `fullLayout` takes [header20] for a file with np/list but no header
  and moves the built-in screens down as the player does. `src/editor.js`: controls for all of them (the
  header panel: height, title place, list count, toasts, boxes and frames). `src/gallerylint.js`: `height`
  lines, [header20], the 4095-byte cap raised to 16384 (the player streams the file; docs/LAYOUTS.md
  fixed). 70 tests pass; checked in the browser (port 3004 test server, ~/gl-build): Spine and Ghost lists,
  Ghost's Now Playing, header height. Then (gilbs-land 6f5e9af): the idle photo's Zoom (1-4x), "In the theme's colours" (an option: brightness from the darker to the lighter of background and text, faded toward the background) and a link to it from the Idle screen tab; zoom out to 0.25x, the theme's background round it (24ea547; the user: works live).
  Then GILB's Land fixes (all live, the user checked): the spectrum preview draws the theme's gradient behind its bars (fdc6ea8); Colour check no longer crashed by sel_style (a word, not a colour; also the gallery, 41281c5); Colour check draws the bundle's own layout, cover and photo, 2 by 2: Lists, Now Playing, Question, Idle screen (df99008); shared uploads send that sheet as a JPEG (up to 240 KB, with the picked cover) for Approvals and the Discord posts, older PNG previews still work (6be95cb); bundles carry their Now Playing cover (own picture as a JPEG up to 48 KB, or a sample's name), shown on Approvals and drawn in the gallery, older uploads keep stripes (1733143; the user: works live). Idea not started: a circular spectrum (`style=ring`, plain spikes round a circle; no glow or particles), tight on viz overlay space.
- Never send the user's name, email or project details to outside services.
- Don't run downloaded installer scripts; for example, get-pip.py was refused. Write the tool yourself instead.
- List `F:\` before saying which files are on the player. Windows won't let Claude delete files on `F:`, so ask the user to do it.
- Keep explanations plain and short; the user asks when they want more detail.

## Build (in WSL; the repo is at `/mnt/c/Users/loy/Documents/GitHub/ReChord`)

The repo holds only today's code: `firmware/` (core A: `ap.mk` lists its sources; core B: `coreb/`;
`compat/`: the two SDK headers every core-A file force-includes), `sim/`, `tools/`, `docs/`. Everything
from the earlier stages (the QEMU harness, the Rockchip SDK and its `make release` pipeline, the boot
experiments, the first player and module system, the reverse-engineering tools) is in `archive/`, with
its history; `archive/README.md` says what each was. Plain `make` builds core A.

Build core A:

```
make cfw-ap BOARD=8g REVERSE_LISTS=1
```

Build the image to flash (`build/HIFIEC90.IMG`):

```
make cfw-img BOARD=8g REVERSE_LISTS=1 STOCK_IMG='stock/4.0.0/ECHO MINI V4.0.0/HIFIEC40.IMG'
```

No `REF_IMG` (since 2026-11-25): `tools/make_fw1.py` writes the update image's outer header itself
(`write_outer_header`, `docs/fw1-packing.md` §11); it no longer copies RECHO's.

No `FONT_IMG` (since 2026-11-25): it copied Snowsky's stock bitmap fonts (about 2.1 MB) into the image, and
nothing in the firmware reads them; an image without them was tested on the device (all text as before).
Images for others (the download site, `site/`) must leave them out. Japanese, Chinese and Korean glyphs
are `GILB/CJK.BIN` (Fusion Pixel, SIL OFL 1.1): attach it to a release as an optional file.

A beta image with Programs (the user's test images, and early betas):

```
make cfw-img BOARD=8g REVERSE_LISTS=1 PROGRAMS=1 STOCK_IMG='stock/4.0.0/ECHO MINI V4.0.0/HIFIEC40.IMG'
```

Switching `PROGRAMS` (like `BOARD` or `REVERSE_LISTS`) rebuilds every object (a stamp file in `build/cfw`).

Programs and Doom (in WSL):

```
make -C sdk APP=hello NAME=Hello        # sdk/build/HELLO.APP
make -C ports/doom                      # ports/doom/build/DOOM.APP and DOOM.BIN
make -C ports/doom/tools/music          # the Doom song renderer (a PC program)
```

Build the desktop simulator (`build/sim/rechord_sim_8g`), which runs the firmware's own UI code:

```
make sim BOARD=8g REVERSE_LISTS=1
```

Run the host tests:

```
make host-tests
```

`run_tags.sh` fails in WSL because of CRLF line endings and because `lame` isn't installed. This is a known environment issue, not a code bug.
It also stops `make host-tests` before the tests after it (display, theme, dirty rects, fs_write, power cut,
64-bit division), so run those directly, for example:

```
cc -std=c99 -Wall -Werror -Ifirmware/theme -o build/host/test_theme firmware/theme/tests/test_theme.c firmware/theme/theme.c firmware/theme/themes_builtin.c firmware/theme/theme_file.c && build/host/test_theme
cc -O2 -Wall -Werror -D__udivmoddi4=my_udivmoddi4 -o build/host/test_udiv64 firmware/libc/tests/test_udiv64.c firmware/libc/udiv64.c && build/host/test_udiv64
```

Known failures that are not code bugs (all fail the same on older commits): `firmware/drivers/tests/run_tests.sh`
has CRLF line endings (run a copy with them stripped); its `test_text` fails `text_fonts_init == 4` (the test
expects an older font count) and, in the Windows checkout only, two PPM goldens (line endings);
`tools/test_fs_write.py` is killed in WSL (out of memory).

**Pitfalls:**

- After a header change or a flag change, objects can go stale (an mtime issue in WSL). Rebuild clean with
  `rm -rf build/cfw` or `rm -rf build/sim/obj-8g`.
  - Switching LTO on or off always needs a clean build.
  - If make reports clock skew, run `wsl --shutdown` first.
- Bash heredocs halve backslashes. For code with backslashes, use the Edit tool or a Python script in the scratchpad,
  run with `MSYS_NO_PATHCONV=1 wsl -e python3 -I /mnt/c/...`.
- `/tmp` in Git Bash is not the same as `/tmp` in WSL.
- Git Bash rewrites `/mnt/...` arguments into Windows paths: run WSL tools as
  `wsl -e bash -lc '...'` (or with `MSYS_NO_PATHCONV=1`).
- WSL doesn't see the player's drive (`F:`): copy to it from Git Bash (`/f/...`).
- No Node.js on this PC or in WSL (Echo Library's tests use `~/.local/node`): to try `site/` locally, a
  small Python stand-in that serves `site/public` and the test JSON works (`site/README.md`, mocks).

**Install:**

1. With GILB running, plug in the cable and pick **USB disk**.
2. Copy `build/HIFIEC90.IMG` to the root of `F:\`.
3. The user ejects the drive, confirms on the player (it shows the SHA-256), and presses PLAY.

If GILB won't start, the player shows "USB recovery (boot ROM)". Ask the user to photograph the screen
*before* plugging in. Recovery steps are in `docs/FLASHING.md` and `docs/DEBRICK-LINUX.md`.

## Memory: the main constraint

- Core A's resident code must leave at least **3072 B free** (`AP_MIN_FREE`, lowered from 4096 on 2026-11-25,
  the user's choice, for layouts phase 2); otherwise the link fails. The 8 GB `PROGRAMS=1` build has
  **3428 B free** (2026-11-27), 356 B above the floor (RAM: 576 B free); without Programs 72 B more
  (`build/cfw/ap_size.txt` shows the numbers). `LTO=0` no longer
  fits at all (964 B over even with `AP_MIN_FREE=0`).
- New features go into **overlays**: swap-in code windows, opened through gates in `firmware/startup/ap_ovl.c`
  (`GATE`, `npx_ok()`). Files wholly in an overlay are placed by object name in `firmware/firmware_ap.ld`;
  mostly resident files tag their overlay functions `OVL_TEXT(<overlay>)` (`services/ovl.h`), so they can
  still use LTO. `NOCROSSREFS` stops resident code calling into an overlay. Room left:
  - modes window (14 KB): viz about 3.1 KB free, npx 1.2 KB (2026-12-23), lay (layouts, and `config_load`) about 3.7 KB, usbdac 6.7 KB,
    usbout 4.9 KB, dev 1 KB.
  - library phase window (12 KB): lwalk and lbuild by turns, layb (the built-in layouts' text, 7.2 KB),
    and prg (the program loader with its API: 6.3 KB, its USB serial and sound state in the overlay).
  - fonts window: about 3.6 KB, used as the CJK glyph cache.
  - lib window: 132 B; file-system window (fsw): 332 B (2026-12-23).
- LTO: the link compiles each function apart (`-flto-partition=max`) so a string shared by resident and
  overlay code stays resident, on every core (`-flto=auto`: a clean core-A build about 13 s in WSL's own
  filesystem, about 53 s on `/mnt/c`). `ap_startup.o`, `watchdog.o` and `bootguard.o` stay out of LTO (inline
  asm; the `.noinit` crash record at `0x0302FFC8`), and so do the files the linker script places by name (keep
  new overlay code on `OVL_TEXT` tags or section names, not `*file.o` patterns, or that file loses LTO).
- What fills it (2026-11-25, 9be3351): about 13 KB of strings, 7.6 KB of them log messages; the biggest
  functions are opening the next track (8.3 KB with the format readers inlined), the UI loop (7.8 KB) and the
  audio poll. Measured and not worth it: `-Oz` (same code as `-Os` here), no inlining or cloning (0 or worse).
  Done: LTO for `ap_ovl.c` (+288 B), `firmware/libc/udiv64.c` in place of libgcc's 754-byte 64-bit division
  (+596 B). Keep: the 8x8 font (`drivers/font8x8.c`: the recovery screens draw with it before the fonts load),
  the update prompt (recovery) and the clock's self-test (it runs while the clock switches). Still possible:
  shorter log messages (1 to 3 KB, less detail in `ECHOLOG.TXT`), boot-only code in an overlay (riskier).
- `docs/MEMORY_MAP.md` has the full memory layout.

## Where things are

| Area | Files |
|---|---|
| Settings file (`GILB.CFG`) | `firmware/services/config.c/.h`, `g_cfg` |
| One-time move of `RECHORD/`, `RECHORD.CFG` to `GILB/` | `firmware/services/gilb_move.c` |
| Themes: Modern built-ins Classic, Paper, Night, Contrast, Pink plus `GILB/THEMES/*.txt`; Retro's own built-ins LCD, Amber, Green LCD, Mono plus `GILB/THEMES/RETRO/*.txt` (three colours: glass, ink, highlight) | `firmware/theme/theme_store.c`, `theme.c` (two name lists, `theme_set_look`), `themes_builtin.c` (`theme_retro_derive`); `GILB.CFG` `theme=` and `retro_theme=`; Echo Library `src/themes.js` (`retroDerive`), `src/themepreview.js`, the Themes page's Modern / Retro switch in `src/main.js` |
| Look: Modern or Retro (Settings › Display › Look) | `g_cfg.look`, `theme_apply()`; Now Playing from layouts (below); year lookup in `ui/retro_tags.c` (lay overlay); header and lists from layouts (below); grid in `nav_grid_draw` |
| Fonts (blob `RCFONT2`) | `firmware/drivers/fonts/rechord_fonts.bin` and the generated `fonts_blob.c`; `drivers/text.c` (`F_PX`) |
| GILB's own pixel font PX (ASCII, curly quotes, dashes) | `tools/gilb_pixfont.py`: edit a glyph's rows, then run `blob`; `look_font()` in `ui/frame.c` picks PX in Retro |
| Japanese/Chinese/Korean glyphs | `tools/gilb_cjkfont.py` builds `GILB/CJK.BIN` (Fusion Pixel 12 px, Japanese style); `services/cjk_font.c`, cache in `drivers/text.c` |
| Layouts (docs/LAYOUTS.md): Now Playing (`[np]`), list rows (`[list]`), the header (`[header]`), questions, sliders, info pages, Lyrics, Up Next, Spectrum, the EQ editor, the name entry (`[question]`, `[slider]`, `[info]`, `[lyrics]`, `[next]`, `[spectrum]`, `[eq]`, `[rename]`) from `GILB/LAYOUTS/*.txt`, Settings › Display › Layout per Look | `ui/layout.c` (lay overlay: parser, Now Playing's drawing, also `config_load`), `ui/layout_text.c` (the built-in Modern and Retro layouts: the layb overlay, `ap_lay_builtin`), `ui/layout.h`; parsed into `g_lay`, `g_lrow`, `g_lhdr` (`ui/screens.c`) by `ap_lay_load()`; rows drawn by `draw_row` in `ui/nav.c`, the header by `hdr_pass` in `ui/frame.c` (both resident); phase 3's screens parsed one at a time as shown (`lay_screen`, into `g_lscr`) and drawn by `lay_screen_draw` in `ui/nav.c` (resident); the views' and the EQ's sections parsed before their overlay loads (`ap_npx_draw`, `ap_eq` in `startup/ap_ovl.c`); Spectrum's and the EQ's bars drawn by `ui/spectrum.c`, `ui/eq_page.c`; the USB DAC screen stays hand-drawn (`dac_draw`); `GILB.CFG` `layout=`, `retro_layout=`; Echo Library `src/layouts.js` (a test checks its built-ins against `ui/layout_text.c`) and Themes › Layouts in `src/main.js` (every screen above) |
| Simulator screenshots | `sim/README.md`: `--headless --script FILE` presses keys and saves BMPs |
| Library views (Albums grid, Years, ...) | `firmware/ui/nav.c`; index build in `lib_build.c` (index version 3) |
| Self-test (Settings › System) | `firmware/services/selftest.c` (dev overlay) |
| Screens and settings menus | `firmware/ui/screens.c` |
| Bluetooth screen and its volume (`bt_fixed=`) | `firmware/startup/ap_bt.c`; the module's driver `firmware/drivers/bt_jieli.c`; `docs/BT_DEVICE_NOTES.md` |
| Old code, tools and build targets (not built) | `archive/` (`archive/README.md`, `archive/Makefile.legacy`) |
| Feature list and device-test status | `docs/ROADMAP.md` |
| Hardware decoding results | `docs/HIFI_PLAN.md` §4.5 |
| Programs (beta): Settings › System › Programs runs `GILB/APPS/*.APP` | `firmware/services/programs.c` (the prg overlay: loader and API table), `prg_cdc.c` (USB serial), `prg_sound.c` (sound); `sdk/` (`include/gilb_app.h`, the API's source of truth; `API.md`, the reference; `README.md`; `examples/hello`, `memtest`); `docs/PROGRAMS.md` (how it works, version by version) |
| Doom (a program) | `ports/doom/`: the MG24 port's game in `source/`, `include/` (GILB changes marked `GILB:`), the board layer in `gilb/`, `doom.ld` (four memory blocks), `tools/pack.py` (DOOM.APP and DOOM.BIN), `tools/music/` (the song renderer); `ports/doom/README.md` (keys, memory, sound, music); `docs/DOOM_PLAN.md` (history and measurements) |
| PC keyboard for programs | `tools/gilb_keys.ps1` (Windows): one byte a key change over the player's USB serial port |
| Download site | `site/` on Railway (https://gilb-production.up.railway.app): the newest release, Early Beta (pre-releases tagged with "early"), 512 MB board (beta) (other pre-releases); `GITHUB_TOKEN` is set in Railway; `site/README.md` |
| Printed case | `case/` (OpenSCAD, 74a5917); the design lives in a private repo |

## State of the to-do list

**Shuffle and Repeat apart (built 2026-12-23, sent as a pull request; simulator and host test only, no player yet):** Play mode is now two settings: **Shuffle** (Off / On) and **Repeat** (Off / All / One song), usable together. They are the first two rows of Options (hold MENU on Now Playing, in Folders and elsewhere) and of Settings > Playback; Now Playing's header shows an icon for each. README, KEYS, LAYOUTS, ROADMAP and MEMORY_MAP describe it. `g_cfg.shuffle`, `g_cfg.repeat`; `play=` in GILB.TXT keeps its four words and gains `shuffle_repeat_all`, `shuffle_repeat_track` (**Echo Library does not know the two new words yet**; an older GILB ignores them).
- **No song twice before all were played:** a shuffled All songs, artist or playlist of any length is mixed as a whole (`services/play_order.h`: a keyed bijection, no table); a folder, tree, genre or year over 400 songs is mixed 400 at a time. Repeat All gives each round a new order; picking a song starts a new round. Repeat All and playlists now go on past 400 too. "Shuffle all" turns Shuffle on.
- **Over a power-off:** with Resume at power-on = Last track, `QUEUE.BIN` also keeps where the list goes on (`k_go_on` in queue.c), so the round continues; older files still load.
- **Bug fixed on the way:** changing the mode while a song played left the engine's read-ahead positions stale (Next could skip songs, a seek could replay the wrong one): `audio_map()`.
- Known limits: Play next or Add to queue into a library list of more than 400 ends its "goes on" (as before); Previous can't go back past a block's edge; the header counts on past 400 ("401 / 800").
- Room: reading a folder or tree into the queue moved to the fsw overlay (`queue_fill`, gate `ap_queue_fill`). **8 GB 3196 B free (floor 3072), RAM 232; 512 MB 3276, RAM 264**; lib 132 free, fsw 332 (was 876), npx 13124 of 14336.
- Checked: `services/tests/test_queue.c` (in run_tests.sh, about 9 s with sanitizers: folder, tree and library, 1 to 2500 songs, 0 to 3 tracks read ahead, modes changed mid-song, power-off mid-round); the simulator with the queue cut to 40 so its edges come quickly (All songs, playlist, genre, folder from the middle, a real restart), both looks, both boards. **Not checked on a player:** gapless playback across a round's edge, the pause (if any) when a big list reads its next 400, the Bluetooth shuffle/repeat button. Images: `build/test-shuffle-repeat/` (both boards, `REVERSE_LISTS=1`).

**Animated boot splash (liky070's GIF idea; committed 2026-12-10; simulator only, no test image, not in a release):** Echo Library's Boot splash card takes an animated GIF (ImageDecoder, Chromium) and saves `GILB/SPLASH.ANI` (format in `ui/np_extra.h` ANI_PATH and musicorganizer `src/splash.js`: "GANI" header, then per frame the changed box + ms + its RGB565 pixels; frames past 3 s left out) and its first frame as SPLASH.RGB too (d3aa3fe: an older GILB shows that still); saving a still picture removes SPLASH.ANI. GILB plays SPLASH.ANI once before SPLASH.RGB (`npx_splash` / `ani_play`, npx overlay 12756 of 14336), at most ANI_MS 3 s, any ADC key ends it; start-up is longer by its length. Core A code unchanged (8 GB 3088 B free), RAM -20 B. Simulator: a 2 s ball (first frame 2.16 s), a 4 s Echo Library-packed file cut at 3 s (3.16 s), a key at 0.5 s (0.51 s). Echo Library: `bun test test/rechord.test.js` 46 pass (pack/unpack test); a real GIF read in Chromium (12 frames, Fill and Fit). **Not checked:** the card with a player folder open (the in-app browser can't open folders); frame speed on a real player (eMMC reads + panel flushes).

**#feature-ideas batch (committed 2026-12-10 as 10431ec, pushed; simulator only, not in a release; 512 MB test image `build/test-512m-features/MINIV900.IMG` from `~/gilb-rel`, GILB's keys, SHA-256 1FF6AF48...B8E9, posted to Nya in #bug-reports msg 1580454094097875024. **Nya, 2026-12-10, on the 512 MB player: everything works** (headphones-out pause checked on the 3.5 mm jack only; the 4.4 mm jack and the 8 GB board not tried; no ECHOLOG sent). Next, the user's plan: the GIF boot splash, then a release, then bug fixes and occasional theme updates):** (1) **Headphones out: pause** (skafiend): `board_jack()` (drivers/board_rknanoc.c) reads RECHO 0.10.1's two jack pins (0x03055EC0: GPIO0.13 pulled up, high = plug in; GPIO2.8 low = plug in; 0 = both empty; stock names the same pins); ap_ui.c's main loop reads it every 300 ms, two alike to count, and pauses with "Headphones out: paused" when it goes 0 while playing (not on Bluetooth or USB-C earphones). Pin polarity is from the 8 GB RECHO; the 512 MB board is assumed the same. **Needs a player test on both boards.** Simulator: `jackout` / `jackin` script commands. (2) **Play next / Add to queue** (agreed 2026-12-09): the library's Options on albums, artists, genres, playlists, playlist entries and songs; `queue_insert` (services/queue.c) puts them after the playing track (not before the engine's already-taken next, `s_stream`) or at the end; a full queue drops the heard tracks first (Normal mode); adding at the end, or into a library-list queue, ends its "goes on" continuation. Nothing playing: plays instead. To fit, OVL_LIB grew 1 KiB (27 KiB, to 0x0304C400) and OVL_LPH shrank to 11 KiB (lbuild 11092, 172 B free); a program's memory still ends at 0x0304C000 (ovl_take evicts the library window, programs.c reloads it). (3) **Settings > Buttons** (Nya): "Up in lists" and "Volume up", VOL+ or VOL−, GILB.TXT `list_up=` / `volume_up=` (`vol+`/`vol-`), defaults the build's REVERSE_LISTS / SWAP_VOLUME; the key tables' KEY_LIST_* / KEY_VOL_* are now placeholders (0x40..0x43) that `nav_kmap()` (ui/nav.c) maps at lookup. Room: the one-time `adc:` log line removed (the boot trail keeps the values, BCK_ADC_DIAG), the `clock: track` and `jack:` lines shortened. Builds: 8 GB core A **3088 B free** (floor 3072), RAM 280; 512 MB 3164, RAM 316; library window 488 B free. **Held at the user's word:** volume keys skipping tracks on Now Playing (liky070; Play's hold / x2 / x3 already skip; it would need ~150-200 B resident and a choice of where the volume goes). Also still open from the list: animated GIF splash, 31-band EQ (low). The play-mode icon (skafiend) was already in Spine and Ghost.

**Past 400 tracks (skafiend's #5, committed 2026-12-09 after v2026.12.09; simulator only, not in a release, no test image):** (1) Folders: `dirlist_load` takes a skip (entries before the page), not a page number (a page the 16 KB name pool cut short lost the rest of its entries); the browser keeps a skip per level (`s_br_skip[nav_arg() & 7]`) and ends a big folder with "More files (from N)" / "Back to the first files"; a pick on a later page starts the queue from that page (`queue_from_folder(..., skip, ...)`). (2) The queue goes on: `queue_more` (services/queue.c), at the last track in Normal mode, drops the tracks before the heard one and reads the next from the folder (`fill_folder`, page s_cskip, row s_ci), the tree (`fill_tree`, its walk kept between calls) or the library list (`ap_lib_more` -> `lib_ui_more`, `P.lim`); positions count from the queue's start (`s_base`, `queue_first()`), so the engine's, Now Playing's ("401 / 450") and Up Next's stay; the Queue page shows `[queue_first(), queue_count())`; the browser reads its folder again when `g_dl_gen` moved. Not going on (until 2026-12-23, see Shuffle and Repeat above): Shuffle, Repeat all, playlists (m3u shared with the Playlists page), a queue restored from QUEUE.BIN. Room: Developer > Diagnostics' rows moved to the dev overlay, Settings > Bluetooth's rows and keys to the libtag overlay (both blank while USB-C earphones hold the modes window). Builds: 8 GB core A 3388 B free (floor 3072), RAM 292; 512 MB 3480, RAM 328; libtag 9696, dev 13948 of 14336. Simulator (`qcap.sh` card: Big/ 450 files, Tree/A+B 250 each): page 2 picks, 449 -> 450 -> page 2, All songs 400 -> 401, tree b150 -> b151, browser kept right while the queue read on. Also fixed: sim/sim_hw.c's usb_msc_run stub (const, broken since dc2dc94).

**Release v2026.12.09 (2026-12-09, the user's word; Latest on GitHub, both boards):** from **dc2dc94** (the fix batch) in `~/gilb-rel`, in `build/release-2026.12.09/` with NOTES.md and ANNOUNCEMENT.md (the #announcements draft, not posted: waits for the user). `HIFIEC90.IMG` 84C006BB...D031 (8 GB 3080 B free, RAM 368), `MINIV900.IMG` 3AF22C23...6D16 (512 MB 3172, RAM 404); CJK.BIN and RETRO.BIN unchanged. Carries Headphone EQ (247589a, 4bda32f) and GILB.TXT (585e141) plus dc2dc94: a pick while paused now plays the pick (nav_after stops first; `audio_paused()`, since `player_get_state()`'s audio_status() marks the old track heard and moved the queue back: the first try replayed the old song on the user's player); the DAC is always re-clocked once up (liky's cold power-ons played 5.7-10x fast, as fast as core B decoded, until a seek); per-drive USB eject (an eject zeroes that LUN's count, the session ends when all are ejected; no card: one LUN; skafiend's Linux eject left a busy drive dirty); EQ cost 15 + 48 a section, Headphone counted as 7; watchdog before the power-on resume; Spine layout: a wrapped title moves up 4 (no grow) and the spectrum box starts at x 36; two log lines shortened for room. **Checked in the simulator only** (the user had no player): the paused pick, the re-clock and the eject need a player. Discord: #8gb-builds 1580418213769121985, #512mb-builds 1580418231808819346 (the 2026.12.04 posts marked replaced). The download site shows it. Open from #bug-reports: theme install stopping playback (iit_aspirant, maybe the paused-pick bug), the 400-track queue cap (skafiend), the player not turning on while plugged in (known).

Everything is committed and pushed (2026-12-04). The last firmware change is **585e141** (the settings file is **GILB.TXT** in Internal's root, not GILB.CFG: Chromium browsers hide *.cfg from web pages, so Echo Library never saw GILB.CFG; `services/gilb_move.c` (viz overlay) renames GILB.CFG or RECHORD.CFG to GILB.TXT once at boot; core A unchanged. On the user's 8 GB player with `build/test-8g-settings-txt/HIFIEC90.IMG` (42786937...C5F2): settings kept, saves to GILB.TXT, and Echo Library dcb7867 saved a 10-filter TANGZU Waner S.G file that applied right after the USB disk session. Going back to an older firmware starts with default settings. The simulator's build has no header tracking: after a header change, `rm -rf build/sim` first), before it **4bda32f** (the Headphone reader publishes a GILB/EQ file to core B only once fully read: picking a file sends two EQ changes close together, and core B had designed from a half-read file, 0 or 3 of 4 filters, which then stuck; `test_eq_file` checks it), before it **247589a** (Headphone EQ, AutoEQ stage 1's firmware half: Settings › Playback › EQ › Headphone lists GILB/EQ/*.txt, at most 9, and reads the chosen AutoEq ParametricEQ file in the usbout overlay (`ui/eq_page.c`, `ap_eq(-2/-3/-4)`): up to 10 ON PK filters, gain ±12 dB, Fc 20-20000 Hz, Q 0.13-10 (1/2Q in Q30), shelves skipped with a toast; `eq=Headphone` + `eq_file=` in GILB.CFG, read again at boot and on a PC edit of GILB.CFG, which now also calls audio_eq(); core B designs from `AS->eq_file` (AS_VERSION 16); core B's sincos_h fixed to 64-bit (it overflowed above ~17.7 kHz at 44.1 kHz); host test `firmware/coreb/tests/test_eq_file.c` within 0.05 dB of RBJ; cpuclk counts Headphone as 10 sections for lack of room. Dev build: core A 8 GB **3088 B free** (16 over the floor), RAM 372; 512 MB 3180, RAM 408; core B main 1696 B free, aac 1052. Simulator (`build/headphone-eq/sheet.png`), then **the user's 8 GB player** with test image `build/test-8g-headphone-eq/HIFIEC90.IMG` (0ABE56EE...B2CB, with 4bda32f; sample files in its `EQ/`, also on F:GILB/EQ): every pick applies the whole file, the file reloads at boot, presets/Custom/Off fine. Then every stage 1 test passed on the player: 44.1/48/96/192 kHz with the 4-filter file, and a 10-filter file saved from Echo Library. Limits seen: core B's clock point is chosen when a track starts, so an EQ turned on mid-track on a 96 kHz track runs at 96 MHz and goes off after 2 s (presets too; set it before the track); a 10-filter file on 24/192 needs ~1520 cycles a frame against ~1400 and goes off (stage 3's trim would fix it). Dev build RAM 368 B free (was 372). Stage 2, native shelves, is later), before it **c092893** (resume at power-on mounts the SD card first; a cable back within 3 s after "Charge only" isn't asked again; the simulator's `cableout` script command), before it **c0be532** (Huge-font titles fall back to Large; before it 183bb37 and a0177e7, the idle screen keeps
the body gradient when header and background are one colour); the release is built from **c092893**. 8 GB
release build: core A 3236 B free (floor 3072), RAM 428 B free; 512 MB 3328 free, RAM 460. GILB's Land's last
change is **8648878** (Huge font preview); Echo Library's is **d3aa3fe** (a GIF's first frame saved as SPLASH.RGB too, for older GILBs; before it e8dec83, the Boot splash card takes an animated GIF and saves GILB/SPLASH.ANI; before it 2e1fd67, Organize can undo an earlier Organize from its downloaded change list, "Load change list…"; before it c176bb2, Organize moves an album's pictures, cover.jpg and the like, with its music on any firmware, so the old folder empties and covers are made from them; reported by Ash; before it 33231b3, scan remembers each file's tags in IndexedDB by size and modified time, so Rescan and re-opening the player read only new or changed files; before it 4805016, Headphone files refitted to 7 filters so 24/192 tracks keep the EQ, within 1.5 dB of AutoEq on 10 headphones tried; search ignores apostrophes; before it dcb7867, settings file GILB.TXT: Chromium browsers hide .cfg files from pages, so GILB.CFG was never readable; with a GILB folder but no GILB.TXT, Player settings says to update GILB; before it 5aa94f7, the Headphone EQ card lists the files in GILB/EQ with Use and Delete; deleting the one in use sets eq=Off; before it 2d51192, Q held to 0.13-10 and a warning past 9 files in GILB/EQ, matching the firmware; before it 22b994b, Headphone EQ from AutoEq, stages 0 and 1 of `build/reports/AUTOEQ_FEASIBILITY.md`: Player settings searches AutoEq, uses its 10-band result as Custom EQ, or saves its parametric result as GILB/EQ/<name>.txt with eq=Headphone and eq_file=; the firmware half of stage 1 is with the Main session; before it 0b36d53, Library health's Fix all; before it 6faf0a7, the dark redesign: black with red, green or white accents, from the Claude Design PDF; before it a599e07, easier playlist building; then a96b599, its theme and layout editors moved to
GILB's Land).

Releases on GitHub (AlanRSV/GILB): **v2026.12.09** (Latest, both boards: Headphone EQ, GILB.TXT, the dc2dc94 fix batch; `build/release-2026.12.09/`, simulator only), **v2026.12.04** (both boards: liky's fixes, resume from the SD card and a phone charger that cuts out; `build/release-2026.12.04/`, HIFIEC90.IMG 1F2257F8...281D, MINIV900.IMG 5BC18A9E...E983; checked in the simulator only, not flashed on the user's player first, at the user's word), **v2026.12.03** (both boards: Retro Cyrillic via RETRO.BIN, steadier battery percent), **v2026.12.02.2** (both boards: v2026.12.02 plus the Huge-font, cable-question and spectrum fixes), **v2026.12.02** (both boards: the new look Spine / Ghost, the idle
screen, gradients, more layout options; tested on the user's 8 GB player, the 512 MB image only in the
simulator), **v2026.12.01** (both boards; the 512 MB board out of beta) and **v2026.11.25** (the first, 8 GB
only). Every beta and early-beta pre-release is deleted (tags kept). Each release is also posted in Discord's
#8gb-builds and #512mb-builds with its files; the previous post is marked "⚠️ Replaced" with a link to the new
one. Early betas (Programs, Doom) were built by hand: `release/build.sh`'s steps with `PROGRAMS=1`, Doom
zipped as `DOOM-GILB.zip` (GitHub refuses `.APP`; no WAD, no songs: they can't be shared).

**How to release:** commit; in the WSL clone `~/gilb-rel`, `git pull --ff-only origin main`, then
`sh release/build.sh` and `BOARD=512m sh release/build.sh` (`build/release/`, `build/release-512m/`); copy
both images, `CJK.BIN`, `RETRO.BIN` (build.sh writes it) and `OFL.txt` to `build/release-<date>/` with `NOTES.md` (the previous release's,
edited: commit and SHA-256s; one line per paragraph, since GitHub keeps line breaks); check both boards in
the simulator (`make sim BOARD=8g REVERSE_LISTS=1`, `BOARD=512m`; without `REVERSE_LISTS=1` key scripts go
the wrong way); the user flashes the 8 GB one; on the user's yes, `gh release create <tag> -R AlanRSV/GILB
--target <full 40-char hash> --title "GILB <date>: both boards" --notes-file NOTES.md --latest` with the four
files (a short hash is refused), and the Discord posts on the user's word. The download site picks up the
new release by itself.

Done and confirmed on the device (2026-11-26 and 27, newest first):

- **Programs API 6, a faster core A** (0c8b748): `fast(1)` runs core A at 224 MHz while a program
  runs (`services/cpuclk.c` `cpuclk_program`: the boot gating, the eMMC record, core A's self-test).
  Doom calls it: E1M1 at 13 to 23 fps (was 3 to 13), the menus 26 to 33. Two device fixes: gating
  HCLK_IMDCT hung the 8 GB unit (found with a reset-proof trace, `g_clk_trace`; now left on), and I2S1
  had to move to the ACODEC PLL first (`docs/PROGRAMS.md`, "API version 6")
- **Doom fixes** (0c8b748): E1M2 ran out of zone (the WAD cache lends back its 28 KB share in 4
  pieces, one at a time); a fault in `R_ScaleFromGlobalAngle` (the port's signed angles read outside
  the sine table: `finesine`/`finecosine` mask the angle); a key stuck after a stall (GILB Keys
  resends the keys held 4 times a second, 0x80 = all up, Doom lets go after 1 s of silence); the 10 s
  log line now names the longest frame and where its time went. E1M1 and E1M2 played through

- **Doom music** (f63a626): each song rendered once on the PC with the port's own OPL2 synthesis
  (`ports/doom/tools/music`, `doom_music DOOM1.WAD OUTDIR`: 13 songs, 38 MB) and streamed from
  `GILB/APPS/DOOMMUS/D_*.PCM` (live OPL2 has no room on the player)
- **Programs API 5, Doom's sound effects** (e02b042): `sound_open` plays a ring the program fills
  through the audio DMA. The CS43131 plays nothing below 32 kHz (Doom upsamples 11025 Hz to 44100), and
  `usb_dwc2_init`'s `hw_on` cuts the DAC's supply (so `serial_open` brings the DAC back up)
- **Programs API 4, USB control channel** (b0dea78): a USB serial port for programs (CDC, ID 071B:3209)
  and `tools/gilb_keys.ps1`: Doom plays from a PC keyboard. Four fixes in the shared CDC driver (it never
  armed bulk OUT, among others). Programs became beta-only (`PROGRAMS=1`)
- **Doom** (25ef915, the MG24 port of Nicola Wrachien): E1M1 plays at 8 to 34 fps; core A at 96 MHz and
  1.1 ms storage requests are the limits. API 3 (`more_mem_a`) lends the fonts window and PCM ring. Also
  fixed then: a POWER tap left any program (`a_poll`'s `now | 1`)
- **Programs** (05ef36a, d16aa07): the loader, API 1 and 2 (`more_mem`: core B's RAM, where code runs
  4.8x slower); `sdk/API.md` (fe28546) is the reference
- Download site: Beta and Early Beta sections (eca5792, e871faa, 3673af0), working while GitHub refuses
  the server; the user set `GITHUB_TOKEN` in Railway (logs say "with a token")
- Theme kept after a restart; MENU on Now Playing opens the album (27fa81a, issue 2)
- Printed case (74a5917)

- Years view, hold-to-boot, self-test, themes (Pink plus theme files), the GILB rename
- full LTO (a24b054): 8 GB build went from 4908 to 6548 B free before the later features
- Japanese / Chinese / Korean text from `GILB/CJK.BIN` (9b058de)
- Retro look on every screen: lists, menus, grid, header, Now Playing and its Lyrics / Up Next / Spectrum
  views, questions, sliders, info pages, Custom EQ, Rename, USB DAC (a24b054, c2c37fc, f3f2562), and Now
  Playing's darker panel in a light rim (9764150)
- Layouts phase 1 (30eefd3; Echo Library fe358c2): Now Playing drawn from layout files, edited in Echo Library
  (drag, resize, add); Echo Library's colours from a picture (0cb2e31)
- Layouts phase 2 (2fc8d39; Echo Library 13d227a): every list's rows and the header drawn from layout files,
  edited in Echo Library; Retro's hand-written lists removed
- Layouts phase 3a (8194390; Echo Library 08911af): questions, sliders and info pages from layout files
- Layouts phase 3b (891844f; Echo Library 738be7b): Lyrics, Up Next, Spectrum, the EQ editor and the name
  entry from layout files; the built-ins moved to the layb overlay. A too-wide pixel-font line switches to
  its alt font only with `wide=alt` (Retro's questions); without it the line is cut, as before
- Core A size (9be3351): LTO for the overlay gates and a compact 64-bit division: 3448 -> 4332 B free;
  LTO builds in parallel
- Bluetooth › Volume (f121933): Player, Fixed -6 dB or Fixed 0 dB (`bt_fixed=` in `GILB.CFG`). The JieLi
  module re-digitizes the DAC's analog output and sends SBC (`docs/BT_DEVICE_NOTES.md`), so a turned-down
  DAC raised its noise; fixed holds the DAC at that level while connected (volume keys change nothing).
  No better codec is possible without replacing the module (its firmware is its own)
- Repo tidy (ddebeaf): 884 files nothing used moved to `archive/` (git mv); the Makefile from 618 to 259
  lines; today's firmware builds the same code byte for byte (the overlays' ABI hash and CRC aside).
  `docs/` sorted the same way later (32 files left; the rest in `archive/docs/`, `archive/README.md`)
- Download site `site/` (9da590d, 173aabe): one page and a dependency-free Node server showing the newest
  GitHub release's images (`HIFIEC90.IMG`, `MINIV900.IMG`) and extra files (`CJK.BIN`), for Railway (Root
  Directory `site`, `site/README.md`). Release images are built without `FONT_IMG` (Build, above)
- Second Echo Mini (8 GB, stock until then, never had GILB): the release image (173aabe, no stock fonts,
  SHA-256 DF0348749DCE5EDC54C39241B42109D6F52825A2788B17526DE69738287A9640) installed through the stock
  updater and everything worked (2026-11-25): a new user's first install is proven
- The update image's own outer header (941a0a0): `tools/make_fw1.py` `write_outer_header` writes it (brand
  "GILB", the commit as build string, version 0, a part chain with no parts); RECHO's image is no longer an
  input (`--ref`/`REF_IMG` removed) and none of its bytes are in GILB's images. Same bytes as before outside
  the header. Tested 2026-11-25: the second player put back on stock 4.0.0 (through GILB's updater), then
  the new image through the STOCK updater: all works. Field comparison: `docs/fw1-packing.md` §11
- Retro's own themes (0b51e63; Echo Library 3d1156c): Settings › Display › Theme lists the current Look's
  themes, each Look remembers its own, and Echo Library's Themes page edits both
- the self-test's audio step: 4 s a side, 2 s gap; its test feed now writes one 32-bit word a channel
  (b741491). The DAC chips' channel values stay as stock's: b741491's swap was reverted in e2cab7d (the
  earphones in that test were in backwards). `LR TEST/LR test.flac` (`build/lrtest/`) checks left/right.

The README has new Modern (Pink) and Retro screenshots and the corrected credits (RECHO's creator first).

Dropped or set aside:

- **Skipped or no change needed:** the Bluetooth reconnect edge case (never seen), Composers view, faster
  copying, crash-safe settings (already safe), key timing step 2, screen tearing.
- **Hardware decoding:** closed. The FFT output can't be read back. The FLAC block stays on.

Shipped since (in v2026.12.01 or v2026.12.02, newest first), details in the bullets near the top:

- v2026.12.02: the new look (Spine, Ghost, built in), the idle screen and its photo, gradients and row
  styles, the new layout options, the idle-screen gradient fix (a0177e7); the site's "The looks" section
- v2026.12.01: bundles stay together (rule A, 40d202e) and show in Settings › Display › Look (0477e00);
  GILB/LOOK.TXT (GILB's Land saves a bundle and the player switches to it); themes listed again after a
  USB session (F2, 2f25cd4); theme names of 24+ bytes skipped (F1, fb26613); core A cleanup items 1-5
  (40d202e, study in `build/reports/CORE_MEMORY_STUDY.md` 4.1; items 6-9 and the medium ones stay there); a
  card pulled from a slot whose pin still reads "in" is noticed (40d202e); sharp 112 x 112 covers (8d699cd);
  24/192 FLAC without stutter (the FLAC point by default); the 512 MB screen-off gap (`config_save_idle`,
  `queue_due_poll`); POWER, MENU and BACK wake the screen in USB DAC mode
- GILB's Land: every phase of `gilbs-land/docs/PLAN.md` is built and live
  (https://gilbs-land-production.up.railway.app, Railway project `gilbs-land`, a push to main deploys):
  editor, Gallery, uploads with Discord sign-in, approvals with buttons in #gallery-queue, "How to share",
  the colour check, the shared upload sheet and gallery covers. Local test server: launch config
  `gilbs-land-auth-test` (port 3004, built in `~/gl-build`); tests `npm test` in WSL with
  `~/.local/node/bin`

Still open:

- **Nya's 512 MB reports (#bug-reports, 2026-12-02, ECHOLOG_8/9), committed 183bb37, in release v2026.12.02.2; test images from it: 512 MB `build/test-512m-nya/` (6E30732F...7AAD, posted to Nya), 8 GB `build/test-8g-nya/` (A0AA670C...0A05; the user's player: DAC prompt shows, spectrum smooth):**
  (1) the cable question opened under the idle screen and the first key closed both (`ui/nav.c`: nav_push
  clears g_idle; nav_wake leaves a question, USB disk and USB DAC up; `build/cable-idle/`); (2) the spectrum
  lagged: Spine's 26 px header moved the built-in box to rows 34..139, into Now Playing's band (BAND_Y 138),
  so every frame loaded lay then viz (3-38 ms each; `ui/spectrum.c` ends the box at row 137, band redraws
  197 -> 12 in 8 s, `build/spectrum-band/`); (3) the idle photo didn't show on her player (works in both
  simulators, `build/idle-photo/`): `ui/idle.c` now logs `idle: photo <path>, <size> B` / `idle: no photo`
  when it changes; asked Nya for GILB/PHOTOS's files and sizes, her theme, PC or phone. Open: the idle
  screen's BT and volume icons only show status (any key opens Home: the user's call). 8 GB 3836 B free, RAM
  560; 512 MB 3928, RAM 596; viz 13456 of 14336.
- **Battery percent jumps on the cable (Nya's ECHOLOG_10, 512 MB, 2026-12-03: 57 % off the cable, 38 % on it), in `services/power.c` (07c4ea3, shipped in v2026.12.03; waiting on Nya to confirm):** the percent is the voltage alone, which charging lifts (+64 mV in her log) and which reads high for a while after unplugging. Now: on the cable it starts at the last percent on battery and only rises (reading minus CHG_MV 100; 100 when full), for SETTLE_MS 60 s after unplugging it keeps that number, and each cable change logs `bat: <mV> on the cable/on battery, shows <pct>`. The simulator stubs power.c, so it was checked with a host test (scratchpad `battest.c`, `#include "services/power.c"` with stubs). Builds: 8 GB 3584 B free, RAM 552; 512 MB 3676, RAM 588. Test image `build/test-512m-battery/MINIV900.IMG` (111F5877...D858) posted to Nya in #bug-reports (msg 1578067754106355767, 2026-12-03); waiting on her log.
- **Retro letters file (Cyrillic in Retro; 96667c3, shipped in v2026.12.03, works on the user's player):** the built-in PX has no room, so `tools/gilb_pixfont.py` draws Russian and Ukrainian (78 glyphs, Retro's style; `ext OUT.bin` writes them, `build/RETRO.BIN`, 3960 B) and the player reads them one at a time from `GILB/RETRO.BIN` like CJK.BIN (`services/cjk_font.c`: two sources; same "GCJK1" format with 40-byte records, 16 rows). `drivers/text.c`: ext glyphs up to 16 rows, cache keyed by code + bit 31 for PX, PX asks from U+00A0; `text_has_all(&font_px)` counts RETRO.BIN's, so such rows stay in PX. Without the file: as before (the row in the regular font, CJK.BIN's letters). Simulator: `build/retro-cyrillic/` (compare.png, scroll/9.png). Builds with power.c's fix too: 8 GB 3376 B free (floor 3072), RAM 436; 512 MB 3468, RAM 468. Shipping (the user, 2026-12-03: with releases, like CJK.BIN): `release/build.sh` writes `RETRO.BIN` beside CJK.BIN (in SHA256SUMS.txt); README and the download page (site/public/index.html) say to copy it to `GILB/RETRO.BIN`; attach it with the other files from the next release on. Open: more alphabets (Greek, accented Latin: add glyphs and EXT_RANGES; RETRO_RANGES 4).
- **512 MB board, the new look on a real player:** only checked in the simulator; waiting on testers
  (#512mb-builds post asks them).
- **Layout picker:** while a bundle's own layout is shown, Settings › Display › Layout still marks the
  setting's layout (rule A's leftover).
- **USB DAC screen:** the only screen still hand-drawn (its overlay holds the window, and it needs covers and
  badges the resident drawer lacks). Resident code has about 800 B above the floor: anything sizeable must
  go into an overlay or replace resident code.
- **Doom (beta only, set aside):** E1M2 runs at 7 to 12 fps (most frame time is drawing; WAD reads take 2 to
  4 s of every 10): fewer storage requests or pre-built level packs (the user's "compiling levels like
  shaders") would help; E1M6 may not fit the level cache (Doom stops with a message); save games untested.
- **Programs (beta only):** the player's own menus from the PC keyboard (only programs get it); the 512 MB
  board with Programs never built or tested.
- **Second Echo Mini (optional):** on GILB (941a0a0's image) since 2026-11-25; run its self-test, copy
  `GILB/CJK.BIN` to it, update it to the current release.
- **Host tests:** `test_text.c:512` (the fonts blob count) fails on clean HEAD; the tag tests need `lame` in
  WSL; this checkout's `run_tags.sh` has CRLF ends (run host tests in a WSL clone).

Notes kept: `docs/` was sorted 2026-11-25 (32 files kept; 435 in `archive/docs/`, listed in
`archive/README.md`). Their "USB DAC plays 24/44.1 as 48" (512 MB tester) was the host's choice; "less bass
than stock": stock writes the same DAC registers as GILB.

The list is now driven by the user's own ideas (their to-do memory has the history). Ask what they want next.

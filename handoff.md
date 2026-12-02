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
- **Release v2026.12.01, both boards (the user, 2026-12-01; prepared, not published yet):** the 512 MB board is
  out of beta; one release with `HIFIEC90.IMG` (SHA-256 FE16C956...2F722) and `MINIV900.IMG` (B6A6D013...4329),
  `CJK.BIN`, `OFL.txt`, built clean from 0bfe80d in a WSL clone (`~/gilb-rel`; 8 GB 4316 B free, 512 MB 4388),
  copied with the notes to `build/release-2026.12.01/`. 8 GB as Latest; the early beta (v2026.11.27-early-2) and
  the 512 MB beta 2 pre-releases removed (tags kept). The download site shows both boards from the release
  and one "Beta" section for any pre-release (site/public); README updated.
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
- **Base 8 GB test image with every current fix (2026-11-30, not released):** a fresh clone of 3ddfcaa in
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
- **Gradients, A + B + dithering (2026-12-01; tested on the user's 8 GB player: looks good; not in a release yet):** theme keys `background2` (the body, rows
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
- **Idle screen, steps 1-3 (2026-12-01; the user's design; steps 1-2 tested on the user's 8 GB player, not in a release):** a clock face while nothing plays (paused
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
  - modes window (14 KB): viz about 3.1 KB free, npx about 2.1 KB, lay (layouts, and `config_load`) about 3.7 KB, usbdac 6.7 KB,
    usbout 4.9 KB, dev 1 KB.
  - library phase window (12 KB): lwalk and lbuild by turns, layb (the built-in layouts' text, 7.2 KB),
    and prg (the program loader with its API: 6.3 KB, its USB serial and sound state in the overlay).
  - fonts window: about 3.6 KB, used as the CJK glyph cache.
  - lib window: about 630 B.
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

Everything is committed and pushed. The last change is **0c8b748** (Programs API 6 and the Doom
fixes, 2026-11-27), also the last firmware change; Echo Library's is **27dcbc2** (fits phone screens; Chrome on Android can open folders, untested), before it **d4f98ee** (playlist CSVs with a "Song" column and
m:ss lengths, in its importer and the Nicotine+ plugin; the plugin copy in `%APPDATA%\nicotine\plugins` is updated). That build: core A 3356 B free (floor 3072), RAM 564 B free, the prg overlay 8224 of 12288 B;
`DOOM.APP` 112664 B (113540 of 114688 B memory).

Releases on GitHub (AlanRSV/GILB), since 2026-11-28 three: **v2026.11.25** (Latest, 8 GB); pre-releases
**v2026.11.28-512m-beta2** (the 512 MB board, from 1d0567f, `REVERSE_LISTS=1 SWAP_VOLUME=1`: the
screen-off gap fix, sharp covers, the FLAC point by default for 24/192, POWER wakes in USB DAC mode;
`MINIV900.IMG` SHA-256 8990CC1A5C3509A4F197FF611A7899F148623E06D47270824FA11D7A3D57FFDF, built clean into
`build/release-512m/`; its notes describe the keys and say the 24/192 fix awaits the tester's confirmation)
and the one below. The user had the older ones removed (2026-11-28): the releases v2026.11.26-512m-beta,
v2026.11.26-early, v2026.11.27-early and v2026.11.28-512m-beta are deleted, their tags kept. Issues #2 and
#3 have a comment pointing to beta 2. Doom is zipped as `DOOM-GILB.zip` (GitHub refuses `.APP` files; no WAD and no songs, which can't
be shared). **v2026.11.27-early-2** (2026-11-27, from a039128): Programs
API 6, Doom at 224 MHz and its fixes (`HIFIEC90.IMG` SHA-256
2AC936DEB0EFB67005E562C61192A5D2DB70F31C46B3C89DF5D81F3ED6D00BBD). Early betas are built by hand:
`release/build.sh`'s steps with `PROGRAMS=1` into `build/release-early/`, Doom zipped with PowerShell's
`Compress-Archive` (WSL has no `zip`), the notes edited from the previous early beta's. The site lists
the early betas newest first.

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

Still open:

- **Test the base 8 GB image on a player (the user: "hold it for now", 2026-11-30):**
  `build/test-8g-fixes/HIFIEC90.IMG` (every current fix; details in the 8 GB bullet near the top). On the
  user's 8 GB player check what the simulator can't: 24/192 FLAC plays without stutter, POWER wakes the
  screen in USB DAC mode, the player starts normally (the storage chip's start-up). Then it can replace the
  8 GB beta on GitHub, Discord (#8gb-builds) and the site, with the user's go.

- **Next firmware batch, item 1: bundles stay together (the user's rule A, 2026-11-30), committed 40d202e, not in an image yet:**
  `ui/layout.c` (lay overlay): a theme with a layout file of its own name (GILB/LAYOUTS/<theme>.txt, as GILB's
  Land saves a bundle) brings that layout, whatever the Layout setting; the setting is the layout of the
  themes without one. `lay_open(look)` tries the theme's name, then the setting's; `lay_load`'s key hashes
  both names; `lay_screen` makes the same choice (no RAM: no stored name). Core A unchanged (8 GB 3100 B
  free, 512 MB 3164; RAM unchanged); the lay overlay 10852 -> 10936 B. 8 GB simulator (`build/bundle-rule-a/`,
  photos sent): layout=Other + Classic -> Other; theme Dusk (a bundle) -> Dusk's layout; theme Plum (no
  layout file) -> Other; the Theme picker previews Dusk and picking it keeps `layout=Other` in GILB.CFG
  while showing Dusk's; BACK out of the picker -> Classic + Other. Not yet: the Layout picker still marks
  the setting's layout while a bundle's is shown. Host tests: theme and dirty-rect tests pass;
  `test_text.c:512` (the fonts blob count) fails on clean HEAD too, and the tag tests need `lame` in WSL;
  this checkout's `run_tags.sh` has CRLF ends (run host tests in a WSL clone).

- **Next firmware batch: bundles in Settings › Display › Look (agreed 2026-11-30, mockup sent), committed 0477e00,
  not in an image yet:** `ui/screens.c` kind `S_LOOK`: Look opens a list: Modern, Retro, then each theme of either
  Look with a same-named layout file (`look_list`: `lay_list()`'s names against `theme_name_look`, up to
  LAY_FILES; entry = look << 7 | theme index). Scrolling previews (`look_pick`, from the themes as they
  were, so a preview changes nothing else), PLAY saves, BACK restores look and both themes. Picking
  Modern/Retro while that Look's bundle is on goes to its first theme. `g_lay_own` (set in `ui/layout.c`
  lay_open, rule A) makes the Look and Layout rows show the bundle's name. No section header and no
  Modern/Retro tags (the list is just names). Cost: resident code 532 B (8 GB 5232 -> 4664 free with the
  Layout-row fix; 512 MB 4736), RAM 12 B (8 GB 624 free). 8 GB simulator photos in `build/bundle-look/`
  (Modern bundle Dusk, Retro bundle Glow, theme Plum without a layout, layout Other): list, previews,
  Dusk picked (Look/Theme/Layout: Dusk; Now Playing in Dusk's layout; GILB.CFG `theme=Dusk`,
  `layout=Other` kept), previewing Glow then picking Dusk leaves `retro_theme` alone, BACK restores, Dusk
  then Modern -> Classic + Other.

- **GILB's Land (theme gallery):** the plan is `gilbs-land/docs/PLAN.md`. **Phase 2 done 2026-12-01** (after the
  user's player test): Echo Library's theme and layout editors, their modules, tests and its copy of the plan
  are gone; its Themes page and start button link to GILB's Land; the GILB download site has a "Make it
  yours" section linking both; README, docs/LAYOUTS.md point to GILB's Land. Done since: phase 3's gaps,
  F1, F2, phase 6 (through GILB/LOOK.TXT).
  **Phase 4 (the Gallery) done and live 2026-12-01 (gilbs-land a158772).** **Phase 5 (uploads) pushed
  2026-12-01 (gilbs-land e322a3e):** tested end to end against a stand-in Discord (launch config
  `gilbs-land-auth-test`, port 3004, built in `~/gl-build`: Vite stalls on /mnt/c); not yet tried with real
  Discord on the live site. The Discord app needs the redirect `<site>/auth/discord/callback`. **The user
  tested phase 5 live 2026-12-01: works.** **Phase 7 (How to share, `#how-to-share`) pushed 2026-12-01
  (gilbs-land e15e14d).** **Phase 5b (Approve / Reject buttons in #gallery-queue) pushed 2026-12-01
  (gilbs-land 65e6ef2):** off until Railway has DISCORD_BOT_TOKEN, DISCORD_PUBLIC_KEY and
  DISCORD_QUEUE_CHANNEL_ID, the bot is in GILB Testers with access to #gallery-queue, and the app's
  Interactions Endpoint URL is `<site>/discord/interactions`. **Set up and tested by the user 2026-12-01:
  works.** The bot is a second Discord app (id 1577403456401055744: its token, public key and endpoint);
  sign-in stays on the first (1577377957763223602). Every phase is built and live. Next steps, in order: (1) (done),
  filters, search, a detail view, Remix, Download, Add to player; (2) phase 5, uploads: Discord sign-in,
  the cap, the approval page, #gallery-queue and #theme-gallery (the user makes both channels and the
  "Theme maker" role, and pastes the webhook URLs and ids into Railway); (3) phase 7, the "How to share"
  page; (4) phase 5b (optional), Approve/Reject buttons in Discord. **Phase 1 done and live 2026-11-30** (gilbs-land 523a65b, local
  folder `C:\Users\loy\Documents\GitHub\gilbs-land`, 38 tests, `npm test` in WSL with ~/.local/node/bin):
  https://gilbs-land-production.up.railway.app (Railway project `gilbs-land`, service id
  812bf596-7b39-4e8c-8338-a4aa82d69428). The service follows the repo's main branch (connected
  2026-11-30): a push deploys. The user (2026-11-30): phase 2 (removing Echo Library's theme code) waits
  until a bundle saved from GILB's Land has been tried on a player. **Done 2026-12-01: the user saved a bundle from GILB's Land to the 8 GB player (image 6F63A815, LOOK.TXT) and it worked: phase 2 may start.** **Phase 3 (the bundle editor) built and live 2026-11-30 (gilbs-land
  bc1e758)**; see gilbs-land docs/PLAN.md "Progress". Launch config `gilbs-land` (port 3002).
  Settled: its own site and repo; the theme and layout editors move
  out of Echo Library; CC0; Discord sign-in, GILB Testers members only, 2 uploads each unless the
  "Theme maker" role; each upload is a bundle (theme + layout, edited together, saved as separate
  files); the user approves every upload; a webhook posts approved ones to #theme-gallery; starters
  are the built-in themes. Firmware items: F1 the 23-byte theme name bug (viz overlay), F2 rescan
  themes after USB so install can select the theme (30-50 B of core A).

- **Next firmware batch, item 2: core A cleanup items 1-5 (the user's pick, 2026-11-30), committed 40d202e,
  not in an image yet** (study: `build/reports/CORE_MEMORY_STUDY.md` 4.1): (1) `-Wl,--sort-section=alignment` in
  `firmware/ap.mk`; (2) FW_CODE LENGTH 0x27900 (ends at the fonts window, 0x03077900, unchanged);
  (3) `ppm()` in `services/cpuclk.c` with unsigned math (`__aeabi_ldivmod` gone); (4) the USB DAC page
  (`dac_*`, `pg_dac`) in the usbdac overlay: resident code compares with `g_dac_page` (nav.h), set by
  `usb_dac_session` around the page (RAM +4 B); (5) `k_psteps` without names (they are a comment table in
  `drivers/clock_rknanoc.c`); the logs give the step's number, CRU offset and mask
  (`clock_periph_step_reg`). Core A free, before -> after: base 8 GB 3100 -> **5368** (RAM 508 -> 640),
  512 MB 3164 -> **5436** (RAM 540 -> 672), 8 GB + Programs -> 5296; usbdac 7644 -> 8656 of 14336.
  8 GB simulator: Now Playing and the Theme picker draw byte for byte as before (only the clock differs),
  playback, POWER screen off/on, the SD card fix; service host tests pass (applied in ~/gilb-8g).
  **On the player:** a USB DAC session (its screen, keys, volume, leaving it), a normal start (items 1, 2),
  the FLAC point's first play (item 5's log line). Items 6-9 and the medium ones stay in the report.
- **Next firmware fix batch, item 3: a card pulled from a slot whose pin still reads "in" (Nya, #bug-reports
  2026-11-30, ECHOLOG_7.TXT), committed 40d202e, not in an image yet:** the card stayed mounted, the library kept its songs,
  Refresh failed (`lib: SD indexing stopped: the walk failed (I/O)` x7). Now `sdcard_tick` asks a mounted
  card for its status every 2 s (`sd_alive()`, CMD13, `drivers/emmc_rknanoc.c`; the simulator's answers
  while its image is open); two silences in a row: "sd: the card stopped answering (pulled)", then the
  usual removal. Simulator (`--cd-stuck`, sdin / sdout / sdin): removed 1.4 s after the pull, the library
  back on Internal, the card found again when put back. +136 B resident (8 GB 5232 free, 512 MB 5304), +4 B
  RAM. Her second "bug" (the card found without a refresh) is the SD fix working as meant.
- **Next firmware batch, item 4: F1, the 24-byte theme name (GILB's Land phase 0, 2026-11-30), committed fb26613,
  not in an image yet:** `theme/theme_store.c` `found()` skips a theme file whose name (without .txt) is 24 bytes or
  more, as `ui/layout.c` does for layouts; before, it was listed cut to 23 and failed to load (the picker
  kept the previous theme's colours). Also `theme/theme_file.c`'s header example: comments on their own
  line (a comment after a value was always refused). The viz overlay only: core A unchanged (8 GB 4664,
  512 MB 4736 free). 8 GB simulator (`build/f1-theme-names/`, before and after on the same image): a 23- and
  a 24-character file; before, both listed and the 24 one did not load; now only the 23 one, and it loads.
  Host theme test passes.
- **Next firmware batch, item 5: F2, themes listed again after a USB session (GILB's Land phase 6,
  2026-11-30), committed 2f25cd4:** `startup/ap_ui.c` `usb_session`: after a session that wrote, both theme
  lists are read again (`theme_relist()`, `theme/theme.c`) before GILB.CFG is read again, and the themes in
  use are found again by name; GILB.CFG's first line is now `# GILB settings 2: key=value` (config.c), the
  marker GILB's Land reads (`cfgSelectsThemes`) before it sets `theme=` for a theme file it just copied.
  +192 B resident (8 GB 4472 free). Simulator: new script command `usbdisk CMD` (sim_hw.c / sim_main.c: a
  cable in; the next USB disk session runs CMD on the images, then ejects); with F2 a theme copied in the
  session and named in GILB.CFG is on right after it, with F2 off the player stays on Classic.
  **8 GB image with the whole batch (rule A, Look list, cleanup 1-5, pulled card, F1, F2):**
  `build/HIFIEC90.IMG`, SHA-256 2D1705FF...AA76, copied to the user's 8 GB player (F:\HIFIEC90.IMG) on
  2026-11-30 for the user's GILB's Land test (built in this checkout, not a clean clone).
- **Next firmware batch, item 6: GILB/LOOK.TXT (2026-12-01), committed with this note, not in a release yet
  (pushed on the user's word):** the user's test: GILB's Land could not save GILB.CFG,
  Chrome's File System Access refuses that name ("Name is not allowed") and hides it from listings, so the
  site saw no F2 marker either. Now the site writes GILB/LOOK.TXT (look=, theme=/retro_theme=,
  layout=/retro_layout=, an empty layout= is Built-in; gilbs-land 7070823, live) and the firmware, after a
  USB disk session that wrote, once the theme lists and GILB.CFG are read again, applies it
  (`config_look_file`, lay overlay, only those keys; `apply_text` shared with `config_load`), deletes it,
  applies the theme and saves GILB.CFG (`startup/ap_ui.c`, gate `ap_config_look`). +156 B resident (8 GB
  4316 free, 512 MB 4388). Simulator (`usbdisk`): the player ends on the bundle, LOOK.TXT gone, GILB.CFG
  saved with theme= and layout=. 8 GB image `build/HIFIEC90.IMG` SHA-256 6F63A815...E131 copied to the
  user's player (F:) 2026-12-01. The F2 GILB.CFG marker stays (harmless; nothing reads it now).
- **512 MB tester (issue 2 follow-up, 2026-11-27):** a gap in the music on screen-off. The first guess
  (core A dropping to 48 MHz) was wrong: the tester's second log shows the underrun at "queue: saved", before
  the clock change, also with A kept at 96. Cause: `ap_screen(0)` saved GILB.CFG and QUEUE.BIN at once
  (0.15-0.55 s of storage), starving 24-bit tracks' 64 KiB input ring. **Fixed and committed** in
  `firmware/startup/ap_ui.c`: while playing, both wait for the pause (`config_save_idle`, `queue_due_poll`);
  the power.c clock change was reverted. Image `build/test-512m/MINIV900.IMG` (SHA-256 7D268E59...0CD, 3464 B
  free); the tester confirmed the blip is gone (2026-11-28). Still open: 24/192 FLAC underruns every few
  seconds on the 512 MB board without any screen-off (123 in 2 min in their 2026-11-28 log): the card read
  can't keep up with a 64 KiB ring. Their "less bass than stock": stock 512 MB and 8 GB write the same DAC
  registers as GILB (no change needed).
- **Sharp covers (2026-11-28; GILB 8d699cd, Echo Library 233135a; not on Railway's check yet):** Now Playing reads `cover112.rgb` (112 x 112, 25,088 B)
  row by row from the file as the screen is drawn (`ui/layout.c` cover_band; no RAM buffer), else the
  56 x 56 `cover56.rgb` at 2x. `ui/screens.c` keeps the 56 one in RAM (the grid, the no-overlay fallback) and
  only the 112 one's ref (`g_np_cover_hi`, `g_np.cover` bit 1). Retro's 84 px cover uses the 112 one too.
  `tools/make_covers.py` and Echo Library (`covers.js` COVER_FILES, `coverart.js` writeCovers; a folder
  without cover112.rgb counts as missing) write both. `sim/sim_hw.c` got a `programs_run` stub (the sim
  didn't link since Programs). Simulator captures in `build/cover-shots/`. Images: 512 MB
  `build/test-512m-covers/MINIV900.IMG` (`REVERSE_LISTS=0`, SHA-256 3D1CDE3A...56ED, 3356 B free); 8 GB with Programs
  `build/HIFIEC90.IMG` (29892DD5...D86B, **3176 B free**, 104 above the floor, -180 B). Not run on a player yet.
  Their "USB DAC plays 24/44.1 as 48": the host picked 48 kHz (GILB offers 44.1 to 192); a host setting.

- **Doom:** E1M2 runs at 7 to 12 fps (most frame time is drawing; WAD reads take 2 to 4 s of every 10):
  fewer storage requests or pre-built level packs (the user asked about "compiling levels like
  shaders") would help; E1M6 may not fit the level cache (Doom stops with a message), save games
  untested.
- **Programs:** the player's own menus from the PC keyboard (only programs get it); the 512 MB board with
  Programs never built or tested.

- **Layouts:** done but for the USB DAC screen, which stays hand-drawn (its overlay holds the window, and
  it needs covers and badges the resident drawer lacks). Resident code has 920 B above the floor:
  anything sizeable must still go into an overlay or replace resident code.

- **First public release** (the user's current goal). Done: no stock fonts in the image (173aabe), our own
  header (941a0a0), a clean first install through the stock updater (second player). Prepared
  2026-11-25 (b0c21ea):
  1. Boards: **8 GB only** (`HIFIEC90.IMG`); the README and notes say 512 MB is untested and not released.
  2. Licenses: `THIRD_PARTY.md` (every decoder and font, its license and license file);
     `release/OFL.txt` (Fusion Pixel's header + SIL OFL 1.1, shipped beside `CJK.BIN`). Fusion Pixel's
     header is from its repo's `LICENSE-OFL` (no Reserved Font Name).
  3. README: 8 GB releases, a Download pointer (GitHub Releases, `site/`), the QEMU suite described as
     ReChord's and unpublished (GILB tests with host tests, the simulator and the players), CJK.BIN,
     Retro's themes, layouts, known limits, `THIRD_PARTY.md`.
  4. `release/build.sh` (run in WSL from the repo root: `sh release/build.sh`) does a clean 8 GB build
     with `REVERSE_LISTS=1` and no `FONT_IMG`, and puts `HIFIEC90.IMG`, `CJK.BIN` (from `build/CJK.BIN`),
     `OFL.txt` and `SHA256SUMS.txt` in `build/release/`. The image's header carries the commit's short hash, so
     **rebuild after the release commit** and put that commit and the SHA-256s into `release/NOTES.md`
     (the draft notes: `COMMIT`, `SHA_IMG`, `SHA_CJK` placeholders). A trial build on 45a8a0f plus these
     uncommitted docs: 3992 B free; CJK.BIN's SHA-256 94AF030E060984F7582B92C83755B86653BD5E3B4EB378267D610455C83105E6
     (it doesn't change between builds).
  5. **Done 2026-11-25.** Committed b0c21ea, rebuilt (`HIFIEC90.IMG` SHA-256
     C8B53D6E8C3FBAE934182206962AAE3120643E7B812468B0A3812039E5DF17DF), flashed ("All works"), published
     as GitHub release **v2026.11.25** (tag on b0c21ea; `HIFIEC90.IMG`, `CJK.BIN`, `OFL.txt`; GitHub's
     digests match), and the user deployed `site/` on Railway: https://gilb-production.up.railway.app
     (checked: shows the release, its SHA-256 and the extra files). Release notes must not be
     hard-wrapped: GitHub keeps each line break (`release/NOTES.md` has one line per paragraph).
  - Next releases: commit, `sh release/build.sh` in WSL, fill `release/NOTES.md`'s placeholders into
    `build/release/NOTES.md`, the user flashes it, then a new release with `gh release create <tag> --target <commit>
    --title ... --notes-file build/release/NOTES.md build/release/{HIFIEC90.IMG,CJK.BIN,OFL.txt}` (the GitHub
    CLI is installed and signed in since 2026-11-25; in Git Bash it may need
    `PATH="$PATH:/c/Program Files/GitHub CLI"`). Publishing needs the user's yes.

- **Second Echo Mini:** on GILB (941a0a0's image) since 2026-11-25; optional: run its self-test, copy
  `GILB/CJK.BIN` to it.

- **docs/:** sorted 2026-11-25: 32 files kept (those the README, this file or the code cite); 435 moved to
  `archive/docs/` (the stock decompile, RE plans, SDK-era status), listed in `archive/README.md`.

The list is now driven by the user's own ideas (their to-do memory has the history). Ask what they want next.

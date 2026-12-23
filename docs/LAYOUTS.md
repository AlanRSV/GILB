# Layouts: screens described by files

A layout says where each part of a screen goes, how big it is, its font, colour and alignment.
The player draws the screen from it; GILB's Land's editor makes them (drag, resize, add), together with a theme of the same name (a bundle: the theme brings its layout).
Colours are the theme's: a layout names colour roles (`text`, `accent`, ...), never colours, so one
layout works with every theme.

Started 2026-11-24 (the user's idea, after the EchoPod theme maker). Three phases; each is a build
tested on the player.

| Phase | Screens | State |
|---|---|---|
| 1 | Now Playing (its cover view) | done 2026-11-25, tested on the device |
| 2 | the header, and the list rows (every list: Home, Library, Folders, Settings, options, pickers) | done 2026-11-25, tested on the device |
| 3a | questions, sliders, info pages | done 2026-11-25, tested on the device |
| 3b | Lyrics, Up Next, Spectrum, the EQ editor, the name entry | built 2026-11-25, on test |
| – | the USB DAC screen: stays hand-drawn (below) | |

## Where layouts come from

- Each Look (Settings › Display › Look) has a **Layout** setting: `Built-in`, or a file from
  `GILB/LAYOUTS/<name>.txt` on the internal storage. Modern and Retro remember theirs apart
  (`layout=` and `retro_layout=` in `GILB.TXT`).
- `Built-in` is the Look's own layout, written in this same format (`ui/layout_text.c`): Spine for
  Modern, Ghost for Retro (since the redesign, 2026-12-02).
- A file names only the screens it changes (`[np]`, `[list]`, `[header]`, `[question]`, `[slider]`,
  `[info]`, `[lyrics]`, `[next]`, `[spectrum]`, `[eq]`, `[rename]`, `[idle]`); the others stay the Look's
  built-in. A file with sections of its own but no `[header]` gets the header from before the redesign
  (the built-ins' `[header20]`: 20 px, no boxes), so files written for it keep their geometry. The
  built-in screens but idle are written for a 20 px header and move down under a taller one.
- Settings › Display › Refresh themes reads the layout folder again too.

## The file

Plain text, one element a line, `#` starts a comment. Sections name the screen. Numbers are pixels on
the 320 x 170 panel (x to the right, y down). The player reads a file a line at a time, up to
`LAY_MAX` elements a screen; a line it does not understand is skipped (a typo costs that line only).

```
# Retro's Now Playing, as built in
[np]
box   3 22 314 145 color=panel
text  8 37 160 field=queue font=px
cover 8 42 84 tint=1 noart=solid
text  102 58 210 field=title font=px
text  102 80 210 field=artist font=px
...
```

Each line: the kind, then its place, then `key=value` options.

| Kind | Place | Options |
|---|---|---|
| `text x y w` | `y` is the **baseline** | `field=`, `font=`, `align=l\|c\|r`, `color=`, `wrap=1\|2` (lines), `up=` / `grow=` (when it wraps: its first line goes up `up` px and every later `flow=1` element down `grow`), `flow=1`, `seg=WxHxT` (seven-segment digits W x H px, stroke T, `y` their bottom: `:` and `-` too, a space ends them and the rest, "PM", is s8 beside their top; every place's unlit segments in `track=`, `surface` by default, `track=` the same as `color=` for none; Now Playing's times and the idle clock) |
| `cover x y size` | a square | `tint=1` (in the theme's two colours, as Retro), `noart=hue\|solid` (no picture: the album's colour block, or a block of `color=`), `pause=1` (the paused mark on its corner) |
| `box x y w h` | | `color=` (filled), `style=dots` (every other pixel: a dotted rule) |
| `frame x y w h` | | `color=` (1 px outline) |
| `bar x y w h` | | `kind=progress\|volume`, `style=line\|outline\|steps` (line: a track and its fill with a head; outline: a frame with the fill inside; steps: cells of 6 px, 2 apart, unlit in `track=`, `surface` by default), `color=` (fill), `track=` |
| `badge x y` | `x=-1`: after the badge before it | `field=codec\|format`, `style=fill\|outline`, `hires=1` (the hi-res colour when it is) |

Text fields: `title`, `artist`, `album`, `year`, `queue` ("3 of 12"), `elapsed`, `remaining` ("-2:31"),
`total`, `kbps` ("99 kbps vbr"), `facts` ("1411 KBPS · 41.6 MB"), `next` ("NEXT  SONG"), `codec`,
`format` ("24/96"), or `text="..."` for words of your own.

Fonts: `px` (GILB's pixel font; a line it lacks uses `t17` from 18 px up, else `b13`), `s8`, `b13`,
`m13`, `t17`, `d28`.

Colour roles: the theme's `text`, `text_dim`, `text_off`, `accent`, `on_accent`, `background`,
`surface`, `divider`, `sel_bg`, `sel_text`, `bar_fill`, `bar_track`, `badge_bg`, `badge_text`, `hires`,
`danger`, `success`, `warn`, and `panel` (Retro's Now Playing panel: 14 % from the background to the
text).

## Now Playing (phase 1)

- The layout draws the whole body, y 20..169 (the header above it is `[header]`'s).
- The band at y 138 and below is shared: while the volume or the seek band shows (a VOL press, a held
  skip), they replace the layout's elements there, as before.
- Each second the player redraws only the layout's `elapsed`, `remaining` and `total` texts and its
  progress bars; a pause redraws its covers' pause marks; a new track, all of it.
- Lyrics, Up Next and Spectrum (BACK) are not layouts yet (phase 3).

## List rows (phase 2): `[list]`

Every list (Home, Library, Folders, Settings, options, pickers) draws each row from these elements.
Places are from the row's top-left; `row N` sets the row's height (18..42 px; the list shows as many
rows as fit in its 147 px from y 21, up to 8).

```
# Modern's rows, as built in
[list]
row 21
select 0 0 316 21 color=sel_bg
mark 6 5 numx=2 numw=18 numy=15 numfont=s8
value 24 15 286 font=b13 color=value gap=8
label 24 15 286 font=b13 bold=m13
chev 304 5 take=10
scroll 316
```

| Kind | Place | What it is | Options |
|---|---|---|---|
| `select x y w h` | | the chosen row's highlight | `color=`, `style=outline` (a 1 px frame) |
| `mark x y` | its icon's top-left | the row's icon, the playing speaker, a radio or check mark, or a track's number | `numx=` / `numw=` / `numy=` / `numfont=` (the number's box and baseline), `icons=0` (no section icons), `color=`, `on=` (a mark that is on) |
| `label x y w` | baseline | the row's name | `font=`, `bold=` (the font of a bold row), `after=` (its indent after a mark), `color=`, `on=` (on the chosen row; `sel_text` by default; `value` and `chev` take it too) |
| `value x y w` | baseline | the words on the right (a count, an artist, a time, a setting) | `font=`, `gap=` (room kept before it), `max=` (its widest), `color=` |
| `chev x y` | | the arrow of a row that opens something | `take=` (room it takes from the row's right), `style=text` (a ">" in `font=`), `color=` |
| `scroll x` | | the scroll bar at x | `style=line\|outline` |
| `box`, `frame` | | as in `[np]`, on every row | |

The colour role `value` is the theme's colour for a row's value. The chosen row's words use `sel_text`.

## The header (phase 2): `[header]`

The header (y 0..19) has parts packed from the right edge in their lines' order, then the title in
what is left. A part's line has no place, only its gap and its look.

```
# Modern's header, as built in
[header]
part battery
part percent font=s8 y=13 gap=3
part clock font=s8 y=13 gap=8
part volume font=b13 y=14 gap=8 color=text
part output gap=13
part lock gap=15 color=warn
part play font=b13 y=14 gap=8
title font=m13 y=14
```

Parts: `battery` (its icon), `percent`, `clock`, `volume`, `output` (the speaker, Bluetooth or USB
icon), `lock`, `play` (the play mark and the elapsed time, outside Now Playing). Leave a line out to
hide that part.

| Option | |
|---|---|
| `gap=` | the room before it (to its right) |
| `font=`, `y=` (baseline), `color=` | its words |
| `alt=` | the font for letters `px` lacks |
| `on=` (title) | its icon's colour |
| `np=volume` (title) | Now Playing's title is the play mark and the volume ("-12dB"), as Retro |
| `x=`, `ix=`, `iy=` (title) | the title's left edge, and its icon's top-left (without `x=`: the icon at 5,4, the title at 22) |
| `count=` (title) | a list's place ("3/17", s8, `text_dim`) 6 px after the title at that baseline, while the list scrolls |
| `toast=W` (title) | toasts take the whole header: a cell W px wide in the toast's colour (`success`, `warn` or `danger`) with its icon at `ix`,`iy` in `on_accent`, the words before ": " in the title's font and that colour at `x`, the rest in b13 `text` after them |

A part's icon follows its baseline: the battery at `y` − 9, the other icons at `y` − 10 (y=14: as before).

`height N` (20..32) makes the header taller. The header is drawn over the body's top rows, so the body's
elements start under it; the list rows start a row under the header, and as many fit as before in what
is left. `box x y w h color=` lines paint the header's own cells and rules (over its background and
the hold line, under its parts and title). Spine's header, for example:

```
[header]
height 26
box 0 0 320 25 color=background
box 0 0 26 26 color=surface
part battery y=19
part percent font=s8 y=18 gap=3
part clock font=s8 y=18 gap=8
part volume font=b13 y=19 gap=8 color=text
part output y=19 gap=13
part lock y=19 gap=15 color=warn
part play font=b13 y=19 gap=8
title font=t17 x=34 y=19 ix=7 iy=7 on=accent count=19
```

At most 12 lines a header (boxes, frames, parts and the title). Boxes may be `style=dots`; a `frame 0 0 320
170` is a frame round every screen but the idle one (Ghost's glass), since the header is drawn over the
body. `toast=dialog` (title) shows toasts as a box over the body instead (Ghost): a double frame, a strip
naming the tone (DONE, WARNING, ERROR), the icon, the words before ": " and the rest under them.

## Questions, sliders, info pages (phase 3a): `[question]`, `[slider]`, `[info]`

These use `text`, `box`, `frame` and `bar` as `[np]` does (no covers, badges or `text="..."`), plus
`icon x y` (the question's icon). `icon x y name=N color=` draws icon N instead, here and in `[np]`:
`note`, `letter`, `queue`, `spectrum`, `clock`, `bt`, `speaker`, `headphones`, `pause`, `play`, `usb`,
`moon`, `library`, `home` (Spine's view tabs and its idle strip). A text in the pixel font gives way to its `alt=` font when the pixel
font lacks a letter; with `wide=alt`, also when the line is too wide (Retro's questions). Without it a
line too wide is cut, in its own font.

| Section | Text fields | Bar | Notes |
|---|---|---|---|
| `[question]` (Restore defaults, the power menu, the cable question, deleting a playlist) | `line1`, `line2` | | Drawn in y 20..62; the choices under it are list rows. `icon`: the question's icon in its colour (warning or accent) |
| `[slider]` (Brightness, Screen off after, ...) | `label`, `value` ("5 / 8"), `min`, `max`, `note` (the long hint), `restore` ("CANCEL restores 8 / 8") | `kind=level`: the value from lowest to highest; `style=line\|outline\|steps` (steps: a box a step), `ticks=1` | |
| `[info]` (About, track info, storage) | `label`, `value` | | `row N`: the pitch between its 8 lines; place the first line, the rest follow |

The colour role `tone` is the screen's own colour: a warning question's warning colour (its text colour
when the question is ordinary), and an info line's value colour (the warning colour when it is off).

```
# Modern's slider, as built in
[slider]
text 16 44 288 field=label font=b13 color=text_dim
text 0 84 320 field=value font=d28 align=c
bar 16 100 288 8 kind=level ticks=1
text 16 124 40 field=min font=s8 color=text_dim
text 200 124 104 field=max font=s8 align=r color=text_dim
text 16 150 288 field=note font=b13 color=text_dim
```

## Now Playing's views, the EQ editor, the name entry (phase 3b)

`[lyrics]`, `[next]`, `[spectrum]`, `[eq]` and `[rename]` take the same elements as phase 3a's, plus:

- **Words of your own** (`text="..."`, up to 48 bytes a screen) and `caps=1` (in capitals).
- **`at=`**: which one a text shows: a lyric line from the line now (`0` now, `-1` before, `1`, `2`
  after), a song to come (`0` the next), a letter of the name entry from the chosen one.
- **Two lines** (`wrap=2`): its first line rises `up=` px, the second is `pitch=` px below (0: the
  font's), and the texts with `flow=1` move down `grow=` px. A box with `stretch=1` grows the same; a
  box with a `field=` (and `at=`) is drawn only while that text has words (Retro's lyric highlight).
- Texts below the band (y 138) are not drawn on Now Playing's views.

| Section | Text fields | Its own bar |
|---|---|---|
| `[lyrics]` | `song` (title · artist), `lyric` (`at=`), `nolyrics` (the message when the song has none) | |
| `[next]` | `title`, `artist`, `album`, `audio` ("FLAC  24/96"), `mode` (Shuffle, Repeat or both), `upnext` (`at=`), `upnum` (its number), `endqueue` (the message) | |
| `[spectrum]` | `title`, `artist`, `album` | `bar x y w h kind=spectrum`: 24 bars (one every w / 24 px); `style=steps` (LCD segments), `color=` bars, `track=` peaks, `off=` unlit segments, `back=` its background |
| `[eq]` | `band` ("1k Hz   +3 dB") | `bar x y w h kind=eq`: ten bands (one every w / 10 px, 0 dB at its middle, 12 dB half its height); `style=steps` (6 segments of 2 dB), `labels=` the labels' baseline (170: none) in `font=`, `color=` fill / lit, `track=` track / unlit |
| `[rename]` | `entry` (the name so far and its cursor), `letter` (`at=`), `hint` | |

In the pixel font a few words change for letters it lacks: `song` has " - ", a lyric's instrumental gap
is "...", `nolyrics` is "No lyrics".

These views share the overlay window with the layout reader: Now Playing and the EQ editor have their
section read before their own code loads (`startup/ap_ovl.c` `ap_npx_draw`, `ap_eq`). While USB-C
earphones hold the window the EQ editor draws Modern's built-in (`k_leq` in `ui/nav.c`).

**The USB DAC screen** stays hand-drawn: it shows while the USB DAC's code holds the window, so its
section could not be read then, and it is drawn from Now Playing's cover and badges, which the shared
drawer does not have (main memory has no room for them).

## The idle screen: `[idle]`

The clock face shown while nothing plays (at start-up, when the screen wakes, on BACK from Home; any key
opens Home; Settings › Display › Idle screen turns it off). Its section is a screen section like the
others (text, box, frame, bar, icon), drawn over the **whole screen** (no header), y from the top:

| field | shows |
| --- | --- |
| `clock` | the time, as the header's (12- or 24-hour) |
| `date` | "Tuesday 2 December" |
| `battery` | the battery's percent ("87%"); a `bar kind=level` shows the level, 0 to 100 |
| `song` | the last song this session, "title · artist" (empty before one has played) |
| `title`, `artist` | the same song's, apart |

The `icon` is a note while there is a last song. Behind it all: the theme's background (its gradient too),
or the bundle's photo, `GILB/PHOTOS/<the theme's name>.RGB`: 320 x 170 RGB565 little-endian, rows top down,
no header (the boot splash's format), already faded; GILB's Land makes it. `ui/idle.c` (the viz overlay)
draws it, the photo read from the file as each band is drawn.

## On the player

- The parser, Now Playing's drawing and the built-in layouts are their own overlay, `lay`
  (`startup/ap_ovl.c`, `firmware_ap.ld`), which also reads `GILB.TXT`. It parses once the Look or its
  layout changes. When it cannot be had (USB-C earphones hold the window), Now Playing draws Modern's
  hand-made screen, and lists and the header keep the layout parsed last.
- The parsed layout (`lay_el_t`, 16 bytes an element: `g_lay`, `g_lrow`, `g_lhdr`) and the redraw
  rectangles live in main memory, so the second's redraw never loads the overlay.
- The built-in layouts' text is its own overlay, `layb` (`ui/layout_text.c`), in the library job's phase
  window: the lay overlay reads it while parsing. The library's job reloads its phase at its next step.
- Phase 3's screens are parsed one at a time, as each is shown, into `g_lscr` (16 elements), and drawn
  by main memory's `lay_screen_draw` (`ui/nav.c`), which replaced their hand-drawn Modern and Retro code.
  When the overlay cannot be had and `g_lscr` holds another screen, Modern's built-in is drawn.
- Lists and the header are drawn by main memory's code (`ui/nav.c`, `ui/frame.c`) from the parsed
  elements; that replaced Retro's hand-written lists. To fit, the main-memory reserve went from 4 KiB
  to 3 KiB (2026-11-25, the user's choice).

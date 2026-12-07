# Input configuration (native port)

The native port turns game-controller, touch, mouse and keyboard input into the mouse/keyboard
events the original 1.13 engine already understands. Two user-editable config files control it,
both resolved in the profile/game directory (the directory the game runs from, same place as
`Ja2.ini`; case-insensitive, D-022):

- `Ja2.ini` — the `[Native]` section selects which input device *classes* are active.
- `controls.ini` — the controller button/stick mapping, per controller GUID.

Implementation: `src/platform/pad.cpp` / `pad.h` (BACKLOG I-1..I-3, D-033/D-034).

## `[Native] input=` (device classes, I-3 / D-033)

Add to `Ja2.ini`:

```
[Native]
input=pad,touch,mouse,keyboard
```

`input=` is a comma- (or space-) separated list of the device classes the game should initialise
and process. Recognised classes: `pad`, `touch`, `mouse`, `keyboard`. When the key is absent, **all**
classes are enabled (the default). Only the listed classes are initialised and their real events
processed; events from an unlisted class are dropped in the SDL pump. `pad` additionally gates
`SDL_INIT_GAMECONTROLLER` and the `controls.ini` load below.

The installer (**H-5**) writes this setting after you pick your input devices. To edit an installed
profile, choose **Input Devices** from its desktop launcher's action menu or run
`ja2-native-port --input-settings`. Update older installations to get the new desktop action.
The selection takes effect at the next game start.
Use `ja2-native-port --input-settings --show` to read the selection or pass a comma-separated list,
such as `ja2-native-port --input-settings pad,touch`, to set it directly.

Example values:

- handheld with a built-in pad and touchscreen: `input=pad,touch`
- desktop: `input=mouse,keyboard` (or omit the key entirely)

## `controls.ini` (controller mapping, I-2 / D-034)

`controls.ini` is an INI file with one section per controller plus an optional shared `[default]`
section. Section headers are either the literal `[default]` or a controller's SDL GUID (32 hex
digits, as printed on connect: `[ja2n] pad: connected <name> (GUID <guid> ...)`; matched
case-insensitively):

```
; controls.ini
[default]
base.a=key:F2

[030000005e0400008e02000014010000]
base.a=mouse:left
rb.y=key:D
```

### Load order (at pad init and on every controller connect)

For a connected controller the live map is built by layering, later layers overriding earlier ones:

1. the **built-in default** map (the Claw scheme, `default_map_text()`),
2. the `[default]` section (if present),
3. the controller's own `[<GUID>]` section (if present).

A controller with no matching section therefore falls back to `[default]`, and if that is also
absent, to the built-in defaults. Bad lines are reported on stderr and skipped; the rest of the
file still loads.

### Mapping line format

```
<layer>.<input>=<binding>
```

- `layer`: `base` or `rb` (the hold-right-shoulder layer).
- `input`: an SDL game-controller button name — `a b x y back guide start leftstick rightstick
  leftshoulder rightshoulder dpup dpdown dpleft dpright` — or `lefttrigger` / `righttrigger`.
- `binding`: one of
  - `mouse:left` / `mouse:right`
  - `key:[Alt+|Ctrl+|Shift+]<SDL key name>` (e.g. `key:Ctrl+S`, `key:Escape`)
  - `hold:Shift|Ctrl|Alt` (held down while the button is held)
  - `wheel:up` / `wheel:down`
  - `layer:rb` (activate the RB layer while held)
  - `coop:handover` (pass co-op control to the next player; bound by default to `base.guide` and `rb.start`)
  - `none` (unbound)

Sticks are fixed: left stick = arrow keys, right stick = pointer (slower while RB is held).

### In-game mapper

Choose **Controller Mapping** from the installed desktop launcher's action menu,
or run `ja2-native-port --pad-mapper`. Both open the Pad view for that installation.

The same view is available under **Options → Pad**. Use the D-pad or arrow keys to
select an input and cycle its binding. LB and RB select the base and RB layers
(keyboard L toggles between them).
Back or Tab cycles connected controller GUIDs. K captures a keyboard binding, including
held modifiers.

- **X or S** saves the draft to the selected GUID and applies it to controllers with that GUID.
- **Start or R** reloads that GUID from disk and discards its draft.
- **Y or D** loads the built-in defaults into the draft. Save to apply them.
- **B, Esc or Close** returns to Options and discards unsaved edits.

Saving rewrites the selected GUID section and preserves the other sections and all comments,
including comments inside the rewritten section. The save writes, flushes and closes a
`controls.ini.tmp` sibling before renaming it over the existing file. If writing fails, the
mapper keeps the draft and displays an error.

Each connected controller keeps its own live map (loaded for its GUID), so two controllers with
different sections do not interfere.

The on-disk format is exactly the text produced by `format_map()` and parsed by `parse_map()`
(round-tripped in `tests/unit/pad_map_test.cpp`), so a `controls.ini` section can also be written or
inspected by hand. A saved section lists **every** input of both layers; an input left unbound is
written as `<layer>.<input>=none` so that an explicit unbinding survives a reload (otherwise the
built-in/`[default]` binding for that input would be re-seeded over it). A written section is
therefore authoritative for its controller.

# HUD terrain resolver

`ja2_hud_terrain_current(false, 0, 0, 0)` returns the tactical theme for the loaded sector. In strategy, call `ja2_hud_terrain_current(true, x, y, depth)` with the selected sector. Coordinates are 1–16 and depth is 0–3. The strategic view outside the loaded sector uses known surface terrain or an already visited underground sector. Its weather stays unknown. The engine adapter does not invoke `GetMapFileName`, which consumes the alternate-map flag, or open files while resolving the current theme.

The result gives the renderer a landscape, an optional landmark, and an optional style token. Without the style token, use the actual HUD resources. The light kind distinguishes outdoor daylight from a sheltered map's ambient light. The 0–255 night mix interpolates the engine's usual day and night levels. Weather is an independent layer, hidden in caves and basements. The engine's lightning setting gates the thunder variant. The resolver does not render flashes.

## Mod rules

Mount `Interface/HudTerrain/Themes.txt` in the campaign's normal VFS layers. The winning file is read once after VFS startup. An invalid manifest is rejected as a whole with a line diagnostic. The game continues with the built-in rules and terrain fallback.

```text
# An example for a hypothetical custom campaign
style my-campaign steel
sector my-campaign A9_a.DAT tropics sam surface
sector my-campaign A9_b1.DAT cellar shelter sheltered
tileset my-campaign 55 industry power-plant auto
```

- `style <campaign-id> <style>` applies independently of the sector.
- `sector <campaign-id> <map-basename> <landscape> <landmark-or-dash> <exposure>` matches the exact effective filename, ignoring ASCII case. The filename includes any level or alternate/meanwhile suffix. Base and alternate maps are distinct.
- `tileset <campaign-id> <numeric-id> <landscape> <landmark-or-dash> <exposure>` matches the effective tileset in that campaign.
- Exposure accepts `auto`, `surface`, `sheltered`, and `cave`. Engine cave and basement flags and an underground level take precedence over a surface hint.
- Theme tokens are lowercase ASCII letters, digits and hyphens. Map basenames follow the engine coordinate convention. Duplicate keys, extra fields, and nonnumeric tileset IDs are rejected.

Rules resolve in the order exact map, campaign tileset, trusted stock tileset, strategic terrain or known shelter, then neutral. The numbered mappings apply to the stock JA2 v1.13 and stock Tracona UB campaign IDs within their engine namespaces. Across UB campaigns, the game also recognizes the three stock snow tilesets when both the slot and the loaded name match. Generic and placeholder IDs fall back. Total conversions and new campaigns can install their own mappings for reused slots.

The `airfield` landscape has its own pairs for airport and runway scenes. The `military` landscape covers bases, depots, guarded positions and SAM sites. Both retain their specific landmark token for layouts that show secondary artwork.

Tracona Classic and Expanded use the loaded map for their snow and town backgrounds. Their surface labels for H7–H10, I9 and Varrez use Tracona names when the effective sector-name XML supplies the inherited Arulco entries. The crash site and the guard post receive their descriptive names after exploration. Custom campaign files and individual entries in localized XML can supply their own names. Localized files may omit fields and sectors to inherit the base labels. The name changes do not modify sector attributes or underground Lua names.

Surface clinics and prisons use `clinic` and `prison`. Below ground the appropriate landscape is `prison-dungeon`, `cave` or `cellar`. For sheltered pairs the base sprite and its `-night` sprite represent higher and lower local ambient light. The engine's above-ground forecast has no effect on a covered map. An accessible map with unidentified terrain uses the `neutral` landscape and its known weather and light. Inaccessible sectors use the neutral base art.

## Effective map inventory

```sh
cmake --build build --target ja2n-terrain-inventory
cd /path/to/installed/game
/path/to/build/ja2n-terrain-inventory tc-night-ops ja2 vfs_config.ja2n-tc-night-ops.ini > night-ops.tsv
```

Use the launcher's prepared VFS config and select the `ja2` or `ub` engine namespace. The tool uses the engine's VFS for loose and archive maps and reports the winning profile, effective file name and map-header fields. A profile named `layerN` maps to the `[LOC_layerN]` section of the prepared config. The report retains custom file names and invalid headers as separate statuses. It checks the serialized header and minimum tile-block length.

The inventory runs without a save or live simulation. Its landscape columns use the available manifest, numbered stock mappings, and underground depth. Matching the stock UB snow names requires the loaded tileset in-game. The raw headers can guide map-level overrides. Verify the active HUD assets and campaign state with rendered examples.

## Native scenery assets

Place optional scenery under `Interface/HudTerrain` in the active VFS layers. The filename selects its independent role, token and side.

```text
landscape-forest-left.sti
landscape-forest-right.sti
landmark-hospital-right.sti
```

These backgrounds use the native opaque, uncompressed 16-bit RGB565 STCI format. The launcher mounts the optional shared `Data-HudScenery` directory below campaign art. VFS priority applies to each file. Initialization indexes the headers of up to 4,096 pictures sized up to 512×512. A scene change loads the selected landscape, its optional landmark and their available day, night and rain pairs. At most sixteen decoded images occupy 8 MiB. Changes in lighting, weather and the controls reuse those images. A missing or unreadable image leaves another valid lighting version or the ordinary panel available. The C blitter reads only decoded pixels.

The strategy upper panels follow the selected active I.M.P., another living I.M.P., or the selected available mercenary in that order. The built-in scenery tokens are `strategy-hq`, `strategy-tent`, `strategy-town`, `strategy-cave` and `strategy-bunker`. The last token is used at surface-to-air sites. The empty roster uses headquarters. Campaign manifests can replace any strategic scene and specify their actual insertion:

```text
strategy-start campaign-id parachute
strategy-post campaign-id town occupied-town-planning-room
strategy-post campaign-id parachute worn-transport-ramp
strategy-sector campaign-id H7.dat tent winter-command-tent
```

Supported insertion types are `helicopter`, `helicopter-crash`, `parachute`, `plane` and `ground`. An explicit start rule applies only during the initial inbound phase. Without a rule, JA2 uses a helicopter and Unfinished Business uses its active landing or crash option, with a ground theme when both are disabled. The named art tokens refer to paired `landscape` assets. A `strategy-sector` rule overrides its campaign-wide post art when the actor's current coordinates, depth and post kind match. It accepts `tent`, `town`, `cave` and `bunker`. Use a base sector filename such as `H7.dat` or `H7_b1.dat`. The tactical resolver continues to use the effective map filename, with alternate suffixes when present.

Numbered scenic pairs use tokens ending in `-v01` through `-v99`. The sector and game day choose a complete pair. Weather and lighting select from the same pair using suffixes `-night`, `-rain` or `-rain-night`. Both sides of a lighting variant must exist before it is used. Missing versions use the available artwork with the normal lighting and outdoor weather treatment.

Call `ja2_hud_art_draw` with `ja2_hud_art_current()`, the resolved theme, the role, the side, and a valid rectangle in a native RGB565 surface. The source covers the rectangle with nearest-neighbor sampling and centered cropping. Draw the landmark only when the layout has a separate scenery rectangle for it. Keep native controls, material, borders and font drawing in their own areas. The actual light level blends paired day and night art or applies the cool night palette where an authored variant is missing. Outdoor rain uses the paired rain art when available and a sparse static rain pattern on the fallback. Thunder applies a steady tint. Caves and basements use map ambient light and ignore outdoor weather.

The checked-in region lists crop only the scenery of the approved original concept sheets. Their frames, button wells and text are excluded. Generate native files into a fresh mod-asset folder.

```sh
cmake --build build --target ja2n-hud-art-sti
mkdir -p scenery/Interface/HudTerrain
build/ja2n-hud-art-sti scenery/Interface/HudTerrain \
  /path/to/JA2-Themen-Natur.png tools/hud-art/nature.tsv \
  /path/to/JA2-Themen-Orte.png tools/hud-art/places.tsv
```

Each region row is `role side token x y width height` in source PNG pixels. Modders can supply their own PNG and region list. The installer does not need the PNG sources during play. The included lists yield two native scenery views for each of the 18 concept families and selected motifs. They do not assign custom campaigns or variants to those families.

For ten terrain pairs, put the left images in rows 1 and 3 of a five-column by four-row PNG atlas and their matching right images directly below. Use the same cell layout for each weather and lighting version. The converter exports centered 128×192 scenery and uses the same numbered token for each corresponding cell.

```sh
build/ja2n-hud-art-sti --terrain-grid scenery/Interface/HudTerrain tropics \
  day tropics.png night tropics-night.png \
  rain tropics-rain.png rain-night tropics-rain-night.png
```

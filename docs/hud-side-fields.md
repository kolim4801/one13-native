# Optional 4:3 side fields

Set `side_fields = 1` in the `[Native]` section of `Ja2.ini`, or start the engine with `JA2N_SIDE_FIELDS=1`. The environment override also accepts `0`. The default keeps the classic presentation. Keep an internal 4:3 resolution and disable Stretch Fill. A new enabled window opens wider when the display has room; resize or use fullscreen as usual. Side fields appear in loaded tactics and the ordinary strategic map when there is enough spare width. Narrow windows, non-4:3 game buffers and the game's menus keep the ordinary display area.

The game presents the same original 4:3 frame. In a 1280×720 drawable, it occupies 960×720 and each side field occupies 160×720. The SDL and direct GL paths share the layout in drawable pixels, independently of window coordinates and Retina scaling. xBR, CRT, integer scaling and the existing cursor apply to the center game frame according to their normal settings. Scenery sits in separate RGB565 textures and samples the actual tactical or strategic panel material. Mount the external native art described in [HUD terrain resolver](hud-terrain.md) to add landscapes and landmarks.

The right field shows the native tactical log where it fits. Its filters select All, Combat, Strategy or Urgent. The bottom buttons step backward or forward through matching messages or jump to Latest. The log uses the loaded campaign's popup texture, frames and buttons, and the active bitmap font. Mouse and touch presses that start on the side field stay there through release. Dragging out of a side button cancels it. A game-origin press retains its native release when dragged across the boundary. Center coordinates, controller movement and save handling use the original game space.

## Adapter hooks

`ja2_side_fields_frame` supplies two cached RGB565 views to the presenters. `Ja2SideLayout` exposes the drawable rectangles and `ja2_side_at_window` / `ja2_side_at_normalized` classify center, left, right and outside with local coordinates. `ja2_side_fields_pointer` dispatches input using the last presented side field. The widescreen controls use their normal layout.

A scripted `JA2N_SCREENSHOT` run saves the existing logical framebuffer. The opt-in SDL path also saves a sibling ending in `-out.bmp` with the full drawable. Direct GL continues to save its corresponding `-gl.bmp`.

The scripted input harness accepts `window-click:x,y` in window units and `touch-tap:x,y` with normalized coordinates. The existing `click:x,y` remains in game coordinates.

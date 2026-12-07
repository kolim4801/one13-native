# Custom I.M.P. merc faces (v6.1)

40 custom animated I.M.P. portraits (`20 Male + 20 Female`, including `#220` Michael) for Jagged Alliance 2 1.13 / Arulco Revisited, with talking and blink animation, woodland / urban / desert camo, and moonlit painted BigFace backgrounds.

| PortraitId | uiIndex | faces |
|---|---|---|
| 220–239 | 20–39 | male (20) |
| 240–254 | 40–54 | female (15) |
| 195–199 | 55–59 | female (5) |

## Contents
The folder layout matches `Data-1.13/IMPFaces`, so it can be copied straight in (`280` `.sti` files total):

- `IMPFaces/<id>.sti` — 48×43 talking face, 8 subimages: 0 rest, 1 half blink, 2 eyes closed, 3 squint/angry, 4 surprised, 5–7 mouth
- `IMPFaces/BigFaces/<id>.sti` — 106×122 moonlit portrait (I.M.P. picker / laptop)
- `IMPFaces/65Face/<id>.sti` — 31×27 (map, autoresolve, placement)
- `IMPFaces/33Face/<id>.sti` — 15×14
- `IMPFaces/WOODCAMO|URBANCAMO|DESERTCAMO/<id>.sti` — camo talking faces, same 8-subimage layout
- `IMPPortraits_snippet.xml` — 40 entries merged into `TableData/IMPPortraits.xml`
- `IMPPortraits_base.xml` — classic portrait entries (`200–219`) the installer keeps alongside this snippet (`60` selectable portraits total)

# Legal notes (copyright, licences, trademarks)

> **This is not legal advice.** It is a research summary written for the project owner on
> 2026-10-30, extended on 2026-11-16 (§1.6, §5.1 #15–#16, §5.3: language packs, German community
> patches, adult content — H-12 / D-040h). Get a quick review by a lawyer (IP/software) before the
> public launch. Open questions are marked **[Q#, the project maintainer]**.

## 1. Summary

1. The JA2 engine source is **not open source**. It was released in 2004 by Strategy First Inc.
   under the *SFI Source Code License Agreement* (SFI-SCLA): **non-commercial use only**; derivative
   works must ship with a **verbatim copy** of the licence, carry **change notices with dates**, and
   may not be relicensed under broader terms. JA2 v1.13 and this port are derivative works, so the whole
   game code of this project is SFI-SCLA. Publishing the port on GitHub is OK under these terms
   if nothing is ever sold, paid-for, or bundled with a commercial product.
2. The upstream `1dot13/source` repository has **no LICENSE file** and no licence in its README.
   We add the verbatim SFI-SCLA ourselves.
3. The upstream tree contains **proprietary third-party files** (RAD Smacker/Bink/Miles, FMOD,
   Microsoft DirectX headers and sample code, Intel VTune, RakNet binaries) and **GPL code**
   (Console). These must not be in the public repo, **including its git history**:
   177 files, listed in `docs/purge-list.txt`. The original import commit `2ae263f` contained all of them;
   the history was filtered (DECISIONS D-008, import is now `5a3452d`) and verified clean (D-039).
4. **"Jagged Alliance" is a registered trademark** (US reg. 3417546, record owner THQ Nordic AB, Karlstad).
   Don't use it as the project name, logo or icon. Mentioning it as a factual compatibility
   statement ("requires your own copy of Jagged Alliance 2") is normal nominative use.
5. **Base game data is never shipped.** It always comes from the user's own copy and is verified by hash.
   Mods may be installed together with the port only as far as each licence allows (§5.1). No mod has
   a licence or permission so far, so for now every mod is user-supplied or, after the project maintainer's OK, fetched from its official source.
6. **Language packs, German community patches, adult content (D-040h, 2026-11-16).** The GOG "JA2 Classic"
   language packs (DE/FR/PL/RU) and retail German audio are **proprietary and user-owned**: the repo carries
   **hashes-only manifests** (`manifests/lang/*.sha256`), never data. The community German patches
   (Zyankali, GOG/Steam 1.12.1, CompiWare) have **unclear redistribution licences** → user-supplied with
   hash check only (§5.1 #15–#16, §5.3). The uncensored German brothel content is an **adult-content
   opt-in that defaults OFF** with an age/consent note and is data-only (§5.3).

## 2. The JA2 source licence (SFI-SCLA)

**History.** Sir-Tech Canada developed JA2 (1999). Strategy First announced on 25 Feb 2004 that
"SFI has decided to include the source code for JA2 in the Wildfire box"
(IGN, https://web.archive.org/web/20240808125358/https:/www.ign.com/articles/2004/02/25/jagged-alliance-2-source-code-to-be-bundled-with-wildfire).
The JA2 v1.13 mod was built on that release by the community at The Bear's Pit forum
(https://thepit.ja-galaxy-forum.com) in SVN. The 1dot13/source README says: "Original development was done
through SVN, this however ended abruptly in 2022, to keep the development going the step to Github
has been made." The GitHub repo was created 2022-10-06 (GitHub API). The GitHub API reports
`license: null`, and no repo in the 1dot13 organisation declares a licence.

**Licence text.** The original Wildfire CD text is not online at an official URL. The commonly used verbatim copy is
https://github.com/ja2-stracciatella/ja2-stracciatella/blob/master/SFI%20Source%20Code%20license%20agreement.txt
(identical copy: https://github.com/dariusk/ja2/blob/master/SFI%20Source%20Code%20license%20agreement.txt).
Key terms, quoted exactly:

- Grant: "You may use this Software for any non-commercial purpose, subject to the conditions of this
  License. Non-commercial purposes include, but are not limited to, teaching, research, public demos
  and your own experimentation."
- No commercial use: "You may not use or distribute this Software, or any works that derive from it,
  in any form for commercial purposes. Commercial purposes include, but are not limited to, running a
  business, licensing, renting, or selling the Software, distributing the Software for use with any
  commercial products, or any other activity which purpose is to procure a profit or gain to you or others."
- Modification allowed: "This Software includes source code or data, and you may modify such portions
  of the Software and distribute the modified Software for non-commercial purposes".
- No copyright grant for your own creations: "This Licensing Agreement does not grant you a license
  to any of Strategy First's copyrights or patents for anything you might create using any of the
  information included in the Software."
- Clause 1: "That you will not remove any copyright or other notices from the Software."
- Clause 2: binary parts must not be modified, reverse engineered or decompiled.
- Clause 3: "if you distribute the Software or any derivative works of the Software, you will distribute
  them using a verbatim copy of this License, and you will not grant any rights to the Software or
  derivative works that are broader than those provided by this Licensing Agreement. For example, you
  may not distribute any modifications of the Software under terms that would permit commercial use,
  or under terms that require the Software or such derivative works to be sublicensed to others."
- Clause 4: modified files must "carry prominent notices so that recipients know that they are not
  receiving the original Software. Such notices must state: (i) that you have changed the Software;
  and (ii) the date of any changes."
- Clause 5: Strategy First gets a royalty-free right to "reproduce, install, use, modify, distribute and
  transfer your modifications".
- Clauses 7 and 8: the "AS IS" warranty disclaimer and the limitation of liability "MUST" be passed on
  with every distribution.
- Clauses 10 and 13: the licence ends automatically on any breach.
- Clause 15: governed by the laws of Quebec, Canada.

**What this means for us**

| Topic | Consequence |
|---|---|
| Public GitHub repo, free downloads | Allowed (non-commercial distribution). |
| Donations, Patreon, ads, paid builds, selling on stores, bundling with paid products | **Not allowed** for the game code. Even donations are risky ("profit or gain"). |
| Licence of the port | SFI-SCLA verbatim in `LICENSE`. No GPL, no MIT/BSD for derived files (that would be a broader grant). |
| GPL dependencies | Not combinable (GPL forbids extra restrictions like "non-commercial"). Console (GPL-2.0+) must go. |
| LGPL dependencies (bfVFS, libsmacker, FFmpeg LGPL build) | OK. We ship full source, so users can relink. |
| Change notices | Every modified file gets a header line, e.g. `// Modified 2026-11-02 by the <project> contributors: SDL2 video backend.`, plus `CHANGES.md` and git history. |
| Copyright notices | Never remove existing notices (Sir-Tech, Strategy First, library authors). |
| Disclaimer | Include the warranty disclaimer and the limitation of liability (via the verbatim licence and the README). |
| Data | The SFI-SCLA covers the source release only. It gives no right to distribute the **game** data (graphics, sound, music, maps, videos). |

**Unclear points**
- The original licence text from the Wildfire CD could not be checked against the online copies. **[Q1, the project maintainer]**
  If you have the Wildfire CD/ISO, please compare it.
- Whether the SFI-SCLA rights passed to the later owners (Strategy First, then bitComposer, then THQ Nordic)
  is not public. The licence has no revocation clause except on breach, and THQ Nordic has tolerated
  1.13 and Stracciatella for years, but there is no written statement from them. This is a residual risk.
- 1.13 contributors (SVN 2005-2022) never signed a CLA or licence; their code is only usable because
  it is a derivative of the SFI code and published publicly. **[Q2, the project maintainer]** Optionally ask the 1.13 team
  (Bear's Pit Discord) whether they object to a public Linux port. This is courtesy, not a legal requirement.

## 3. Third-party content in `src/`

Full table: `LICENSES.md`. Paths to purge: `docs/purge-list.txt` (54 entries, 177 files).
Main findings:
- **Proprietary, must go:** RAD Game Tools (now Epic Games) Smacker 3.2f / Bink 1.5J / Miles headers and import libs;
  Firelight FMOD 3.75 headers and lib; Microsoft `ddraw.h`, `dsound.h`, `ddraw.lib` and DirectSound sample
  code `Utils/dsutil.*`; Intel VTune header and lib; RakNet 3.401 prebuilt libs, PDB and IDB files.
- **Licence-incompatible:** `src/Console/` (Console 1.5, GPL-2.0-or-later, linked into the exe).
- **Unclear:** RakNet 3.401 headers (CC BY-NC 2.5 / GPL / commercial); John Robbins "Debugging Applications"
  code inside `ExceptionHandling.cpp` ("All rights reserved").
- **Artwork:** `src/Res/jagged3.ico` (original game icon).
- **Fine (keep, with notices):** bfVFS (LGPL-2.1), LZMA SDK 9.22 (public domain), utfcpp (BSL-1.0), zlib, libpng,
  Lua 5.1 headers (MIT), expat header (MIT), Chromium debug_util (BSD-3-Clause).
- No images, fonts, music or videos in `src/` besides the two icons. Upstream has `ja2v1.13.png` (1.13 logo) and
  `gamedir/` at its root; neither was imported, and neither may be added.

## 4. Trademark and naming

- **Owner.** Nordic Games (now THQ Nordic) bought the "Jagged Alliance" IP from bitComposer on 5 Aug 2015
  (https://rpgwatch.com/news/nordic-games--acquires-bitcomposer-catalog-and-jagged-alliance-ip-32563.html).
  US trademark JAGGED ALLIANCE, reg. no. 3417546 (serial 77248663), status live/renewed, record owner
  THQ Nordic AB, Karlstad (https://www.trademarkia.com/jagged-alliance-77248663). The brand is run by THQ Nordic GmbH,
  Vienna (Embracer group), which published Jagged Alliance 3 (2023, Haemimont Games). EU/other registrations
  were not checked. **[Q4, the project maintainer]**: a lawyer should check EUIPO/WIPO.
- **Fan-project rules.** THQ Nordic publishes no general fan-content or trademark policy. Their standard EULA
  (https://privacy.thqnordic.com/eula-en, §1.2) allows mods "for use by other individual persons for
  non-commercial purposes" and prohibits "any indirect or direct commercial utilization" without written
  consent. JA2 itself is not under that EULA, but it shows the publisher's line: non-commercial is tolerated.
- **Rules we follow:**
  - Do not use "Jagged Alliance", "JA2", the JA logo or game artwork in the project **name, logo, icon,
    domain, or app ID**.
  - Nominative use only, in plain text: "an unofficial native Linux build of the JA2 v1.13 mod; requires your
    own copy of Jagged Alliance 2". No stylised logo font, no box art, no screenshots with the title logo on the repo front page.
  - Own neutral icon (made from scratch, or a generic glyph under a permissive licence).
  - The installer loads the original title/main-menu images at runtime from the user's own files. They are never
    committed and never bundled.
- **Name proposals** (none implies affiliation; check GitHub, Flathub and a trademark search before deciding):
  1. **`one13-native`** (recommended): refers to the community "1.13" mod, not to the trademark. Neutral, descriptive.
  2. **`arulco-engine`**: refers to the game's setting. "Arulco" is a name from the game world (not trademark-searched yet), so it is
     closer to the game IP and easily confused with the "Arulco Revisited" mod.
  3. **`merc-tactics-native`**: generic, lowest association risk, but less discoverable.
  - The working name `ja2-native-port` (Organizer's suggestion) is **acceptable but riskier**: "JA2" is a common
    abbreviation of the mark. Stracciatella (`ja2-stracciatella`) and 1dot13 use "JA2" publicly without known
    objection, but that is tolerance, not permission. Recommendation: rename before launch. **[Q3a, the project maintainer]**: choose the name.
- **Disclaimer** (README top, installer screen, `--version` output):

  > *<Project name> is an unofficial, non-commercial fan project. It is not affiliated with, endorsed by, or
  > sponsored by THQ Nordic, Strategy First, Sir-Tech, or any other rights holder of Jagged Alliance.
  > "Jagged Alliance" and related names are trademarks of their respective owners and are used here only to
  > describe compatibility. This project contains no game data; you need your own legally purchased copy of
  > Jagged Alliance 2. The engine source code is a derivative of the Jagged Alliance 2 source code released by
  > Strategy First Inc. in 2004 under the SFI Source Code License Agreement (see LICENSE); it may only be used
  > for non-commercial purposes.*

## 5. Game and mod data: what the installer may ship, fetch, or ask for

Policy (the project maintainer, 2026-10-30): the installer may install the mods together with the port, **but only as far as each
mod's licence allows**. Bundling (putting files in our repo or release archive) needs an explicit licence or written
permission. Where that is missing or unclear, the default is: **the installer fetches the archive from the author's
official download location (only after the user confirms), or asks the user to supply it**, and the question is flagged for the project maintainer.
**Base game data always comes from the user's own original files.** Never bundled, never fetched.

Distribution modes used below:
- **Bundle**: we ship the files ourselves. Needs a licence or permission.
- **Fetch**: the installer downloads the unmodified archive from the official source after the user confirms, verifies the
  SHA-256 and unpacks it locally. We never re-host it. Needs the project maintainer's OK per source (Q5, Q9).
- **User**: the user downloads or provides the files. The installer only verifies hashes and copies or overlays them.

### 5.1 Per-component table (status checked 2026-10-30)

| # | Component | Author(s) | Official download source | Licence / permission status | Mode now | Recommendation |
|---|---|---|---|---|---|---|
| 1 | Original JA2 data (GOG/retail `Data/*.slf`, videos, maps, title/menu art) and **GOG `Music.slf`** | Sir-Tech; rights now THQ Nordic | user's own purchase (GOG, Steam, CD) | proprietary, THQ Nordic EULA | **User** (always) | Read the user's install read-only and verify it against the hash manifest. Never bundle or fetch it, and never offer a download. |
| 2 | JA2 v1.13 r7609 "2014 Official Release" data layer (`Data-1.13`, updated `Data`, INI files, docs) | JA2 v1.13 team (Bear's Pit community; many contributors) | Bear's Pit download repository linked from the forum guide (thread th=24648): `storage.rcs-rds.ro/.../JA_2/v1.13_Releases/Official/<Language>/v7435` (7435 full + 7609 update). The current game data lives at github.com/1dot13/gamedir (+ `gamedir-languages`) | **no licence** (GitHub API `license: null`, no LICENSE file); publicly distributed free for about 20 years; also contains files derived from Sir-Tech data | **Fetch** (if Q5 = yes) else **User** | Don't bundle or mirror. Pin the exact archive names and SHA-256 hashes. Ask the 1.13 team for a courtesy OK (Q2). |
| 3 | 7609 SCI (pre-assembled 7435+7609+zPatch) and "SCI 7609 + AR 1.4" | Kitty (assembly only; content by others) | Bear's Pit th=24652 / th=25108 (MediaFire/"Kittyland" links) | no licence; repackaging of third-party content. Its readme says "Use this SCI at your own risk" | **User** | Accept it as user-supplied input (the project maintainer's current setup) and verify it by hash. Don't fetch it automatically, because it is a third-party re-upload, not the authors' release. |
| 4 | Arulco Revisited 1.4 (original mod) | JAsmine & Beka (2012; v1.4 2013-01-20) | Bear's Pit th=19441; bears-pit.com/work/arulco-revisited-v1-4/ | **no licence found**; no permission statement | **User** | Don't bundle it. Seek written permission from the authors (Q8). |
| 5 | AR 1.4 for 7609 ("AR1.4_2014-11-03.7z") | Strohmann (adaptation of #4) | Bear's Pit th=22153 (MediaFire / Kermi archive; mirror jagged-alliance.pl/plik581) | **no licence**; Strohmann himself states the upload "was done without their explicit formal permission" (i.e. of JAsmine & Beka) | **User** | Don't bundle it. Automatic fetching is also not recommended, because the source upload itself lacks the original authors' formal permission. User-supplied with hash check until Q8 is resolved. |
| 6 | CVB bug-fix patch ("AR1.4Patch1.1") | CVB (thanks to ATigersClaw for testing) | Bear's Pit th=22968 ("Arulco Revisited bug fix patch", 2016-03-13); also in the "Patches" folder of #5 | no licence; forum post only | **User** (Fetch possible if Q9 = yes) | Don't bundle it. Ask CVB (Q8). |
| 7 | Greeneyes strategic map (alternate world map, `Data-AR/Interface/B_map*`) | GreenEyes | "Patches" folder of the AR 7609 package (#5), Bear's Pit AR forum | no licence; no separate release page found | **User** | Don't bundle it. Optional component, user-supplied. Ask GreenEyes (Q8). |
| 8 | Tons of Guns (`AVAILABLE_ARSENAL=1`) | 1.13 team | part of #2 | same as #2 | via #2 | It comes with the 1.13 data. Nothing separate to ship; only the INI value is set. |
| 9 | Sci-Fi option set (`GAME_STYLE=1`) | 1.13 team (based on the original JA2 Sci-Fi mode) | part of #2 (plus original data) | same as #2 / #1 | via #2 | As above: setting only. |
| 10 | German keyboard codepage `german.cp` (221 bytes: key code → character table) | 1.13 German release (shipped in the 7609 SCI) | part of #2 / #3 | no licence; content is a functional keyboard-layout table (likely not copyrightable, but no certainty) | **Bundle our own** | Write our own equivalent table from the German keyboard layout (clean-room, our licence) instead of copying the file. Alternatively take the user's copy. |
| 11 | Settings preset (INI values, the project maintainer's choices) | us | our repo | our own values | **Bundle** (as values/diff) | Ship only key=value presets applied to the user's INI copies. Don't commit whole upstream INI files with their comment text. |
| 12 | UB add-ons (`Data-UB`, not active) | 1.13 team | part of #2 | same as #2 | not installed | Out of scope; skip. |
| 13 | cnc-ddraw 7.1, DDrawCompat (Windows DirectDraw wrappers) | FunkyFr3sh; narzoul | GitHub releases | cnc-ddraw: MIT; DDrawCompat: open source | not needed | The native SDL2 build replaces them. Don't ship them. |
| 14 | Merc Profile Editor (in the SCI's `Tools/`) | third party | part of #3 | GPL-3.0 (`License.txt`) | not needed | Windows tool. Don't ship it. Never link GPL code into the engine (§2). |
| 15 | GOG Classic language packs (DE/FR/PL/RU: `GERMAN.SLF`, `RUSSIAN.SLF` + loose Russian speech overrides, per-language fonts/splash screens/speech; French told apart by its `ja2.exe` hash) | base-game localisation (rights as #1); distributed by GOG | user's own GOG purchase | proprietary (as #1); no redistribution right (checked 2026-11-16) | **User** (always) | Verified by hashes-only manifest `manifests/lang/{de,fr,pl,ru}.sha256` (H-10, GOG Classic 6.08dlc build 67213). Never bundle, fetch, or mirror. Details §5.3. |
| 16 | Community German patches / uncensored German data sets (**Zyankali**, GOG/Steam **1.12.1**, **CompiWare**) | German JA2 community (patch authors) | community download pages (user fetches) | **no licence or permission statement found; redistribution unclear** (checked 2026-11-16) | **User** | Hash-check the user's copy only; never fetch or mirror. Record each pack's licence/permission status in the H-1 component manifest when it is used; bundling or fetching needs the authors' written OK (the project maintainer approves contacting). Details §5.3. |

Summary: **nothing found so far may be bundled** except our own work (#10 rewritten, #11). Every mod is
user-supplied or, after the project maintainer's OK, fetched from the official location. Base game data is always the user's own.
Rows #15–#16 (added 2026-11-16, H-12) follow the same rule: language packs and German community patches
are user-owned/user-supplied, never bundled, fetched, or mirrored.

### 5.2 Hash verification, what it needs

- A manifest (`installer/manifests/*.json`) with, per supported edition (GOG classic, GOG Gold, retail EN, retail DE, ...):
  relative path, size, SHA-256. Hashes and file names are facts, not copyrighted content, so they may be published.
  Language packs use the same hashes-only principle in `manifests/lang/<lang>.sha256` (H-10, §5.3).
- Hash only the files the build needs (the `Data/*.slf` archives, music, video). Accept several known editions,
  and give a clear error naming the missing or mismatching file. Never offer a download for missing base-game files.
- Mod archives: SHA-256 of the exact archive (1.13 7435/7609, SCI, AR 1.4 Strohmann, CVB, Greeneyes). Fetch mode
  downloads only from the pinned official URL, shows the source and author to the user first, and aborts on a hash mismatch.
- Work on copies (or overlay through VFS); never modify the user's originals (also a project rule).
- The installer must not contain game or mod data. It fetches nothing from mirrors or re-uploads. It reads only
  from the user's own disk and, when approved, from the official source listed in §5.1.
- Credits: the installer and README name every mod and its authors (JAsmine & Beka, Strohmann, CVB, GreenEyes,
  the 1.13 team) and link to their official pages. Do this even where we only point to the files.

### 5.3 Language packs, German community patches, and adult content (D-040 / D-040h, H-12; recorded 2026-11-16)

**GOG Classic language packs (DE/FR/PL/RU).** Part of the user's own GOG purchase; proprietary under the
same terms as the base data (#1). We never bundle, fetch, mirror, or re-host them. The repo contains only
per-language SHA-256 manifests (`manifests/lang/{de,fr,pl,ru}.sha256`, H-10, filled from the GOG Classic
6.08dlc build 67213 packs; only files that differ from English or exist only in a set) — file names and
hashes are facts, not copyrighted content (§5.2). A language is only offered/installed when the user's own
copy is present and verifies; a pack installed over the English Classic base may replace base files, which
the installer accepts exactly when the replaced file carries the verified set's hash. **Retail German
audio/text (uncensored pre-1.12 data)** is the same category as #1: user-owned originals, hash-verified,
never redistributed by us.

**Community German patches (Zyankali; GOG/Steam 1.12.1; CompiWare).** No licence or permission statement
could be found for any of these packs; their redistribution status is **unclear** (D-040 names them as
user-supplied sources for German data). The §5 default therefore applies unchanged: **User** mode — the
user supplies the archive/tree, we only verify by hash and never fetch or mirror it. Each pack's
licence/permission status is recorded in the H-1 component manifest when it becomes part of the setup.
Bundling or automatic fetching would need the respective author's written permission; contacting them
needs the project maintainer's OK (same pattern as Q8 for the AR authors).

**Adult content — uncensored brothel scenes (D-040h).** The original German/pre-1.12 data contains the
uncensored San Mona brothel content that later releases cut. 1.13 does not censor by code — the
`ACTION_ITEM_SEX` (`TileEngine/Explosion Control.cpp`) → `SEX_SCREEN` (`jascreens.cpp`) path exists in
every language, and even English Gold data ships `luckysmile.sti` and `Sex.wav` — so the censorship
difference lives entirely in the **data**. Rules:

- The option defaults **OFF**: `[Native] adult_content=` in `Ja2.ini` (default `0`), env
  `JA2N_ADULT_CONTENT` overrides, read by `ja2n_adult_content()` (`src/platform/ja2n_lang.cpp`) and
  logged at startup.
- Enabling it is a **conscious adult-content opt-in**; the installer and README carry an age/consent note
  (adults only, fictional pixel content).
- It is **data-only**: the repo ships nothing. When ON, only the user's own hash-verified German data is
  layered — never the whole set blindly, but the isolated content-bearing assets with explicit VFS
  precedence (H-17), so AR gameplay stays unchanged in both states; the option is verified in both the
  OFF and ON states before any release.

## 6. Never commit (also enforced by `.gitignore` and the checklist)

- Any file listed in `docs/purge-list.txt` (proprietary SDK headers/libs, GPL Console, RakNet, VTune, JA2 icon).
- Any game data: `*.slf`, `*.sti`, `*.smk`, `*.bik`, `*.wav`, `*.ogg`, `*.mp3`, `*.dat`, `*.edt`, `*.jsd`, maps, `Data/` trees,
  savegames, screenshots containing game art or the title logo.
- Any 1.13 / AR / CVB / mod data or full upstream INI/XML data sets.
- Title screens, logos, box art, fonts or music from the game or from the mods.
- Prebuilt binaries (`*.lib`, `*.dll`, `*.so`, `*.exe`, `*.pdb`, `*.idb`, `*.aps`) and VM images.
- GPL-licensed code.
- Personal data: paths with user names, SSH host names, the project maintainer's machine details, tokens.

## 7. Open questions for the project maintainer

- **[Q1]** Do you have the Wildfire CD/ISO, or another original copy of the SFI-SCLA text, to confirm the licence wording?
- **[Q2]** Should we ask the 1.13 team (Bear's Pit Discord) for a courtesy OK before going public? (Recommended, not required.)
- **[Q3a]** Project name: `one13-native` (recommended), `arulco-engine`, `merc-tactics-native`, or keep `ja2-native-port`?
- **[Q3b]** Licence for brand-new files (SDL2 platform layer, installer, scripts): (a) SFI-SCLA like everything else
  (simplest, consistent), or (b) MIT/Zlib for standalone files that contain no SFI code (reusable elsewhere, but the
  boundary must be kept clean). Recommendation: (a) for the engine, (b) only for the standalone installer and scripts.
- **[Q4]** Lawyer review before launch (trademark search EU/US, SFI-SCLA chain of title, name)? Recommended. Spending needs your OK.
- **[Q5]** May the installer download the 1.13 release from the official 1dot13 GitHub releases page on the user's
  request, or must the user always download it manually?
- **[Q6]** Multiplayer: drop it in the first public release (recommended, because the RakNet licence is unclear), or invest
  in a port to RakNet 4.x (BSD) / SLikeNet (MIT)?
- **[Q7]** Donations: confirm there will be no donation or sponsor links for this project (the SFI-SCLA "profit or gain" wording).
- **[Q8]** Should we ask the AR authors (JAsmine & Beka, Strohmann, CVB, GreenEyes; via Bear's Pit) for written permission
  to bundle or auto-fetch AR + patches? Until then: user-supplied only. Sending any message needs your OK.
- **[Q9]** Fetch mode for the Bear's Pit download repository (1.13 7435/7609) and for the CVB patch link: allowed with
  user confirmation, or always manual download? (Recommendation: allowed for the 1.13 official archives only. Keep
  AR/Strohmann/Kitty packages manual.)
- **[Q10]** Is a self-written `german.cp` keyboard table fine, or should the installer only use the user's copy?
- **[Q11]** Base the port on 7609 data (fits AR 1.4) or later on the current 1dot13/gamedir? That affects which official source we pin.
- **[Q12]** Wildfire content (D-042): today nothing is merged (docs/plan/wildfire-extras.md: 0 zero-conflict files), and the
  installer only uses the Classic DLC of the Wildfire purchase as base data. If Wildfire maps, mercs, weapons or sounds
  are ever ported (even as an optional pack built locally from the user's own copy), do we need permission from
  Wildfire's authors and rights holders (I-Deal Games, Zuxxez/TopWare, today THQ Nordic for the JA2 IP)? The SFI-SCLA
  covers the JA2 source code, not Wildfire's data. Nobody has been contacted; asking needs your OK.

# Language manifests (BACKLOG H-10, D-040)

One `<lang>.sha256` per language set (de, fr, pl, ru). English Gold is the base data and has no
manifest. Format (UTF-8, `#` comments):

```
lang=de
name=German (GOG Classic)
marker=Data/GERMAN.SLF          # the set is "absent" when this file is missing (names match case-insensitively)
<sha256|-> <path below the data dir>
```

Optional `marker_sha256=<hex>`: the marker must also have this hash, otherwise the set is absent.
For a set without a unique file: GOG French Classic has no FRENCH.SLF, so `fr` uses `marker=ja2.exe`
with the French ja2.exe hash. `ja2n-langcheck make` does not write this key; add it by hand.

The GOG sets (Classic 6.08dlc build 67213) list only files that differ from English or exist only in
that set. Manuals, readmes, MSS32.DLL and Ja2.set (rewritten by the game) are left out. A language pack
installed over the English Classic replaces some base SLFs: the installer accepts such a base file when it
has the verified set's hash, and installs the chosen set's own Data files (GERMAN.SLF, RUSSIAN.SLF, the
Russian loose speech overrides).

`-` means the file is expected but its hash is not known yet. Status per set:
absent (no marker), unverified (a file is missing or unhashed), mismatch (a hash differs),
verified (every file present and every hash matches).

The repo carries hashes and file names only, never game data. To fill a manifest from your own copy:

```
ja2n-langcheck make de Data/German.slf <data_dir> Data/German.slf ... > vm/scratch/de.sha256
ja2n-langcheck detect <data_dir> vm/scratch
```

Build: see the header of `tools/ja2n-langcheck.cpp`.

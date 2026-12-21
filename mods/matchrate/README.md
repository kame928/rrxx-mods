# MatchRate build

The latest build in this series, on top of the [MoveSet build](../moveset/).
It adds match-speed control and several camera/ring rendering fixes.
Like the rest of this repository, it contains **no game data and no game
executable**: you build it yourself from your own
[Rumble Roses XX Recomp](https://github.com/JesusTaylo/rumble-roses-xx-recomp)
checkout and your own game data.

## Controls

| Action | Key |
| --- | --- |
| Slower / normal speed / faster (5% steps, 25–200%) | `Page Down` / `End` / `Page Up` |
| Speed presets 25 / 50 / 75 / 90 / 100 / 110 / 125 / 150 / 175 / 200% | `F5` + `1` `2` `3` `4` `5` `6` `7` `8` `9` `0` |
| Hide the Skyscraper floor below the ring (free camera) | `F6` |

Pin delay: 20/10/5 (as noted in the author's build memo).

The free-camera, spectator-AI and ring features from the MoveSet build are
included; see the [repository README](../../README.md) and
[`../moveset/`](../moveset/) for those controls.

## Prerequisites

- An existing MoveSet build and SDK build tree (the scripts chain from the
  previous build's outputs under `build/dev-release-opt/`)
- The upstream workspace environment loaded (`tools/env.ps1`)
- Paths in the scripts and launcher assume `C:\rrxx\rrxx-recomp` and game
  data in `C:\rrxx\rrxx_data\extraido`; adjust them to your environment

## Build chain

Run from the project workspace, in this order:

```powershell
python work/skyfloor.py
python work/redvalley.py
python work/buildshadow.py
python work/ropehair.py
python work/matchrate.py
```

What each step does:

1. `skyfloor.py` — adds the under-ring floor hiding for the Skyscraper
   stage, toggled from the free camera (`F6`).
2. `redvalley.py` — ring corner/post rendering fix on top of skyfloor.
3. `buildshadow.py` — camera pose/shadow handling fix (`shadowcam`).
4. `ropehair.py` — transparent foreground ropes no longer occlude
   alpha-tested hair drawn afterwards.
5. `matchrate.py` — match-speed control: patches the SDK graphics system
   copy to scale the vsync interval by the selected rate and logs changes
   to `logs/matchrate.tsv`. The rate logic itself is in
   [`matchrate.h`](matchrate.h).

Each script copies the previous build's outputs, applies its change to a
local copy of the relevant SDK/generated source, and rebuilds only the
affected object/DLL. The modified SDK copies and generated game code are
regenerated on your machine and are **not** included in this repository.

## Launching

`tools/RRXX-matchrate.cmd` (in the repository root's `tools/` folder) backs
up the AI TSV logs and starts `matchrate\rrxx-matchrate.exe` with
`--vsync=true` and the Japanese game data root. Edit the fixed `C:\rrxx\...`
paths to match your environment.

## Notes

- Unofficial fan project; not affiliated with the game's rights holders.
- Own code/scripts: BSD 3-Clause (see [LICENSE](../../LICENSE)). The game
  itself and game assets are not covered by that license and are not
  distributed here.
- Verified only on the author's setup; other stages/costumes may behave
  differently.

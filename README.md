# RRXX Mods

[Latest MoveSet source and how to apply it](mods/moveset/) · Unused-move priority for the CPU, free camera, and front-rope transparency.

A collection of mods and tools for
[Rumble Roses XX Recomp](https://github.com/JesusTaylo/rumble-roses-xx-recomp),
an unofficial project that runs the Xbox 360 version of *Rumble Roses XX*
on Windows PC.

> This repository does not contain any game data.
> To run it, you need game data you prepared yourself from your own
> Xbox 360 copy of *Rumble Roses XX* (ISO).

> **Work in progress.** Patches/scripts that let you apply each mod to
> your own build, along with instructions, are being added over time.

## Mod list

### Free camera Ver.9

A mod that lets you move the camera freely during a match.

| Action | Key / controller |
| --- | --- |
| Free camera ON / OFF | `F6` |
| Reset camera | `F7` |
| Forward / back | `I` / `K`, D-pad up / down |
| Turn left / right | `F` / `H` |
| Tilt up / down | `T` / `G` |
| Rise / fall | Arrow up / down |
| Move left / right | Arrow left / right |
| Fast move | `Shift` (default 3x) |
| Slow move | `Ctrl` (default 0.5x) |
| Move / rotate | Left stick / right stick |

A beep sounds at 1040 Hz when turning on and 520 Hz when turning off.
Launch it with `tools/RRXX-JP-Camera.cmd`
(the current launcher references fixed `C:\rrxx\...` paths,
so edit it to match your environment).

Note: `rrxx-camera9.exe` itself is not distributed. It is a modified
build of the game generated from my own ISO, and the upstream project
also states clearly that the recompiled game exe is not distributed.
Instead, this repo publishes patches/scripts and instructions that you
can apply to your own build.

### Spectator CPU AI

AI adjustments to make CPU-vs-CPU spectator matches more interesting.

- Reduces bias in move selection so rarely used moves get picked too
- Suppresses pointless back-and-forth dashing around the ring
- Suppresses repeated use of the same attack
  (if the same move is chosen again within 45 seconds, another move is preferred)
- Suppresses taunting/waiting while the opponent is stunned, preferring follow-ups
- Strengthens the frequency and variety of throws, submissions, and ground moves
- Anti-idle behavior (if nothing is progressing, switches to approaching/attacking)
- Adjusts the special-move selection rate when the special gauge is full
  (33% normally, 85% for lethal, 50% when an H-move is available)

A switcher tool lets you choose 0 = standard AI / 1 = spectator AI /
2 = spectator AI + dash suppression.

### Japanese localization

- Japanese voices (Japanese audio only, keeping the English menus, is also possible)
- Japanese menus (some English text remains)
- Voice switcher tool (1 = Japanese / 2 = English)

Note: the Japanese voice/menu data itself is game assets, so it is not
distributed. Only the switcher tools and instructions are published.

### H-gauge adjustments

- H-move gauge multiplier switchable from 1x to 5x
- Adjusted so the gauge also builds from normal attacks
  (strikes, dash attacks, throws, joint/submission moves, etc.)

### MatchRate build

The latest build on top of MoveSet. See [mods/matchrate/](mods/matchrate/)
for source and build instructions.

- Match speed control: `Page Down` slower / `End` normal / `Page Up` faster,
  in 5% steps
- `F5` + digit presets: `1 2 3 4 5 6 7 8 9 0` =
  25 / 50 / 75 / 90 / 100 / 110 / 125 / 150 / 175 / 200%
- `F6` hides the Skyscraper floor below the ring
- Pin delay 20/10/5

Launch it with `tools/RRXX-matchrate.cmd`
(the launcher references fixed `C:\rrxx\...` paths and the Japanese
game data folder, so edit it to match your environment).
As with the other builds, the exe itself is not distributed; build it
from your own MoveSet build and SDK checkout using the scripts in
[mods/matchrate/](mods/matchrate/).

### Other

- Forced VSync to normalize game speed (about 53–59 FPS)
- Disc Read Error countermeasures
- Front-rope transparency is included in MoveSet

## Requirements

- Windows 10 / 11 (64-bit)
- DirectX 12 capable GPU
- A working install of the upstream project
  [JesusTaylo/rumble-roses-xx-recomp](https://github.com/JesusTaylo/rumble-roses-xx-recomp)
- Xbox-compatible controller recommended

## Notes

- This is an unofficial fan project, unrelated to the game's rights holders.
- Game data, ISOs, modified game assets (`ai.pac`, etc.),
  Japanese voice/menu data, and save data are not distributed.
- The upstream project is in alpha, so bugs may remain.

## License

The original code and scripts in this repository are under the
[BSD 3-Clause License](LICENSE).
The game itself and its assets are not covered by this license.

## Credits

- [JesusTaylo/rumble-roses-xx-recomp](https://github.com/JesusTaylo/rumble-roses-xx-recomp)

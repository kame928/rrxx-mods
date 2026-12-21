# How to make patches/scripts

This repository does not distribute the game itself (exe, ISO, game data,
modified `ai.pac`, Japanese voice/menu data, or save data).
Instead, it publishes **patches/scripts that anyone can apply to a build
generated from their own ISO or to their own game data**.

## The idea

What gets distributed is not the "finished product" but the
"procedure for making the change".

| Kind of mod | Form published |
| --- | --- |
| Settings/switcher tools (.cmd etc.) | Published as scripts as-is |
| Changes to source code (`src/` etc.) | The diff against upstream (`.patch`) |
| Changes to generated code (`generated/`) | A script that applies the same change after generation |
| Changes to game data (`ai.pac` etc.) | A script that reads and rewrites your own data |
| Japanese localization data | Scripts/instructions to copy/switch from your own data |

## 1. Script type (the easiest)

`.cmd` / `.ps1` / `.py` files like `tools/RRXX-Camera-Speed.cmd`
can be published as-is. The key points are:

- State where the target file lives (e.g. `C:\rrxx\camera-speed.txt`)
- Make a backup before changing anything
- Provide a way to undo it (restore)
- If the target is missing or not as expected, stop with an error
  without rewriting anything

## 2. Source diff type (`.patch`)

If you modified the upstream repository's source, extract only the diff.

```powershell
cd C:\rrxx\rrxx-recomp
git status          # check which files changed
git diff -- src/ > rrxx-mods.patch
```

Users apply the diff to their own clone, then build.

```powershell
git apply rrxx-mods.patch
```

Note: diffs of `generated/` (code generated from your own ISO) contain
the game code itself, so they are not published as-is.
Changes to generated code use the script type below instead.

## 3. Generated-code / data rewriting type

Write a script that "rewrites a specific pattern inside the target file
to a different value". At minimum, follow these four points.

1. **Check the target**: verify the file size, hash, and the value
   before rewriting; if it is not as expected, stop without doing anything
2. **Backup**: on first application, keep a copy of the original file
3. **Idempotency**: running it twice must not break anything
   (if already applied, say so)
4. **Restore**: provide a mode that restores from the backup

Example (idea only):

```python
data = open(target, "rb").read()
assert data[offset:offset+4] == expected_before  # stop if not as expected
# take a backup, then rewrite
```

Hardcoded offsets can shift when the build or data version changes.
Where possible, locate the position by searching for a marker byte
sequence (pattern).

## Pre-publication checklist

- [ ] No exe / ISO / game data / saves included
- [ ] No personal paths or usernames
      (e.g. `C:\Users\<name>\...`. Upstream-recommended paths such as
      `C:\rrxx\...` are OK)
- [ ] Backup and restore method included
- [ ] Stops when the target is not as expected
- [ ] README explains usage and prerequisites
      (such as a working upstream install)

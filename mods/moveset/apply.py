"""Export patched sources to a fresh directory. Never modify the input tree."""
import argparse
import hashlib
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent


def digest(text):
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def patch(path, variants):
    text = path.read_text(encoding="utf-8")
    actual = digest(text)
    for before, after, changes in variants:
        if before != actual:
            continue
        lines = text.splitlines(keepends=True)
        for start, count, replacement in reversed(changes):
            lines[start:start + count] = [replacement]
        result = "".join(lines)
        if digest(result) != after:
            raise SystemExit(f"Output checksum failed: {path}")
        return result
    raise SystemExit(f"Unsupported source: {path} (SHA256 {actual})")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    edits = json.loads((HERE / "edits.json").read_text(encoding="utf-8"))
    files = {}
    for relative, variants in edits.items():
        path = Path(relative)
        if path.anchor or ".." in path.parts:
            raise SystemExit("Unsafe source path")
        files[path] = patch(args.root / path, variants)
    for header in (HERE / "include").glob("*.h"):
        files[Path("generated/default") / header.name] = header.read_text(encoding="utf-8")
    args.output.mkdir(parents=True, exist_ok=False)
    for path, text in files.items():
        dest = args.output / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(text.encode("utf-8"))
    print(f"Verified {len(edits)} patches. Exported {len(files)} files to {args.output}")


if __name__ == "__main__":
    main()

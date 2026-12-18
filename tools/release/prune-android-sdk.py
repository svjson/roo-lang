#!/usr/bin/env python3
"""Remove files dropped from an incremental Roo Android SDK installation."""

import argparse
from pathlib import Path


def installed_files(manifest: Path, stage: Path, *, current: bool) -> set[Path]:
    """Read SDK file paths, validating the current install against its stage."""
    files = set()
    for entry in manifest.read_text().splitlines():
        path = Path(entry)
        try:
            relative = path.relative_to(stage)
        except ValueError as error:
            if not current:
                continue
            raise ValueError(f"Install manifest contains a path outside {stage}: {path}") from error
        if not relative.parts or ".." in relative.parts:
            raise ValueError(f"Install manifest contains an invalid path: {path}")
        files.add(path)
    return files


def main() -> None:
    """Prune files present in the previous install but absent from the current one."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("stage", type=Path)
    parser.add_argument("previous_manifest", type=Path)
    parser.add_argument("current_manifest", type=Path)
    args = parser.parse_args()
    stage = args.stage.resolve()
    previous = installed_files(args.previous_manifest, stage, current=False)
    current = installed_files(args.current_manifest, stage, current=True)
    for path in sorted(previous - current):
        if path.is_file() or path.is_symlink():
            path.unlink()
        elif path.exists():
            raise ValueError(f"Expected an installed file, found a directory: {path}")


if __name__ == "__main__":
    main()

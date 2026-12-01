"""Remove only this repository's reproducible .build directory."""
from pathlib import Path
import shutil

root = Path(__file__).resolve().parents[1]
target = root / '.build'
if target.is_symlink() or target.resolve().parent != root:
    raise SystemExit('Refusing to remove a redirected build directory')
if target.exists():
    shutil.rmtree(target)
print('Removed .build; sources and evidence preserved.')

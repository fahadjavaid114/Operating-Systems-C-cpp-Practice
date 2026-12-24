"""Syntax-check C/C++ coursework without running student code."""
from pathlib import Path
import subprocess

root = Path(__file__).resolve().parents[1]
files = sorted(p for folder in ("labs", "assignments") for p in (root / folder).rglob("*") if p.suffix in (".c", ".cpp"))
failed = 0
for path in files:
    compiler, standard = ("gcc", "gnu11") if path.suffix == ".c" else ("g++", "c++17")
    result = subprocess.run([compiler, f"-std={standard}", "-pthread", "-fsyntax-only", str(path)], capture_output=True, text=True)
    print(f"{'FAIL' if result.returncode else 'PASS'} {path.relative_to(root)}")
    if result.returncode:
        print(result.stderr)
        failed += 1
print(f"{len(files)-failed}/{len(files)} syntax checks passed")
raise SystemExit(bool(failed))

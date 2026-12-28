"""Builds the four deck simulators (Microsoft C++ Build Tools 2022, C++17) and creates the folders they write to.

Run it once after a clone or after changing a .cpp or .h file ("Run Python File", no arguments). Progress goes to the console."""
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
VCVARS = r"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
EXES = {"ezio": "eziosim.exe", "toph": "tophsim9c_frozen.exe", "azula": "azsim.exe", "kilo": "kilosim_run.exe"}
FOLDERS = ("ezio/work", "toph/tmp", "azula/tmp", "kilo/work", "kilo/decks/fin")


def build(deck):
    start = time.time()
    with tempfile.TemporaryDirectory() as tmp:
        bat = Path(tmp) / "build.bat"
        bat.write_text(f'@echo off\ncall "{VCVARS}" >nul\ncd /d "{HERE / deck}"\n'
                       f'cl /nologo /O2 /std:c++17 /EHsc sim.cpp /Fe:{EXES[deck]} /Fo:"{tmp}\\sim.obj"\n', encoding="ascii")
        run = subprocess.run(["cmd", "/c", str(bat)], capture_output=True, text=True, errors="replace")
    print(f"{deck}: {'built' if run.returncode == 0 else 'FAILED'} in {time.time() - start:.0f} s", flush=True)
    if run.returncode:
        print(run.stdout[-1500:], run.stderr[-500:], flush=True)
    return run.returncode


if __name__ == "__main__":
    for folder in FOLDERS:
        (HERE / folder).mkdir(parents=True, exist_ok=True)
    print("building 4 simulators, about a minute", flush=True)
    with ThreadPoolExecutor(4) as pool:
        sys.exit(max(pool.map(build, EXES)))

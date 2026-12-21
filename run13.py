import subprocess
from pathlib import Path
from shutil import which

script = Path(__file__).with_name("small_task_13.py")
python = which("python3.14t") or Path.home() / ".local/bin/python3.14t"

for gil in (1, 0):
    subprocess.run([python, "-X", f"gil={gil}", script], check=True)

from os import environ, name
from shutil import which
Import("env")

def find_python():
    if environ.get("PYTHON"):
        return environ["PYTHON"]
    if name == "nt":
        for c in ("py -3", "py", "python", "python3"):
            if which(c.split()[0]): return c
    else:
        for c in ("python3", "python"):
            if which(c): return c
    return "python"

PYTHONEXT = find_python()
env.Append(PYTHONEXT=PYTHONEXT)



"""Extract production query functions and compile with deterministic system-service doubles."""
from pathlib import Path
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
source = (root / "tools/copier/copier.c").read_text(encoding="utf-8")
query = source[source.index("static int dlc_query_state("):source.index("static int run_job(int ctl)")]
with tempfile.TemporaryDirectory(prefix="nasbridge-dlc-logic-") as temp:
    folder = Path(temp)
    (folder / "dlc_helper_implementation.inc").write_text(query, encoding="utf-8")
    exe = folder / "test_helper"
    subprocess.run([sys.argv[1] if len(sys.argv) > 1 else "c++", "-std=c++17", "-Wall", "-Wextra", "-Werror",
                    "-I" + str(folder), str(root / "tests/test_dlc_helper_logic.cpp"), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
    subprocess.run([str(exe), "missing-api"], check=True)

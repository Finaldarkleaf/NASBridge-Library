"""Read-only status protocol against the real host copy helper (simulated service)."""
import os
from pathlib import Path
import socket
import subprocess
import sys
import tempfile
import time

def main():
    cid = "EP0001-PPSA01575_00-AVATAR2VCSTRTR03"
    other = "EP0001-PPSA01575_00-AVATAR2VCSTRTR04"
    unknown = "EP0001-PPSA01575_00-AVATAR2VCSTRTR05"
    with tempfile.TemporaryDirectory(prefix="nasbridge-dlc-") as folder:
        root = Path(folder)
        (root / "dlc-status").mkdir()
        (root / "dlc-status" / cid).write_text("4")
        (root / "dlc-status" / other).write_text("0")
        # Reserve a random port, then hand it to the helper.
        with socket.socket() as probe:
            probe.bind(("127.0.0.1", 0))
            port = probe.getsockname()[1]
        env = dict(os.environ, NB_TEST_PREFIX=str(root), NB_TEST_PORT=str(port), NB_TEST_IDLE="15")
        process = subprocess.Popen([sys.argv[1]], env=env, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
        try:
            until = time.monotonic() + 10
            while True:
                try:
                    with socket.create_connection(("127.0.0.1", port), timeout=0.2): pass
                    break
                except OSError:
                    if time.monotonic() >= until: raise RuntimeError("copy helper did not start")
                    time.sleep(0.05)
            def request(data, count):
                with socket.create_connection(("127.0.0.1", port), timeout=3) as connection:
                    f = connection.makefile("rwb", buffering=0)
                    assert f.readline() == b"NBC1\n"
                    f.write(data.encode())
                    return [f.readline().decode().rstrip("\n") for _ in range(count)]
            result = request(f"NBQ1\t3\n{cid}\n{other}\n{unknown}\n", 4)
            assert result == [f"D\t{cid}\t1", f"D\t{other}\t0", f"D\t{unknown}\t-1", "OK"], result
            assert request("NBQ1\t0\n", 1)[0].startswith("ERR ")
            assert request("NBQ1\t129\n", 1)[0].startswith("ERR ")
            assert request("NBQ1\t1\n../../system_data\n", 1)[0].startswith("ERR ")
            assert request("NBQ1\t1\nPPSA01575\n", 1)[0].startswith("ERR ")
            (root / "dlc-status" / other).write_text("2")
            assert request(f"NBQ1\t1\n{other}\n", 2) == [f"D\t{other}\t-1", "OK"]
            print("6 DLC helper protocol checks passed")
        finally:
            process.terminate()
            process.communicate(timeout=5)

if __name__ == "__main__": main()

# SPDX-License-Identifier: MPL-2.0
"""Run with a native desktop build. No screen or vehicle data required."""
import fcntl
import os
import select
import subprocess
import sys
import tempfile
import time


def check(binary):
    with tempfile.TemporaryFile() as lease:
        fd = lease.fileno()
        rd, wr = os.pipe()
        env = {k: v for k, v in os.environ.items() if not k.startswith("NBT_")}
        env.pop("DISPLAY", None)
        env["NBT_LAUNCH"] = "check"
        proc = subprocess.Popen([binary, "--ready-fd", str(wr), "--lease-fd", str(fd)],
                                env=env, pass_fds=(fd, wr))
        os.close(wr)
        try:
            assert select.select([rd], [], [], 2)[0], "no ready message"
            assert os.read(rd, 1) == b"R", "bad ready message"
            beats = 0
            deadline = time.monotonic() + 3.4
            while time.monotonic() < deadline:
                if select.select([rd], [], [], 0.05)[0]:
                    data = os.read(rd, 64)
                    assert data and not data.strip(b"R"), "lost heartbeat pipe"
                    beats += len(data)
                try:
                    fcntl.lockf(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
                except BlockingIOError:
                    pass
                else:
                    raise AssertionError("lease dropped during update check")
            assert beats >= 3 and proc.poll() is None, "expected a running check with heartbeats"
            proc.terminate()
            assert proc.wait(2) == 0, "unclean shutdown"
            fcntl.lockf(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
            print(f"{binary} passed with {beats} heartbeats after ready")
        finally:
            os.close(rd)
            if proc.poll() is None:
                proc.kill()
                proc.wait()


if __name__ == "__main__":
    check(sys.argv[1])

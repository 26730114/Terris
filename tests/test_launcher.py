"""Exercise the Terris executable with and without an interactive terminal."""
import fcntl
import os
from pathlib import Path
import pty
import select
import struct
import subprocess
import tempfile
import termios
import time
import unittest

GAME = Path(__file__).resolve().parents[1] / "tetris"


def terminal_state(fd):
    state = termios.tcgetattr(fd)
    state[3] &= ~getattr(termios, "PENDIN", 0x20000000)
    return state


class LauncherTests(unittest.TestCase):
    def test_noninteractive_launch_reports_error(self):
        with tempfile.TemporaryDirectory() as work:
            result = subprocess.run(
                [GAME], cwd=work, stdin=subprocess.DEVNULL,
                capture_output=True, timeout=3,
            )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn(b"interactive terminal", result.stderr)
        self.assertEqual(result.stdout, b"")

    def test_quit_from_help_restores_terminal(self):
        master, slave = pty.openpty()
        game = None
        try:
            original = terminal_state(slave)
            fcntl.ioctl(slave, termios.TIOCSWINSZ, struct.pack("HHHH", 34, 100, 0, 0))

            def wait_for(marker):
                end = time.monotonic() + 3
                collected = bytearray()
                while (remaining := end - time.monotonic()) > 0:
                    if not select.select([master], [], [], remaining)[0]:
                        break
                    collected.extend(os.read(master, 16384))
                    if marker in collected:
                        return
                self.fail(f"Screen did not render {marker!r}")

            with tempfile.TemporaryDirectory() as work:
                game = subprocess.Popen(
                    [GAME], cwd=work, stdin=slave, stdout=slave, stderr=slave,
                    env={**os.environ, "TERM": "xterm-256color", "TMPDIR": work},
                )
                try:
                    wait_for(b"How to play")
                    os.write(master, b"s\r")
                    wait_for(b"Press any key to go back")
                    os.write(master, b"q")
                    wait_for(b"\x1b[?1049l")
                    self.assertEqual(game.wait(timeout=3), 0)
                    self.assertEqual(terminal_state(slave), original)
                finally:
                    if game.poll() is None:
                        game.terminate()
                        try:
                            game.wait(timeout=2)
                        except subprocess.TimeoutExpired:
                            game.kill()
                            game.wait(timeout=2)
        finally:
            os.close(master)
            os.close(slave)


if __name__ == "__main__":
    unittest.main()

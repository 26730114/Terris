"""Linux/macOS PTY smoke checks. Run: make && python3 tests/test_terminal.py"""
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

GAME = Path(__file__).resolve().parents[1] / "tetris"


def terminal_state(fd):
    state = termios.tcgetattr(fd)
    state[3] &= ~getattr(termios, "PENDIN", 0x20000000)
    return state


def run(term):
    master, slave = pty.openpty()
    original = terminal_state(slave)

    def resize(cols, rows):
        fcntl.ioctl(slave, termios.TIOCSWINSZ, struct.pack("HHHH", rows, cols, 0, 0))

    def collect(seconds, until=None):
        output = bytearray()
        stop = time.monotonic() + seconds
        while time.monotonic() < stop:
            if select.select([master], [], [], max(0, stop - time.monotonic()))[0]:
                part = os.read(master, 16384)
                if not part:
                    break
                output.extend(part)
                if until is not None and until in output:
                    return bytes(output)
        return bytes(output)

    def wait_for(marker):
        assert marker in collect(3, marker), f"{term}: {marker!r} not rendered"

    def key(data):
        os.write(master, data)

    with tempfile.TemporaryDirectory() as scratch:
        resize(30, 15)
        game = subprocess.Popen(
            [GAME], cwd=scratch, stdin=slave, stdout=slave, stderr=slave,
            env={**os.environ, "TERM": term},
        )
        try:
            wait_for(b"Terminal too small")
            resize(44, 23)
            wait_for(b"How to play")
            resize(100, 34)
            wait_for(b"How to play")
            key(b"\r")
            wait_for(b"NEXT")
            for tail in (b"[D", b"OC"):
                collect(0.05)
                key(b"\x1b")
                time.sleep(0.04)  # Longer than one poll, shorter than the escape timeout.
                key(tail)
                result = collect(0.22)
                assert b"NEXT" in result, f"{term}: split arrow produced no redraw"
                assert b"PAUSED" not in result, f"{term}: split arrow opened Pause"
            key(b"\x1b")
            wait_for(b"PAUSED")
            key(b"p")
            wait_for(b"NEXT")
            key(b"c")
            wait_for(b"HOLD (used)")
            key(b"q")
            collect(3, b"\x1b[?1049l")
            assert game.wait(timeout=3) == 0
            assert terminal_state(slave) == original, f"{term}: termios not restored"
        finally:
            if game.poll() is None:
                game.terminate()
                game.wait(timeout=3)
            os.close(master)
            os.close(slave)


if __name__ == "__main__":
    for terminal in ("xterm-256color", "screen-256color", "vt100"):
        run(terminal)
        print(f"PASS {terminal}: resize, split arrows, Escape, Hold, quit/restore")

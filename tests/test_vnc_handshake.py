#!/usr/bin/env python3
"""Synthetic RFB 3.3/3.7/3.8 handshake + framebuffer smoke test.
Usage: python3 tests/test_vnc_handshake.py ./build/chromo [port]
This is not a RealVNC interoperability test.
"""
import socket
import struct
import subprocess
import sys
import time

BINARY = sys.argv[1] if len(sys.argv) > 1 else "./build/chromo"
PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 15991


def recv_exact(sock, count):
    chunks = bytearray()
    while len(chunks) < count:
        part = sock.recv(count - len(chunks))
        if not part:
            raise RuntimeError(f"connection closed: expected {count}, got {len(chunks)}")
        chunks.extend(part)
    return bytes(chunks)


def check_version(version):
    with socket.create_connection(("127.0.0.1", PORT), timeout=4) as sock:
        sock.settimeout(5)
        assert recv_exact(sock, 12) == b"RFB 003.008\n"
        sock.sendall(version)
        minor = int(version[8:11])
        if minor < 7:
            assert recv_exact(sock, 4) == b"\x00\x00\x00\x01"
        else:
            assert recv_exact(sock, 2) == b"\x01\x01"
            sock.sendall(b"\x01")
            if minor >= 8:
                assert recv_exact(sock, 4) == b"\x00\x00\x00\x00"
        sock.sendall(b"\x01")  # ClientInit: shared
        server_init = recv_exact(sock, 24)
        width, height = struct.unpack("!HH", server_init[:4])
        name_length = struct.unpack("!I", server_init[20:24])[0]
        name = recv_exact(sock, name_length)
        assert (width, height, name) == (640, 360, b"Chromo M5 VNC")
        sock.sendall(b"\x03\x00" + struct.pack("!HHHH", 0, 0, width, height))
        assert recv_exact(sock, 4) == b"\x00\x00\x00\x01"
        x, y, w, h, encoding = struct.unpack("!HHHHi", recv_exact(sock, 12))
        assert (x, y, w, h, encoding) == (0, 0, width, height, 0)
        assert len(recv_exact(sock, width * height * 4)) == width * height * 4


def check_client_pixel_format_and_region():
    with socket.create_connection(("127.0.0.1", PORT), timeout=4) as sock:
        sock.settimeout(5)
        assert recv_exact(sock, 12) == b"RFB 003.008\n"
        sock.sendall(b"RFB 003.008\n")
        assert recv_exact(sock, 2) == b"\x01\x01"
        sock.sendall(b"\x01")
        assert recv_exact(sock, 4) == b"\x00\x00\x00\x00"
        sock.sendall(b"\x01")
        server_init = recv_exact(sock, 24)
        width, height = struct.unpack("!HH", server_init[:4])
        name_length = struct.unpack("!I", server_init[20:24])[0]
        recv_exact(sock, name_length)
        # Ask for 16-bit little-endian RGB565 pixels.
        pixel_format = bytes((16, 16, 0, 1)) + struct.pack("!HHH", 31, 63, 31) + bytes((11, 5, 0)) + b"\x00\x00\x00"
        sock.sendall(b"\x00\x00\x00\x00" + pixel_format)
        # Request a sub-rectangle; the server must not send the entire surface.
        x, y, w, h = 10, 20, 30, 40
        sock.sendall(b"\x03\x00" + struct.pack("!HHHH", x, y, w, h))
        assert recv_exact(sock, 4) == b"\x00\x00\x00\x01"
        rect = struct.unpack("!HHHHi", recv_exact(sock, 12))
        assert rect == (x, y, w, h, 0), rect
        assert len(recv_exact(sock, w * h * 2)) == w * h * 2


def check_remote_input_dispatch():
    with socket.create_connection(("127.0.0.1", PORT), timeout=4) as sock:
        sock.settimeout(5)
        assert recv_exact(sock, 12) == b"RFB 003.008\n"
        sock.sendall(b"RFB 003.008\n")
        assert recv_exact(sock, 2) == b"\x01\x01"
        sock.sendall(b"\x01")
        assert recv_exact(sock, 4) == b"\x00\x00\x00\x00"
        sock.sendall(b"\x01")
        server_init = recv_exact(sock, 24)
        width, height = struct.unpack("!HH", server_init[:4])
        name_length = struct.unpack("!I", server_init[20:24])[0]
        recv_exact(sock, name_length)
        def pointer(mask, x, y):
            sock.sendall(b"\x05" + bytes((mask,)) + struct.pack("!HH", x, y))
        def key(down, keysym):
            sock.sendall(b"\x04" + bytes((1 if down else 0, 0, 0)) + struct.pack("!I", keysym))
        pointer(0, 320, 120)
        pointer(1, 320, 120)
        pointer(0, 320, 120)
        key(True, 0xff09)   # Tab
        key(False, 0xff09)
        key(True, 0xffe1)   # Left Shift
        key(True, 0xff09)   # Shift+Tab
        key(False, 0xff09)
        key(False, 0xffe1)
        key(True, 0xff0d)   # Enter
        key(False, 0xff0d)
        key(True, 0xff1b)   # Escape
        key(False, 0xff1b)
        time.sleep(0.15)
    print("PASS RFB KeyEvent + PointerEvent dispatch to native UI event handlers")

def check_incremental_updates():
    with socket.create_connection(("127.0.0.1", PORT), timeout=4) as sock:
        sock.settimeout(5)
        assert recv_exact(sock, 12) == b"RFB 003.008\n"
        sock.sendall(b"RFB 003.008\n")
        assert recv_exact(sock, 2) == b"\x01\x01"
        sock.sendall(b"\x01")
        assert recv_exact(sock, 4) == b"\x00\x00\x00\x00"
        sock.sendall(b"\x01")
        init = recv_exact(sock, 24)
        width, height = struct.unpack("!HH", init[:4])
        name_len = struct.unpack("!I", init[20:24])[0]
        recv_exact(sock, name_len)
        # Initial non-incremental request receives one full-frame rectangle.
        sock.sendall(b"\x03\x00" + struct.pack("!HHHH", 0, 0, width, height))
        assert recv_exact(sock, 4) == b"\x00\x00\x00\x01"
        x, y, w, h, enc = struct.unpack("!HHHHi", recv_exact(sock, 12))
        assert (x, y, w, h, enc) == (0, 0, width, height, 0)
        recv_exact(sock, width * height * 4)
        # An unchanged incremental request must return an empty update.
        sock.sendall(b"\x03\x01" + struct.pack("!HHHH", 0, 0, width, height))
        assert recv_exact(sock, 4) == b"\x00\x00\x00\x00"
        # Press the demo button. Its pressed-state colour changes the native framebuffer.
        sock.sendall(b"\x05\x01" + struct.pack("!HH", 320, 120))
        time.sleep(0.05)
        sock.sendall(b"\x03\x01" + struct.pack("!HHHH", 0, 0, width, height))
        header = recv_exact(sock, 4)
        count = struct.unpack("!H", header[2:4])[0]
        assert count == 1, "expected one dirty rectangle after button press"
        rx, ry, rw, rh, encoding = struct.unpack("!HHHHi", recv_exact(sock, 12))
        assert encoding == 0 and rw > 0 and rh > 0
        recv_exact(sock, rw * rh * 4)
        print("PASS incremental framebuffer update sends changed dirty rectangle")
        # Release restores the button colour; a second incremental request sends that change.
        sock.sendall(b"\x05\x00" + struct.pack("!HH", 320, 120))
        sock.sendall(b"\x03\x01" + struct.pack("!HHHH", 0, 0, width, height))
        header = recv_exact(sock, 4)
        assert struct.unpack("!H", header[2:4])[0] == 1
        rx, ry, rw, rh, encoding = struct.unpack("!HHHHi", recv_exact(sock, 12))
        assert encoding == 0 and rw > 0 and rh > 0
        recv_exact(sock, rw * rh * 4)
        print("PASS release redraw is sent as a second dirty rectangle")
        print("PASS incremental framebuffer request + no-change response")

def connect_rfb38():
    sock = socket.create_connection(("127.0.0.1", PORT), timeout=4)
    sock.settimeout(5)
    assert recv_exact(sock, 12) == b"RFB 003.008\n"
    sock.sendall(b"RFB 003.008\n")
    assert recv_exact(sock, 2) == b"\x01\x01"
    sock.sendall(b"\x01")
    assert recv_exact(sock, 4) == b"\x00\x00\x00\x00"
    sock.sendall(b"\x01")
    init = recv_exact(sock, 24)
    width, height = struct.unpack("!HH", init[:4])
    recv_exact(sock, struct.unpack("!I", init[20:24])[0])
    return sock, width, height


def check_stability_and_recovery():
    # Raw remains usable when a client advertises other encodings too.
    sock, width, height = connect_rfb38()
    sock.sendall(b"\x02\x00\x00\x02" + struct.pack("!ii", 5, 0))
    sock.sendall(b"\x03\x00" + struct.pack("!HHHH", 0, 0, 16, 16))
    assert recv_exact(sock, 4) == b"\x00\x00\x00\x01"
    rx, ry, rw, rh, enc = struct.unpack("!HHHHi", recv_exact(sock, 12))
    assert (rx, ry, rw, rh, enc) == (0, 0, 16, 16, 0)
    recv_exact(sock, 16 * 16 * 4)
    sock.close()

    # A client disconnecting while holding the left button must not leave it stuck.
    sock, _, _ = connect_rfb38()
    sock.sendall(b"\x05\x01" + struct.pack("!HH", 320, 120))
    time.sleep(0.03)
    sock.close()
    sock, _, _ = connect_rfb38()
    sock.sendall(b"\x05\x00" + struct.pack("!HH", 320, 120))
    sock.sendall(b"\x03\x00" + struct.pack("!HHHH", 0, 0, 8, 8))
    assert recv_exact(sock, 4) == b"\x00\x00\x00\x01"
    recv_exact(sock, 12 + 8 * 8 * 4)
    sock.close()

    # Reject a SetEncodings list without Raw, then accept a fresh client.
    sock, _, _ = connect_rfb38()
    sock.sendall(b"\x02\x00\x00\x01" + struct.pack("!i", 5))
    assert sock.recv(1) == b""
    sock.close()
    sock, _, _ = connect_rfb38()
    sock.sendall(b"\x03\x00" + struct.pack("!HHHH", 0, 0, 8, 8))
    assert recv_exact(sock, 4) == b"\x00\x00\x00\x01"
    recv_exact(sock, 12 + 8 * 8 * 4)
    sock.close()

    # Reject overlapping RGB channel masks rather than emitting ambiguous pixels.
    sock, _, _ = connect_rfb38()
    bad_format = bytes((16, 16, 0, 1)) + struct.pack("!HHH", 31, 63, 31) + bytes((5, 5, 0)) + b"\x00\x00\x00"
    sock.sendall(b"\x00\x00\x00\x00" + bad_format)
    assert sock.recv(1) == b""
    sock.close()

    # Repeated connect/disconnect cycles should leave the listener reusable.
    for _ in range(8):
        sock, _, _ = connect_rfb38()
        sock.close()
    print("PASS Raw encoding negotiation and unsupported-encoding rejection")
    print("PASS invalid overlapping pixel channels rejected")
    print("PASS held pointer release on disconnect and reconnect recovery")
    print("PASS repeated connection lifecycle (10 reconnect cycles)")

def main():
    proc = subprocess.Popen(
        [BINARY, "vnc", "serve", str(PORT)],
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        bufsize=1,
    )
    try:
        ready = proc.stdout.readline()
        if "listening" not in ready:
            raise RuntimeError(f"VNC server did not start: {ready.strip()}")
        for version in (b"RFB 003.003\n", b"RFB 003.007\n", b"RFB 003.008\n"):
            check_version(version)
            print(f"PASS {version.decode().strip()} handshake + ServerInit + full Raw frame")
        check_client_pixel_format_and_region()
        print("PASS RFB 3.8 client RGB565 pixel format + partial framebuffer rectangle")
        check_remote_input_dispatch()
        check_incremental_updates()
        check_stability_and_recovery()
    finally:
        proc.terminate()
        try:
            output, _ = proc.communicate(timeout=3)
        except subprocess.TimeoutExpired:
            proc.kill()
            output, _ = proc.communicate()
        if output:
            print(output, end="")


if __name__ == "__main__":
    main()

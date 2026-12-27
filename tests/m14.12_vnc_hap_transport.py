#!/usr/bin/env python3
"""M14.12 HAP-to-VNC transport gate; does not claim original ArkUI rendering."""
import os, select, signal, socket, struct, subprocess, sys, time

binary = os.path.abspath(sys.argv[1])
hap = os.path.abspath(sys.argv[2])
with socket.socket() as probe:
    probe.bind(("127.0.0.1", 0))
    port = probe.getsockname()[1]
proc = subprocess.Popen([binary, "vnc", "serve-hap", hap, str(port)],
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       text=True, bufsize=1)
logs = []
stdout_buffer = ""
def read_until(marker, timeout=8):
    global stdout_buffer
    deadline = time.time() + timeout
    while time.time() < deadline:
        if marker in stdout_buffer:
            logs.extend(stdout_buffer.splitlines())
            return
        ready, _, _ = select.select([proc.stdout], [], [], 0.2)
        if ready:
            chunk = os.read(proc.stdout.fileno(), 4096).decode(errors="replace")
            if not chunk:
                break
            stdout_buffer += chunk
    logs.extend(stdout_buffer.splitlines())
    raise AssertionError("server did not report " + marker + ": " + " | ".join(logs))

def recv_exact(sock, count):
    out = bytearray()
    while len(out) < count:
        part = sock.recv(count-len(out))
        if not part:
            raise AssertionError("unexpected EOF")
        out.extend(part)
    return bytes(out)

def connect_and_check():
    sock = socket.create_connection(("127.0.0.1", port), timeout=4)
    sock.settimeout(5)
    assert recv_exact(sock, 12) == b"RFB 003.008\n"
    sock.sendall(b"RFB 003.008\n")
    assert recv_exact(sock, 2) == b"\x01\x01"
    sock.sendall(b"\x01")
    assert recv_exact(sock, 4) == b"\0\0\0\0"
    sock.sendall(b"\x01")
    header = recv_exact(sock, 24)
    width, height = struct.unpack("!HH", header[:4])
    name_len = struct.unpack("!I", header[20:24])[0]
    name = recv_exact(sock, name_len)
    assert (width, height) == (640, 360)
    assert name == b"Chromo Calc Demo Compatibility Renderer", name
    sock.sendall(b"\x03\x00" + struct.pack("!HHHH", 0, 0, width, height))
    update = recv_exact(sock, 4)
    assert update == b"\0\0\0\1"
    rx, ry, rw, rh, encoding = struct.unpack("!HHHHi", recv_exact(sock, 12))
    assert (rx, ry, rw, rh, encoding) == (0, 0, width, height, 0)
    pixels = recv_exact(sock, width*height*4)
    assert any(pixels), "framebuffer unexpectedly blank"
    return sock, width, height

try:
    read_until("listening on 127.0.0.1:")
    first, w, h = connect_and_check()
    # Exercise the RFB keyboard and pointer event paths, then request another frame.
    first.sendall(b"\x04\x01\x00\x00" + struct.pack("!I", 0x41))
    first.sendall(b"\x05\x01" + struct.pack("!HH", 320, 320))
    first.sendall(b"\x05\x00" + struct.pack("!HH", 320, 320))
    first.sendall(b"\x03\x00" + struct.pack("!HHHH", 0, 0, w, h))
    assert recv_exact(first, 4) == b"\0\0\0\1"
    rect = struct.unpack("!HHHHi", recv_exact(first, 12))
    assert rect[2] > 0 and rect[3] > 0 and rect[4] == 0
    recv_exact(first, rect[2]*rect[3]*4)
    first.close()
    second, _, _ = connect_and_check()
    second.close()
    print("PASS M14.12 Calc Demo compatibility renderer starts on RFB 3.8")
    print("PASS 640x360 framebuffer update received")
    print("PASS remote key and pointer packets accepted")
    print("PASS disconnect and reconnect")
    print("BOUNDARY: source-compatible native calculator UI; original HAP ArkTS execution remains unaccepted")
finally:
    proc.send_signal(signal.SIGTERM)
    try:
        proc.wait(timeout=3)
    except subprocess.TimeoutExpired:
        proc.kill(); proc.wait(timeout=3)

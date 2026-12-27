#!/usr/bin/env python3
"""Real RFB client against `chromo vnc serve` (Chromo's own demo UI, not ArkUI).
Usage: m17.11_vnc_idle_shutdown.py <chromo-binary>"""
import signal, socket, struct, subprocess, sys, time

failures = []
def check(name, ok):
    print(('PASS ' if ok else 'FAIL ') + name)
    if not ok: failures.append(name)

class Client:
    def __init__(self, port):
        for _ in range(100):
            try: self.s = socket.create_connection(('127.0.0.1', port), 1); break
            except OSError: time.sleep(.05)
        else: raise SystemExit('server did not listen')
        self.s.settimeout(3)
        self.recv(12); self.s.sendall(b'RFB 003.008\n')
        self.recv(2); self.s.sendall(b'\x01'); self.recv(4)
        self.s.sendall(b'\x01'); head = self.recv(24)
        self.w, self.h = struct.unpack('!HH', head[:4])
        self.recv(struct.unpack('!I', head[20:])[0])
    def recv(self, n):
        data = b''
        while len(data) < n:
            part = self.s.recv(n - len(data))
            if not part: raise EOFError
            data += part
        return data
    def request(self, incremental):
        self.s.sendall(struct.pack('!BBHHHH', 3, incremental, 0, 0, self.w, self.h))
    def update(self, timeout=3):
        """Return the number of pixels received, or None if no reply arrives."""
        self.s.settimeout(timeout)
        try: head = self.recv(4)
        except socket.timeout: return None
        finally: self.s.settimeout(3)
        total = 0
        for _ in range(struct.unpack('!H', head[2:])[0]):
            _x, _y, w, h, _e = struct.unpack('!HHHHi', self.recv(12))
            self.recv(w * h * 4); total += w * h
        return total
    def pointer(self, mask, x, y): self.s.sendall(struct.pack('!BBHH', 5, mask, x, y))

sock = socket.socket(); sock.bind(('127.0.0.1', 0)); port = sock.getsockname()[1]; sock.close()
server = subprocess.Popen([sys.argv[1], 'vnc', 'serve', str(port)], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
try:
    c = Client(port)
    c.request(0); check('full frame', c.update() == c.w * c.h)
    c.request(1); first = c.update(0.6)
    check('idle incremental request is held, not answered empty', first is None)
    # sweep the pointer and press until the demo button redraws
    changed = 0
    for y in range(20, c.h, 8):
        if first is not None: c.request(1)
        c.pointer(0, c.w // 2, y); c.pointer(1, c.w // 2, y)
        changed = c.update(0.2)
        c.pointer(0, c.w // 2, y)
        first = changed
        if changed: break
    check('pointer input changes the frame', bool(changed))
    c.s.close()
    c = Client(port); c.request(0); check('reconnect', c.update() == c.w * c.h)
    server.send_signal(signal.SIGINT)
    try: rc = server.wait(3)
    except subprocess.TimeoutExpired: rc = None
    check('Ctrl+C exits 0 with a client connected', rc == 0)
finally:
    if server.poll() is None: server.kill(); server.wait()
print('failures: %d' % len(failures))
sys.exit(1 if failures else 0)

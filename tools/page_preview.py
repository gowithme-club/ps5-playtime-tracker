#!/usr/bin/env python3
"""The tile's page (assets/page.html) off the console, with a stub /state.

    python3 tools/page_preview.py [port]     # 7532, or the next free one

Open the address it prints: the page sits in a 1540x700 frame, the console
browser's window, scaled to fit, with links to every state (welcome, code,
stopped, connecting, stuck, linked, late, bare, offline, down; add &nick=Name for
linked, &lang=de for another language, as the console's browser would report
it). /page is the page alone. The profile's QR code is a real one, made by
the payload's own encoder (needs cc); the pairing codes are stand-ins that
only fill the space. The page asks /state without its query, so the state is read from
Referer."""

import calendar
import json
import time
import os
import subprocess
import sys
import tempfile
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlparse

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
PAGE = os.path.join(ROOT, "assets", "page.html")
PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 7532
# The footer's notifications switch, as the payload keeps it.
POPUPS = True
AUTOLOAD = True
REPORT = False


def fake_qr(n=29):
    # A pattern with the three finder squares, close enough for layout.
    rows = []
    for y in range(n):
        r = ""
        for x in range(n):
            finder = any(
                ox <= x < ox + 7 and oy <= y < oy + 7 and (x - ox in (0, 6) or y - oy in (0, 6) or (2 <= x - ox <= 4 and 2 <= y - oy <= 4))
                for ox, oy in ((0, 0), (n - 7, 0), (0, n - 7))
            )
            near = any(ox - 1 <= x <= ox + 7 and oy - 1 <= y <= oy + 7 for ox, oy in ((0, 0), (n - 7, 0), (0, n - 7)))
            r += "1" if finder or (not near and (x * 7 + y * 13 + x * y) % 5 < 2) else "0"
        rows.append(r)
    return rows


QR_SOURCE = r"""
#include <stdio.h>
#include "qrcodegen.h"
int main(int argc, char **argv)
{
	uint8_t qr[qrcodegen_BUFFER_LEN_MAX], tmp[qrcodegen_BUFFER_LEN_MAX];
	if(argc < 2 || !qrcodegen_encodeText(argv[1], tmp, qr, qrcodegen_Ecc_MEDIUM, 1, 40, qrcodegen_Mask_AUTO, 1)) return 1;
	int size = qrcodegen_getSize(qr);
	for(int y = 0; y < size; y++, putchar('\n'))
		for(int x = 0; x < size; x++) putchar(qrcodegen_getModule(qr, x, y) ? '1' : '0');
	return 0;
}
"""
QR_CACHE = {}


def real_qr(text):
    # The code the payload itself would draw for this text (src/web.h), so a
    # screenshot's code opens the page it names. Without a compiler, a stand-in.
    if text not in QR_CACHE:
        lib = os.path.join(ROOT, "third_party", "qrcodegen")
        tool = os.path.join(tempfile.gettempdir(), "gowithme-page-preview-qr")
        try:
            if not os.path.exists(tool):
                subprocess.run(["cc", "-O1", "-I" + lib, "-o", tool, "-x", "c", "-", "-x", "none",
                                os.path.join(lib, "qrcodegen.c")], input=QR_SOURCE.encode(), check=True)
            QR_CACHE[text] = subprocess.run([tool, text], capture_output=True, check=True).stdout.decode().split()
        except (OSError, subprocess.CalledProcessError):
            QR_CACHE[text] = fake_qr(33)
    return QR_CACHE[text]


def state_for(q):
    s = q.get("state", ["code"])[0]
    nick = q.get("nick", ["Example"])[0]
    v = {"version": "1.6.0", "popups": POPUPS, "autoload": AUTOLOAD}
    # The sample profile of the README's screenshots: its totals and its
    # three latest games, on the days its page shows.
    recent = [{"name": name, "seconds": seconds, "ago": int(time.time() - calendar.timegm(day + (20, 30, 0)))}
              for name, seconds, day in (("Dave the Diver", 6720, (2026, 12, 4)), ("It Takes Two", 5640, (2026, 11, 21)),
                                         ("Lies of P", 7800, (2026, 11, 6)))]
    if s in ("code", "welcome"):
        v.update(state="code", code="217301", qr=fake_qr(), codeLeft=581)
        if s == "welcome":
            v.update(welcome=True)
    elif s in ("linked", "late"):
        v.update(state="linked", syncAgo=40 if s == "linked" else 900, queued=0 if s == "linked" else 12,
                 profileUrl="https://gowithme.club/" + nick, profileQr=real_qr("https://gowithme.club/" + nick),
                 recorded={"seconds": 748800, "games": 5, "trophies": 121}, recent=recent)
    elif s == "bare":
        v.update(state="linked", syncAgo=-1, queued=0)
    elif s == "history":
        # A first run: linked a moment ago, the console's past play still on its way.
        v.update(state="linked", syncAgo=5, queued=0, history=40,
                 profileUrl="https://gowithme.club/" + nick, profileQr=real_qr("https://gowithme.club/" + nick))
    elif s == "update":
        v.update(state="linked", syncAgo=40, queued=0, latest="1.3.1",
                 profileUrl="https://gowithme.club/" + nick, profileQr=real_qr("https://gowithme.club/" + nick),
                 recorded={"seconds": 748800, "games": 5, "trophies": 121}, recent=recent)
    elif s in ("claim", "claiming"):
        v.update(state="claim", profile=q.get("profile", ["Mira"])[0], syncAgo=20, queued=0,
                 recorded={"seconds": 0, "games": 0, "trophies": 0})
        if s == "claim":
            v.update(code="042137", qr=fake_qr())
    elif s == "stuck":
        v.update(state="connecting", error="trophy1")
    elif s == "offline":
        v.update(state=s, error="net 2")
    else:
        v.update(state=s)
    # "Send a report" answers as &report= says: sent (the default), failed or sending.
    if REPORT:
        how = q.get("report", ["sent"])[0]
        v.update(report={"sent": {"state": how, "code": "K7MRX"}, "failed": {"state": how, "error": "net 2"}}.get(how, {"state": how}))
    return v


STATES = ["welcome", "code", "stopped", "connecting", "stuck", "linked", "late", "bare", "history", "update", "claim", "claiming", "offline", "down"]


def frame(query):
    q = parse_qs(query)
    current = q.get("state", ["code"])[0]
    lang = "".join(f"&lang={l}" for l in q.get("lang", [])[:1])
    links = "".join(
        f'<a href="/?state={s}{lang}"{" class=on" if s == current else ""}>{s}</a>' for s in STATES
    )
    return f"""<!doctype html><meta charset="utf-8"><title>tile page preview</title>
<style>
  html, body {{ margin: 0; height: 100%; background: #0b0c0d; color: #9a9ea3; font: 13px -apple-system, system-ui, sans-serif; }}
  nav {{ position: fixed; top: 0; left: 0; right: 0; height: 36px; display: flex; align-items: center; gap: 4px; padding: 0 12px; }}
  nav a {{ color: inherit; text-decoration: none; padding: 4px 8px; border-radius: 6px; }}
  nav a.on, nav a:hover {{ background: #202225; color: #f2f3f4; }}
  nav span {{ margin-left: auto; white-space: nowrap; }}
  .stage {{ position: fixed; top: 36px; left: 0; right: 0; bottom: 0; overflow: hidden; }}
  iframe {{ position: absolute; left: 50%; top: 50%; width: 1540px; height: 700px; border: 0; border-radius: 10px; background: #16181a; }}
</style>
<nav>{links}<span>1540×700, the console's browser window</span></nav>
<div class="stage"><iframe src="/page?{query or 'state=code'}"></iframe></div>
<script>
  var f = document.querySelector("iframe"), st = document.querySelector(".stage");
  function fit() {{ f.style.transform = "translate(-50%, -50%) scale(" + Math.min(1, st.clientWidth / 1560, st.clientHeight / 720) + ")"; }}
  addEventListener("resize", fit); fit();
</script>"""


class Handler(BaseHTTPRequestHandler):
    def send(self, code, kind, body):
        self.send_response(code)
        self.send_header("Content-Type", kind)
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        url = urlparse(self.path)
        if url.path == "/":
            self.send(200, "text/html; charset=utf-8", frame(url.query).encode())
        elif url.path == "/page":
            with open(PAGE, "rb") as f:
                page = f.read()
            lang = parse_qs(url.query).get("lang", [""])[0]
            if lang:
                shim = f'<script>Object.defineProperty(navigator, "language", {{ get: function () {{ return {json.dumps(lang)}; }} }});</script>'
                page = page.replace(b"<script>", shim.encode() + b"<script>", 1)
            self.send(200, "text/html; charset=utf-8", page)
        elif url.path == "/state":
            ref = parse_qs(urlparse(self.headers.get("Referer", "")).query)
            self.send(200, "application/json", json.dumps(state_for(ref)).encode())
        elif url.path == "/help":
            self.send(200, "application/json", json.dumps({"telegram": fake_qr(), "discord": fake_qr(), "github": fake_qr(33)}).encode())
        else:
            self.send(404, "text/plain", b"")

    def do_POST(self):
        global POPUPS, AUTOLOAD, REPORT
        url = urlparse(self.path)
        if url.path == "/report":
            REPORT = True
        if url.path == "/popups":
            on = parse_qs(url.query).get("on", [""])[0]
            if on not in ("0", "1"):
                return self.send(400, "text/plain", b"")
            POPUPS = on == "1"
        if url.path == "/autoload":
            on = parse_qs(url.query).get("on", [""])[0]
            if on not in ("0", "1"):
                return self.send(400, "text/plain", b"")
            AUTOLOAD = on == "1"
        self.send(202, "application/json", b"{}")

    def log_message(self, *args):
        pass


# A busy port is usually another copy of this preview: take the next one.
for port in range(PORT, PORT + 20):
    try:
        server = ThreadingHTTPServer(("127.0.0.1", port), Handler)
    except OSError:
        continue
    print(f"http://localhost:{port}/?state=code", flush=True)
    server.serve_forever()
sys.exit(f"no free port from {PORT} to {PORT + 19}")

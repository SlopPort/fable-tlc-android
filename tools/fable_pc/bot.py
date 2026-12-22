"""Fable PC bot: drives Fable.exe with scancode input and captures screenshots.

Usage examples (Fable must be the foreground window for input to land):
  python bot.py launch                 # start Fable.exe and wait for its window
  python bot.py run w:1.5 lclick:0.1 shot:out   # raw action list
  python bot.py routine punch 6        # named routine with argument
  python bot.py state                  # is Fable running / foreground?

Actions: <key>:<seconds> holds a key; lclick:<s>, rclick:<s>; wait:<s>;
shot:<name> saves <name>.png in the current directory.
Keys: w a s d e q f r tab space enter esc shift ctrl 1 2 3.
"""
import ctypes, os, subprocess, sys, time
from ctypes import wintypes

GAME_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
WINDOW = "Fable - The Lost Chapters "  # real game window has a trailing space; the one without it is a 0x0 helper
u = ctypes.windll.user32

class KI(ctypes.Structure):
    _fields_ = [("wVk", wintypes.WORD), ("wScan", wintypes.WORD), ("dwFlags", wintypes.DWORD),
                ("time", wintypes.DWORD), ("dwExtraInfo", ctypes.c_size_t)]
class MI(ctypes.Structure):
    _fields_ = [("dx", wintypes.LONG), ("dy", wintypes.LONG), ("mouseData", wintypes.DWORD),
                ("dwFlags", wintypes.DWORD), ("time", wintypes.DWORD), ("dwExtraInfo", ctypes.c_size_t)]
class _U(ctypes.Union):
    _fields_ = [("ki", KI), ("mi", MI)]
class INPUT(ctypes.Structure):
    _fields_ = [("type", wintypes.DWORD), ("u", _U)]

SC = {'w': 0x11, 'a': 0x1e, 's': 0x1f, 'd': 0x20, 'e': 0x12, 'q': 0x10, 'f': 0x21, 'r': 0x13,
      'tab': 0x0f, 'space': 0x39, 'enter': 0x1c, 'esc': 0x01, 'shift': 0x2a, 'ctrl': 0x1d,
      '1': 2, '2': 3, '3': 4}

def _send(i):
    u.SendInput(1, ctypes.byref(i), ctypes.sizeof(INPUT))

def key(name, down):
    i = INPUT(); i.type = 1
    i.u.ki = KI(0, SC[name], 0x8 | (0 if down else 0x2), 0, 0)  # KEYEVENTF_SCANCODE (DirectInput reads scancodes)
    _send(i)

def mouse(flag, dx=0, dy=0):
    i = INPUT(); i.type = 0; i.u.mi = MI(dx, dy, 0, flag, 0, 0); _send(i)

# HOOK mode (default): input_hook.js inside Fable reads this file, no window focus needed.
CTRL = os.path.join(os.environ.get('TEMP', '.'), 'fable_bot_keys.txt')
HOOK = os.environ.get('FABLE_BOT_SENDINPUT') is None
held = set()

def _ctrl():
    with open(CTRL, 'w') as f: f.write(','.join(sorted(held)))

VK = {'w': 0x57, 'a': 0x41, 's': 0x53, 'd': 0x44, 'e': 0x45, 'q': 0x51, 'f': 0x46, 'r': 0x52, 'tab': 0x09, 'space': 0x20,
      'enter': 0x0D, 'esc': 0x1B, 'shift': 0x10, 'ctrl': 0x11, '1': 0x31, '2': 0x32, '3': 0x33}

def _post_key(name, down):
    """Window-message input for menus/frontend, which do not read DirectInput. Works without focus."""
    h = fable_window()
    if not h: return
    lp = 1 | (SC[name] << 16) | (0 if down else 0xC0000000)
    u.PostMessageW(h, 0x100 if down else 0x101, VK[name], lp)

def hold(name, s):
    if HOOK:
        held.add('%x' % SC[name]); _ctrl(); _post_key(name, True); time.sleep(s)
        held.discard('%x' % SC[name]); _ctrl(); _post_key(name, False); time.sleep(0.15); return
    key(name, True); time.sleep(s); key(name, False); time.sleep(0.15)

def click(button, s):
    if HOOK:
        b = 'lmb' if button == 'l' else 'rmb'; h = fable_window()
        held.add(b); _ctrl(); u.PostMessageW(h, 0x201 if button == 'l' else 0x204, 1, 0); time.sleep(max(s, 0.1))
        held.discard(b); _ctrl(); u.PostMessageW(h, 0x202 if button == 'l' else 0x205, 0, 0); return
    down, up = (0x2, 0x4) if button == 'l' else (0x8, 0x10)
    mouse(down); time.sleep(s); mouse(up)

def look(dx, dy=0):
    if HOOK:
        t = {'mx=%d' % dx, 'my=%d' % dy}; held.update(t); _ctrl(); time.sleep(0.06); held.difference_update(t); _ctrl(); time.sleep(0.06); return
    mouse(0x1, dx, dy)  # relative mouse move = camera turn

def shot(name):
    """Saves the current frame. HOOK mode: capture_hook.js dumps the D3D9 back buffer (works in background)."""
    from PIL import Image
    if HOOK:
        tmp = os.environ.get('TEMP', '.'); out = os.path.join(tmp, 'fable_bot_shot.bmp'); req = os.path.join(tmp, 'fable_bot_shot.req')
        if os.path.exists(out): os.remove(out)
        open(req, 'w').close()
        for _ in range(100):
            time.sleep(0.05)
            if os.path.exists(out) and not os.path.exists(req):
                time.sleep(0.1); Image.open(out).convert('RGB').save(name + ".png"); return
        print("capture hook did not answer"); return
    h = fable_window()
    if not h:
        from PIL import ImageGrab; ImageGrab.grab().save(name + ".png"); return
    r = wintypes.RECT(); u.GetClientRect(h, ctypes.byref(r)); w, hh = r.right, r.bottom
    g = ctypes.windll.gdi32; hdc = u.GetDC(h); mdc = g.CreateCompatibleDC(hdc); bmp = g.CreateCompatibleBitmap(hdc, w, hh)
    g.SelectObject(mdc, bmp); u.PrintWindow(h, mdc, 3)  # PW_CLIENTONLY | PW_RENDERFULLCONTENT
    buf = ctypes.create_string_buffer(w * hh * 4)
    class BIH(ctypes.Structure):
        _fields_ = [("biSize", wintypes.DWORD), ("biWidth", wintypes.LONG), ("biHeight", wintypes.LONG), ("biPlanes", wintypes.WORD),
                    ("biBitCount", wintypes.WORD), ("biCompression", wintypes.DWORD), ("biSizeImage", wintypes.DWORD),
                    ("a", wintypes.LONG), ("b", wintypes.LONG), ("c", wintypes.DWORD), ("d", wintypes.DWORD)]
    bi = BIH(ctypes.sizeof(BIH), w, -hh, 1, 32, 0, 0, 0, 0, 0, 0)
    g.GetDIBits(mdc, bmp, 0, hh, buf, ctypes.byref(bi), 0)
    Image.frombuffer('RGBA', (w, hh), buf, 'raw', 'BGRA', 0, 1).convert('RGB').save(name + ".png")
    g.DeleteObject(bmp); g.DeleteDC(mdc); u.ReleaseDC(h, hdc)

def fable_window():
    return u.FindWindowW(None, WINDOW)

def is_foreground():
    h = fable_window()
    return bool(h) and u.GetForegroundWindow() == h

def run(actions):
    for a in actions:
        n, v = a.split(':', 1)
        if n == 'shot': shot(v)
        elif n == 'wait': time.sleep(float(v))
        elif n == 'lclick': click('l', float(v))
        elif n == 'rclick': click('r', float(v))
        elif n == 'look': look(*[int(x) for x in v.split('/')])  # look:<dx> or look:<dx>/<dy>
        else: hold(n, float(v))

ROUTINES = {
    # repeated attacks on whatever is in front of the hero
    'punch': lambda n=6: run(['lclick:0.1', 'wait:0.7'] * int(n)),
    # walk forward n seconds
    'walk': lambda n=2: run([f'w:{n}']),
    # turn camera by n mouse units
    'turn': lambda n=300: run([f'look:{n}']),
    # skip dialogue / cutscene text
    'skip': lambda n=5: run(['space:0.1', 'wait:0.5'] * int(n)),
}

def press_dialog_button(title, label):
    """Clicks a button in a Fable dialog (e.g. the crash-recovery "Fable - Warning") with BM_CLICK; no focus needed."""
    h = u.FindWindowW(None, title)
    if not h: return False
    found = []
    P = ctypes.WINFUNCTYPE(ctypes.c_bool, wintypes.HWND, wintypes.LPARAM)
    def cb(c, l):
        t = ctypes.create_unicode_buffer(200); u.GetWindowTextW(c, t, 200)
        if t.value == label: found.append(c)
        return True
    u.EnumChildWindows(h, P(cb), 0)
    for c in found: u.SendMessageW(c, 0xF5, 0, 0)
    return bool(found)

def launch():
    if fable_window():
        print("already running"); return
    open(CTRL, 'w').close()
    subprocess.Popen([os.path.join(GAME_DIR, "Fable.exe")], cwd=GAME_DIR)
    for _ in range(60):
        time.sleep(1)
        press_dialog_button("Fable - Warning", "Continue Anyway")
        if fable_window() and not u.FindWindowW(None, "Fable - Warning"):
            print("window up"); return
    print("window not found")

def start_suspended():
    """Creates Fable.exe suspended in the game folder; attach Frida + fable_hooks.js, then call resume <pid>."""
    open(CTRL, 'w').close()
    class SI(ctypes.Structure):
        _fields_ = [("cb", wintypes.DWORD)] + [("r%d" % i, ctypes.c_void_p) for i in range(3)] +                    [("d%d" % i, wintypes.DWORD) for i in range(8)] + [("w1", wintypes.WORD), ("w2", wintypes.WORD)] +                    [("h%d" % i, ctypes.c_void_p) for i in range(4)]
    class PI(ctypes.Structure):
        _fields_ = [("hProcess", wintypes.HANDLE), ("hThread", wintypes.HANDLE), ("pid", wintypes.DWORD), ("tid", wintypes.DWORD)]
    si = SI(); si.cb = ctypes.sizeof(SI); pi = PI()
    exe = os.path.join(GAME_DIR, "Fable.exe")
    ok = ctypes.windll.kernel32.CreateProcessW(exe, None, None, None, False, 0x4, None, GAME_DIR, ctypes.byref(si), ctypes.byref(pi))
    print(pi.pid if ok else "CreateProcess failed")

def resume(pid):
    h = ctypes.windll.kernel32.OpenProcess(0x1F0FFF, False, int(pid))
    print(ctypes.windll.ntdll.NtResumeProcess(h))
    for _ in range(25):
        time.sleep(1)
        press_dialog_button("Fable - Warning", "Continue Anyway")

if __name__ == '__main__':
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'state'
    if cmd == 'launch': launch()
    elif cmd == 'start': start_suspended()
    elif cmd == 'resume': resume(sys.argv[2])
    elif cmd == 'run': run(sys.argv[2:])
    elif cmd == 'routine': ROUTINES[sys.argv[2]](*sys.argv[3:])
    else: print({'running': bool(fable_window()), 'foreground': is_foreground()})

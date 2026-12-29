"""Builds the tournament table (table.exe): the four engines of ../ezio, ../toph, ../azula and ../kilo in one program.

It copies the headers to gen/ with small hooks (combat damage and the tax of Propaganda; the opening hand of Toph) and writes the four
final lists to work/ in the format each engine reads. Run it after changing an engine or a list ("Run Python File", no arguments)."""
import re, subprocess, sys, time, unicodedata
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

H = Path(__file__).resolve().parent
S, R = H.parent, H.parents[3]
sys.path.insert(0, str(S))
from build import VCVARS

LISTS = {"ezio": "ezio-auditore-da-firenze", "toph": "toph-the-first-metalbender", "azula": "fire-lord-azula", "kilo": "spanish-deck"}
HOOKS = {
    "ezio/eng3.h": [("s.mph=3; combat0(s,extra); s.mph=0;", "s.mph=3; TAXIN combat0(s,extra); TAXOUT s.mph=0;")],
    "azula/turn.h": [("static void combat(State&s,int extra){", "static void combatX(State&s,int extra);static void combat(State&s,int extra){TAXIN combatX(s,extra);TAXOUT}\nstatic void combatX(State&s,int extra){")],
    "kilo/pilot.h": [("static void doCombat(State&s){", "static void doCombatX(State&s);static void doCombat(State&s){TAXIN doCombatX(s);TAXOUT}\nstatic void doCombatX(State&s){")],
    "toph/pilot.h": [("static void combat(State&s,bool reg=true){", "static void combatX(State&s,bool reg);static void combat(State&s,bool reg=true){TAXIN combatX(s,reg);TAXOUT}\nstatic void combatX(State&s,bool reg){"),
                     (" for(s.turn=1;s.turn<=G.par.cap&&!s.won&&!s.dead;s.turn++){", " if(OPENOUT){*OPENOUT=s;Rec r0;memset(&r0,0,sizeof r0);return r0;}\n for(s.turn=1;s.turn<=G.par.cap&&!s.won&&!s.dead;s.turn++){")],
}


def cards(deck):
    out = []
    for line in (R / "decks/phase2" / f"{LISTS[deck]}.txt").read_text(encoding="utf-8").splitlines():
        m = re.match(r"(\d+) (.+)", line)
        if m:
            out += [m[2].split(" (")[0]] * int(m[1])
    assert len(out) == 100, (deck, len(out))
    return out[1:]  # the commander is the first card


def prepare():
    (H / "work").mkdir(exist_ok=True)
    for deck in LISTS:
        (H / "gen" / deck).mkdir(parents=True, exist_ok=True)
        for f in (S / deck).glob("*.h"):
            text = f.read_text(encoding="utf-8")
            for a, b in HOOKS.get(f"{deck}/{f.name}", []):
                assert text.count(a) == 1, (f.name, a, text.count(a))
                text = text.replace(a, b)
            (H / "gen" / deck / f.name).write_text(text, encoding="utf-8", newline="\n")
        if deck in ("azula", "kilo"):  # sim.cpp holds the reader of the list; its main stays inside the namespace
            text = (S / deck / "sim.cpp").read_text(encoding="utf-8")
            (H / "gen" / deck / "sim.inc").write_text(text, encoding="utf-8", newline="\n")
        c, one = cards(deck), (lambda n: n.split(" // ")[0])
        fold = lambda n: unicodedata.normalize("NFKD", n.replace("\ua789", ":")).encode("ascii", "ignore").decode()
        if deck == "ezio":
            text = "\n".join(fold(one(n)) for n in c)
        elif deck == "toph":
            names = re.findall(r'^\s*X\((\w+),"([^"]+)"', (S / "toph/cards.h").read_text(encoding="utf-8"), re.M)
            ids = {n: i for i, (_, n) in enumerate(names)}
            text = " ".join(str(ids[n] if n in ids else ids[one(n)]) for n in c)
        else:
            text = "\n".join("1 " + one(n) for n in c)
        (H / "work" / f"{deck}.txt").write_text(text + "\n", encoding="utf-8", newline="\n")


def cl(args):
    bat = H / "work" / f"b_{abs(hash(args))}.bat"
    bat.write_text(f'@echo off\ncall "{VCVARS}" >nul\ncd /d "{H}"\ncl /nologo /std:c++17 /EHsc /O2 /utf-8 {args}\n', encoding="ascii")
    run = subprocess.run(["cmd", "/c", str(bat)], capture_output=True, text=True, errors="replace")
    bat.unlink()
    if run.returncode:
        print("\n".join(l for l in run.stdout.splitlines() if "error" in l or "LNK" in l)[:3500], flush=True)
    return run.returncode


if __name__ == "__main__":
    t = time.time()
    prepare()
    units = ["seat_ezio", "seat_toph", "seat_azula", "seat_kilo", "main"]
    with ThreadPoolExecutor(5) as pool:
        bad = list(pool.map(lambda u: cl(f"/c {u}.cpp /Fo:work\\{u}.obj"), units))
    print("compiled" if not any(bad) else f"FAILED {bad}", f"{time.time() - t:.0f} s", flush=True)
    if any(bad):
        sys.exit(1)
    sys.exit(cl("/Fe:table.exe " + " ".join(f"work\\{u}.obj" for u in units)) or print("built table.exe"))

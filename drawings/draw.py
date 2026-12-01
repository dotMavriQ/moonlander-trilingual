"""Draw the Moonlander layout as SVGs with keymap-drawer (Linear: DOT-35).

    ../out/keymap.json  (qmk c2json of layout/keymap.c, made by `ml draw`)
 -> keymap.yaml         (keymap parse, with config.yaml's labels)
 -> <layer>.svg         (keymap draw, one per layer, plus all.svg)

Layer keys are coloured like the board lights them: on Primary the keys that lead to
Symbols are orange and Ö (hold) is pink; on the other layers the way back is teal.
"""
import json
import subprocess
import sys
from pathlib import Path

import yaml

HERE = Path(__file__).resolve().parent
BIN = HERE.parent / ".venv" / "bin" / "keymap"
NAMES = ["Primary", "Symbols", "Layer 2"]

raw = json.loads((HERE.parent / "out" / "keymap.json").read_text())["layers"]
parsed = subprocess.run(
    [BIN, "-c", HERE / "config.yaml", "parse", "-q", HERE.parent / "out" / "keymap.json", "-l", *NAMES],
    check=True, capture_output=True, text=True).stdout
km = yaml.safe_load(parsed)
# The physical layout from our own QMK checkout, so drawing needs no network.
km["layout"] = {"qmk_info_json": str(HERE.parent / "qmk_firmware/keyboards/zsa/moonlander/reva/keyboard.json"),
                "layout_name": "LAYOUT_moonlander"}
layers = km["layers"]

def target(code: str):
    for prefix in ("TG(", "MO(", "LT("):
        if code.startswith(prefix):
            return int(code[len(prefix)].strip())
    return None

def mark(key, cls):
    key = {"t": key} if isinstance(key, str) else dict(key)
    key["type"] = cls
    return key

# Hold labels: keymap-drawer leaves mod-tap holds as MOD_LCTL etc.
MODS = {"MOD_LCTL": "Ctrl", "MOD_RCTL": "Ctrl", "MOD_LALT": "Alt", "MOD_LGUI": "Super", "MOD_RSFT": "Shift"}
for name in NAMES:
    for i, key in enumerate(layers[name]):
        if isinstance(key, dict) and key.get("h") in MODS:
            layers[name][i] = {**key, "h": MODS[key["h"]]}

cls_for = {0: "to-primary", 1: "to-symbols", 2: "to-layer2"}
for pos, code in enumerate(raw[0]):
    t = target(code)
    if t is None:
        continue
    for li, name in enumerate(NAMES):
        if li == 0:
            layers[name][pos] = mark(layers[name][pos], cls_for[t])
        elif raw[li][pos] == "KC_TRANSPARENT":
            # Falls through to the layer key: shows where it goes from here.
            layers[name][pos] = mark({"t": "▽"}, "to-primary" if t == li else cls_for[t])

(HERE / "keymap.yaml").write_text(yaml.safe_dump(km, allow_unicode=True, sort_keys=False))

def draw(out, *extra):
    svg = subprocess.run([BIN, "-c", HERE / "config.yaml", "draw", HERE / "keymap.yaml", *extra],
                         check=True, capture_output=True, text=True).stdout
    (HERE / out).write_text(svg)
    print(f"wrote drawings/{out} ({len(svg) // 1024} KB)")

for name in NAMES:
    draw(f"{name.lower().replace(' ', '-')}.svg", "-s", name)
draw("all.svg")

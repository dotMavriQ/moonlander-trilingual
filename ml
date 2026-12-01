#!/usr/bin/env bash
# ml — Moonlander from the command line (Linear: DOT-35).
#   ml fetch          pull the latest Oryx revision → branch `oryx`, merge into `main`
#   ml build          compile layout/ in QMK's container → out/<stamp>.bin + out/latest.bin
#   ml flash [file]   wait for bootloader mode, then flash (default out/latest.bin)
#   ml status         show Oryx revision vs. what's in the repo
# Oryx stays the master copy of the layout; custom QMK code lives on `main`.
set -euo pipefail
cd "$(dirname "$(readlink -f "$0")")"

LAYOUT_ID=bqPDD
GEOMETRY=moonlander
KEYBOARD=zsa/moonlander/reva          # rev A (USB PID 1969)
KEYMAP=$LAYOUT_ID
QMK_DIR=qmk_firmware
IMAGE=ghcr.io/qmk/qmk_cli:latest
DFU_ID=0483:df11                      # STM32 bootloader

say() { printf '\033[1m%s\033[0m\n' "$*"; }
die() { printf 'ml: %s\n' "$*" >&2; exit 1; }

oryx_meta() {
    curl -sf -m 30 https://oryx.zsa.io/graphql -H 'Content-Type: application/json' --data @- <<EOF |
{"query":"query getLayout(\$hashId: String!, \$revisionId: String!, \$geometry: String) { layout(hashId: \$hashId, geometry: \$geometry, revisionId: \$revisionId) { title revision { hashId qmkVersion title createdAt } } }",
 "variables":{"hashId":"$LAYOUT_ID","geometry":"$GEOMETRY","revisionId":"latest"}}
EOF
    python3 -I -c '
import json, sys
r = json.load(sys.stdin)["data"]["layout"]["revision"]
print(r["hashId"], int(float(r["qmkVersion"])), r["createdAt"].split()[0], (r["title"] or "").replace("\n", " "), sep="\t")'
}

repo_revision() { cat layout/.oryx-revision 2>/dev/null || echo none; }

cmd_status() {
    IFS=$'\t' read -r rev qmk date title < <(oryx_meta) || die "could not reach Oryx"
    echo "Oryx latest : $rev (firmware$qmk, $date) $title"
    echo "In repo     : $(repo_revision)"
    echo "QMK checkout: $(git -C "$QMK_DIR" rev-parse --abbrev-ref HEAD) $(git -C "$QMK_DIR" log -1 --format='%h %cd' --date=short)"
}

cmd_fetch() {
    git diff --quiet && git diff --cached --quiet || die "uncommitted changes on $(git branch --show-current); commit or stash first"
    IFS=$'\t' read -r rev qmk date title < <(oryx_meta) || die "could not reach Oryx"
    say "Oryx latest: $rev (firmware$qmk, $date) $title"

    local qmk_branch
    qmk_branch=$(git -C "$QMK_DIR" rev-parse --abbrev-ref HEAD)
    [[ $qmk_branch == "firmware$qmk" ]] || say "⚠ layout wants firmware$qmk but $QMK_DIR is on $qmk_branch — re-clone that branch before building"

    local tmp wt
    tmp=$(mktemp -d); wt=$(mktemp -d -u)
    trap 'rm -rf "$tmp"; git worktree remove --force "$wt" 2>/dev/null || true' RETURN
    curl -sf -m 120 -L -o "$tmp/source.zip" "https://oryx.zsa.io/source/$rev" || die "source download failed"
    unzip -qoj "$tmp/source.zip" '*_source/*' -d "$tmp/src"

    # Commit the pure Oryx export to `oryx` in a side worktree (this checkout stays on main).
    git worktree add -q "$wt" oryx
    rm -rf "$wt/layout"; mkdir -p "$wt/layout"
    cp "$tmp"/src/* "$wt/layout/"
    echo "$rev" > "$wt/layout/.oryx-revision"
    git -C "$wt" add -A layout
    if git -C "$wt" diff --cached --quiet; then
        say "Already up to date with Oryx ($rev)."
    else
        git -C "$wt" commit -q -m "Oryx $rev ($date): ${title:-layout edited in Oryx}"
        say "Committed Oryx $rev to branch oryx."
    fi

    git merge --no-edit -Xignore-all-space oryx >/dev/null \
        || die "merge conflict between Oryx and custom code — fix in layout/, then git commit"
    say "main now has Oryx $rev + custom code."
}

cmd_build() {
    local kmdir="$QMK_DIR/keyboards/${KEYBOARD%/*}/keymaps/$KEYMAP"
    rm -rf "$kmdir"; mkdir -p "$kmdir" out/.userspace
    cp layout/* "$kmdir/"
    say "Building $KEYBOARD:$KEYMAP ($(repo_revision) + $(git rev-parse --short HEAD))…"
    podman run --rm \
        -v "$PWD/$QMK_DIR:/qmk_firmware:Z" -v "$PWD/out/.userspace:/qmk_userspace:Z" \
        -w /qmk_firmware "$IMAGE" make -j"$(nproc)" "$KEYBOARD:$KEYMAP" 2>&1 \
        | sed 's/\x1b\[[0-9;]*[mK]//g' | grep -vE '\[OK\]|^\s*$|Copying .* to userspace' || true
    local bin="$QMK_DIR/${KEYBOARD//\//_}_$KEYMAP.bin"
    [[ -s $bin && $bin -nt layout ]] || die "build failed (no fresh $bin)"
    local out="out/$(date +%Y%m%d-%H%M%S)-$(repo_revision)-$(git rev-parse --short HEAD).bin"
    cp "$bin" "$out"; ln -sfn "$(basename "$out")" out/latest.bin
    say "Built $out ($(stat -c %s "$out") bytes)"
}

cmd_flash() {
    local file=${1:-out/latest.bin}
    [[ -s $file ]] || die "no firmware at $file (run: ml build)"
    say "Flashing $(readlink -f "$file")"
    say "Put the Moonlander in bootloader mode: hold Ö + press the top-right key (or the reset pin)."
    local i
    for i in $(seq 360); do
        dfu-util -l 2>/dev/null | grep -qi "$DFU_ID" && break
        sleep 0.5
    done
    dfu-util -l 2>/dev/null | grep -qi "$DFU_ID" || die "no keyboard in bootloader mode after 3 min"
    dfu-util -d "$DFU_ID" -a 0 -s 0x08000000:leave -D "$file"
    say "Done. The keyboard restarts by itself."
}

case ${1:-} in
    fetch)  cmd_fetch ;;
    build)  cmd_build ;;
    flash)  shift; cmd_flash "$@" ;;
    status) cmd_status ;;
    *) sed -n '2,7p' "$0" | sed 's/^# \{0,1\}//'; exit 1 ;;
esac

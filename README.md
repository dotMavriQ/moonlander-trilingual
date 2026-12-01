# Moonlander: English, Swedish and Portuguese

My [ZSA Moonlander](https://www.zsa.io/moonlander) layout (rev A), set up to type English,
Swedish and European Portuguese on a computer that uses the **Swedish keyboard layout**,
plus the small script I use to build and flash it from the command line.

- **The layout in Oryx:** [dotMavriQ's Definitive Trilingual](https://configure.zsa.io/moonlander/layouts/bqPDD/latest/0)
- **The write-up:** [My Moonlander is finally trilingual](https://dotmavriq.life/blog/moonlander-trilingual)

## What is here

| Path | What it is |
|---|---|
| [`layout/custom.c`](layout/custom.c) | QMK code for what Oryx cannot do (below) |
| `layout/` (everything else) | The layout exactly as Oryx exports it |
| [`ml`](ml) | Fetch from Oryx, build, flash |

Oryx stays the master copy of the layout. Branch `oryx` holds the untouched Oryx export;
`main` is that export plus `custom.c`, so a fresh export from Oryx merges in underneath the
custom code.

## What `custom.c` adds

- <kbd>AltGr</kbd> + <kbd>C</kbd> types `ç`, <kbd>AltGr</kbd> + <kbd>Shift</kbd> + <kbd>C</kbd> types `Ç`
  (the Swedish layout's dead cedilla followed by the letter).
- <kbd>AltGr</kbd> + <kbd>O</kbd> types `º`. (<kbd>AltGr</kbd> + <kbd>A</kbd> for `ª` is in the
  Swedish layout already.)
- `^`, `~` and `` ` `` on the Symbols layer appear immediately instead of waiting as dead keys.
- The Caps Word key and both Shift keys glow red while Caps Word is on.
- The Oryx layer colours stay on even if "toggle layer colours" has been pressed.

## Using it

Needs `podman`, `dfu-util`, and ZSA's QMK fork on the branch Oryx uses:

```sh
git clone --depth 1 -b firmware25 --recurse-submodules --shallow-submodules \
    https://github.com/zsa/qmk_firmware.git qmk_firmware
```

```sh
./ml fetch    # newest Oryx revision -> branch `oryx`, merged into `main`
./ml build    # compile in QMK's container (ghcr.io/qmk/qmk_cli) -> out/latest.bin
./ml flash    # wait for bootloader mode, then flash with dfu-util
./ml status   # Oryx's newest revision vs. this repository
```

To use it for your own layout, change `LAYOUT_ID` at the top of `ml` to your Oryx layout's ID.
Bootloader mode on this layout is hold <kbd>Ö</kbd> and press the top-right key.

## Licence

GPL-2.0, the same as [QMK](https://github.com/qmk/qmk_firmware), which this builds on.

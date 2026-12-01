# moonlander

My ZSA Moonlander (rev A) layout, built and flashed from the command line.
Oryx stays the master copy of the layout: <https://configure.zsa.io/moonlander/layouts/bqPDD/latest/0>

- `ml fetch`: latest Oryx revision → branch `oryx`, merged into `main`
- `ml build`: compile `layout/` in QMK's container (`ghcr.io/qmk/qmk_cli`) → `out/latest.bin`
- `ml flash`: wait for bootloader mode (hold Ö + top-right key), then `dfu-util`
- `ml status`: Oryx revision vs. this repo

Custom QMK code (things Oryx can't do) is committed on `main` only, so every
`ml fetch` merges the fresh Oryx export underneath it.

Needs: `podman`, `dfu-util`, and ZSA's QMK fork on the branch Oryx uses:
`git clone --depth 1 -b firmware25 --recurse-submodules --shallow-submodules https://github.com/zsa/qmk_firmware.git qmk_firmware`

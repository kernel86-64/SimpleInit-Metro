# SimpleInit Metro

Windows 10 Mobile-inspired LVGL interface for the ARM32 EDK II build of
[SimpleInit](https://github.com/BigfootACA/simple-init). This fork includes
the Exynos4 port and retains the original project history and license.

![QEMU boot menu, app launcher and power menu](docs/metro/preview.png)

The white frame follows keyboard focus. The check mark identifies the
selected boot entry. Select a tile, then activate the bottom button. Moving
focus cancels the countdown. Power and Boot options open submenus.

Boot menu and Apps share a status bar. The clock uses firmware time.
Exynos currently uses VirtualRealTimeClockLib, which falls back to the
firmware build time when the RTC epoch is unset. The battery fill comes
from the Exynos charger protocol. A plug marks external power. A dash
means that no battery reading is available, as in stock QEMU.

The [charging preview](docs/metro/charging.png) uses a simulated 85%
battery in a separate QEMU test build.

## Windows boot entries

Metro uses the entry description as the Windows tile label. It displays the
Windows glyph when the description contains `Windows`, the EFI path includes
the directory `EFI/Microsoft/`, or the filename is `bootmgfw.efi`. Matching
ignores ASCII case and accepts both slash styles. EFI entries use
`boot.configs.<id>.extra.efi_file`. Firmware boot options supply the file
path from their device path and still launch by option number.

On Exynos the menu probes each accessible volume for
`/Windows/boot/EFI/bootmgfw.efi` followed by
`/EFI/Microsoft/Boot/bootmgfw.efi`. The first match per volume appears as
`Windows Boot Manager`. Each detected loader shows its storage medium on a
second line, even with one drive present. SimpleInit reads the Exynos
SdCardDxe vendor GUID or the standard SD/eMMC node in the EFI device path.
Unknown devices retain the volume suffix `on #N`.
See the [dual-drive QEMU test](docs/metro/dual-storage.png). The test used
a second virtual SD controller with the eMMC device path. Stock QEMU
firmware exposes only microSD.

Unless a default is configured, the first
detected Windows loader becomes the default for this session. With no
loader or configured default the [menu waits for input](docs/metro/no-card.png).

To run the matching tests locally, use
`cc tests/metro/windows.c -o /tmp/metro-test && /tmp/metro-test`.

To check the storage labels on an x86-64 host with edk2 next to this repo,
run the following commands.

```sh
inc=../edk2/MdePkg/Include
cc -std=c11 -fshort-wchar -I"$inc" -I"$inc/X64" tests/metro/storage_source.c -o /tmp/metro-storage
/tmp/metro-storage
```

## Build for Exynos4

Place matching checkouts of edk2, Exynos441xPkg and SimpleInit-Metro next
to each other. Use the ARM toolchain documented in Exynos441xPkg, including
Clang, LLD and iasl. Run from this directory:

```sh
git submodule update --init --recursive
bash scripts/metro-assets.sh
cd ../Exynos441xPkg
export PACKAGES_PATH="$PWD/../edk2:$PWD/..:$PWD/../SimpleInit-Metro"
export PATH="$PWD/workspace/host-tools/usr/bin:$PATH"
./build.sh --i9100
```

Omit the board flag for GT-N7000 or use `--smdkc210` for QEMU.
Regenerate the assets after changes under root/. SimpleInit is an EFI
application integrated by the platform firmware. The platform supplies
the USB storage application, Shell and charger driver. No sibling firmware
headers are needed to compile the theme. The optional protocol definition
in src/gui/metro/ExynosCharger.h must match the firmware ABI.

## Customization

- src/gui/metro/metro.c defines common controls, palette, font fallback,
  launcher glyphs and optional battery indicator.
- src/gui/metro/tiles.h defines boot tiles. Their IDs map to existing
  boot configs. The boot manager still handles selection and execution.
- src/config-uefi.h enables ENABLE_METRO for UEFI. The board package
  defines EXYNOS_SIMPLE_INIT for detected Windows autoboot and the gauge.
- root/etc/metro.ttf is a Latin/Cyrillic subset of Noto Sans with its
  OFL in root/etc/metro-OFL.txt. Icons use the bundled Font Awesome font.

## Upstream documentation

## A simple init for linux (maybe it can also run under UEFI)

### Description

A linux system in a single binary (Stuffed with strange things)

Some references of this project may not meet the license, if you find any, please help me to correct it.

### WARNING

This project has not been completed and may not work properly.

### Depends

| Library     | Project     | Description                |
|-------------|-------------|----------------------------|
| blkid       | util-linux  | used to find block devices |
| mount       | util-linux  | mount anything             |
| fdisk       | util-linux  | for partition manager      |
| kmod        | kmod        | load kernel modules        |
| readline    | readline    | builtin initshell support  |
| gtk3        | gtk         | GUI on GTK-3 for debugging |
| sdl2        | sdl         | GUI on SDL2 for debugging  |
| libdrm      | libdrm      | GUI on DRM                 |
| lvgl        | lvgl        | GUI support                |
| wqy         | wenquanyi   | WQY-MicroHei Font for GUI  |
| fontawesone | fontawesone | Font Awesome Font for GUI  |
| freetype2   | freetype    | GUI load TrueType fonts    |
| lodepng     | lodepng     | GUI load png pictures      |
| nanosvg     | nanosvg     | GUI load svg pictures      |
| libjpeg     | libjpeg     | GUI load jpeg pictures     |
| vncserver   | libvnc      | GUI over VNC Server        |
| hivex       | libguestfs  | Windows Registry/BCD Edit  |
| json-c      | json-c      | JSON Format Support        |
| mxml        | mxml        | XML Format Support         |
| lua         | lua         | Lua Scripting Engine       |
| stb         | stb         | Single File Libraries      |
| libtsm      | libtsm      | Terminal Emulator Support  |
| regexp      | regexp      | Regular Expression Support |
| zlib        | zlib        | Deflate compression        |
| libufdt     | aosp        | For dtb overlay merge      |
| libfdt      | dtc         | For dtb process            |

### Code used

| Project            | Description                                     | URL                                                          |
|--------------------|-------------------------------------------------|--------------------------------------------------------------|
| busybox            | some builtin commands                           | https://www.busybox.net                                      |
| coreutils          | some builtin commands                           | https://www.gnu.org/software/coreutils/                      |
| util-linux         | some builtin commands and block lookup / mount  | https://github.com/karelzak/util-linux                       |
| lv_drivers         | fbdev, drm, gtk driver for LVGL GUI             | https://github.com/lvgl/lv_drivers                           |
| lv_sim_eclipse_sdl | sdl2 driver for LVGL GUI                        | https://github.com/lvgl/lv_sim_eclipse_sdl                   |
| lv_demos           | gui benchmark                                   | https://github.com/lvgl/lv_demos                             |
| lv_lib_freetype    | freetype2 true type fonts load                  | https://github.com/lvgl/lv_lib_freetype                      |
| lv_lib_png         | png image load                                  | https://github.com/lvgl/lv_lib_png                           |
| edk2-libc          | builtin libc implement                          | https://github.com/tianocore/edk2-libc                       |
| musl               | builtin libc implement                          | https://musl.libc.org/                                       |
| kmod               | some builtin commands and modules load / unload | https://git.kernel.org/pub/scm/utils/kernel/kmod/kmod.git    |
| papirus            | GUI icons                                       | https://github.com/PapirusDevelopmentTeam/papirus-icon-theme |

### Documents

Build guide and examples: [Docs](docs/index.md)

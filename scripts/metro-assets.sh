#!/usr/bin/env bash
# SPDX-License-Identifier: LGPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
NOBUILD=1 bash scripts/gen-rootfs-source.sh "$PWD" "$PWD/build" "$PWD/root"
cd build
ld.lld -m armelf -r -b binary rootfs.bin -o rootfs_data.o

#!/bin/sh
# Builds the pure C11 setup wizard, campaign GUI, and CLI tools via scripts/build-installer-c.sh.
# Usage: scripts/build-setup-gui.sh [--arch x86_64|aarch64|native] [--version V] [--out DIR]
set -eu
cd "$(dirname "$0")/.."
arch=$(uname -m) ver='1.5.2' out=dist
while [ $# -gt 0 ]; do
  case "$1" in
    --arch) arch=${2:?}; shift 2 ;;
    --version) ver=${2:?}; shift 2 ;;
    --out) out=${2:?}; shift 2 ;;
    -h|--help) sed -n '2,3p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
[ "$arch" != native ] || arch=$(uname -m)
exec sh scripts/build-installer-c.sh --target "linux-$arch" --version "$ver" --out "$out"

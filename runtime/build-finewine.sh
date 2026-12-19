#!/bin/bash
# Builds the macOS 15+ ARM64 + FEX Silver Palace runtime from FineWine:
# CrossOver Wine 12 + FEX-2612 + DXMT + MoltenVK + Silver Palace ARM64EC/D3DMetal fixes.
#
# Output: $WORK/out/silver-finewine-arm64-fex-<rev>.tar.xz (+ .sha256), top-level "wine/" directory.
# Usage: runtime/build-finewine.sh fetch|patch|build|package|all
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
WORK="${WORK:-$(cd "$HERE/.." && pwd)/build/finewine}"
SILVER_FW_REV="${SILVER_FW_REV:-sp1}"
FINEWINE_REPO="${FINEWINE_REPO:-https://github.com/stoicswe/FineWine.git}"
FINEWINE_REV="${FINEWINE_REV:-64ef5390098f67215f7661c806bbc49d22e0e9ab}"
PKG_NAME="silver-finewine-arm64-fex-$SILVER_FW_REV"

# Ensure Apple Xcode tools and Homebrew come before Nix/GNU wrappers in PATH.
if [ -d /Applications/Xcode.app/Contents/Developer ]; then
  export DEVELOPER_DIR="${DEVELOPER_DIR:-/Applications/Xcode.app/Contents/Developer}"
fi
export PATH="/opt/homebrew/opt/llvm/bin:/opt/homebrew/opt/lld/bin:/opt/homebrew/bin:/opt/homebrew/sbin:/usr/bin:/bin:/usr/sbin:/sbin"

cmd_fetch() {
  if [ ! -d "$WORK/.git" ]; then
    mkdir -p "$(dirname "$WORK")"
    git clone "$FINEWINE_REPO" "$WORK"
  fi
  git -C "$WORK" fetch origin "$FINEWINE_REV"
  git -C "$WORK" checkout --detach "$FINEWINE_REV"
}

cmd_patch() {
  [ -d "$WORK/scripts" ] || { echo "FineWine repo not found at $WORK (run fetch first)" >&2; exit 1; }
  python3 "$HERE/finewine-patches/apply.py" --finewine-dir "$WORK"
  if [ -d "$WORK/build/finewine-runtime-src/dlls/ntdll" ]; then
    python3 "$HERE/finewine-patches/apply.py" --wine-src "$WORK/build/finewine-runtime-src"
  fi
}

cmd_build() {
  cmd_patch
  # FineWine runs setup + deps + wine runtime + FEX + DXMT + helpers (without KosmicKrisp on macOS 15).
  # If finewine-runtime-src has not been unpacked yet, build-finewine-runtime.sh fetch/patch runs first,
  # then we inject our Wine source edits before configure/build.
  if [ ! -d "$WORK/build/finewine-runtime-src" ]; then
    "$WORK/scripts/setup-host.sh"
    "$WORK/scripts/build-fex.sh" toolchain
    "$WORK/scripts/build-finewine-deps.sh"
    KOSMICKRISP=0 "$WORK/scripts/build-finewine-runtime.sh" fetch
    KOSMICKRISP=0 "$WORK/scripts/build-finewine-runtime.sh" patch
    python3 "$HERE/finewine-patches/apply.py" --wine-src "$WORK/build/finewine-runtime-src"
    KOSMICKRISP=0 "$WORK/scripts/build-finewine-runtime.sh" configure
    KOSMICKRISP=0 "$WORK/scripts/build-finewine-runtime.sh" build
    "$WORK/scripts/build-fex.sh" all
    "$WORK/scripts/build-dxmt.sh" all
    "$WORK/scripts/build-dxvk.sh" all
    "$WORK/scripts/build-mtld3d.sh" all
    "$WORK/scripts/build-gldirect.sh" all
    "$WORK/scripts/lib/check-runtime-compat.sh" "$WORK/build/finewine-runtime" 15.0
  else
    python3 "$HERE/finewine-patches/apply.py" --wine-src "$WORK/build/finewine-runtime-src"
    KOSMICKRISP=0 SKIP_TESTS=1 SKIP_ARCHIVE=1 "$WORK/scripts/build-finewine.sh" runtime
  fi
}

STAGE_DIR=""
cleanup_stage() {
  [ -n "${STAGE_DIR:-}" ] && rm -rf "$STAGE_DIR"
}

cmd_package() {
  local rt="$WORK/build/finewine-runtime" out_dir="$WORK/out" d f
  [ -x "$rt/bin/wine" ] || { echo "Built runtime not found at $rt (run build first)" >&2; exit 1; }
  mkdir -p "$out_dir"
  STAGE_DIR="$(mktemp -d)"
  trap cleanup_stage EXIT
  /bin/cp -PR "$rt" "$STAGE_DIR/wine"
  for d in aarch64-windows i386-windows; do
    if [ -d "$STAGE_DIR/wine/lib/dxmt/$d" ]; then
      for f in "$STAGE_DIR/wine/lib/dxmt/$d"/*.dll; do
        [ -e "$f" ] && /bin/cp -P "$f" "$STAGE_DIR/wine/lib/wine/$d/"
      done
    fi
  done
  [ -f "$STAGE_DIR/wine/lib/wine/aarch64-windows/nvngx.dll" ] && chmod 644 "$STAGE_DIR/wine/lib/wine/aarch64-windows/nvngx.dll"
  cat > "$STAGE_DIR/wine/.silver-wine" <<EOF
name=$PKG_NAME
arch=arm64
ace=builtin
fex=1
macos_min=15.0
EOF
  if command -v xz >/dev/null 2>&1; then
    tar -cf - -C "$STAGE_DIR" wine | xz -T0 -6 > "$out_dir/$PKG_NAME.tar.xz"
  else
    XZ_OPT="-T0 -6" tar -cJf "$out_dir/$PKG_NAME.tar.xz" -C "$STAGE_DIR" wine
  fi
  (cd "$out_dir" && shasum -a 256 "$PKG_NAME.tar.xz" > "$PKG_NAME.tar.xz.sha256")
  echo "Created $out_dir/$PKG_NAME.tar.xz"
}

case "${1:-}" in
  fetch)   cmd_fetch ;;
  patch)   cmd_patch ;;
  build)   cmd_build ;;
  package) cmd_package ;;
  all)     cmd_fetch; cmd_build; cmd_package ;;
  *) echo "usage: $0 fetch|patch|build|package|all" >&2; exit 1 ;;
esac

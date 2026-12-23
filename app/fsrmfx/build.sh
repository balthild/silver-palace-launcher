#!/bin/bash
# Builds amd_fidelityfx_framegeneration_dx12.dll, the FSR frame generation -> MetalFX bridge.
#   app/fsrmfx/build.sh <output dir>
# Needs mingw-w64 (brew install mingw-w64). The dll is marked as a Wine builtin so Wine can load it in
# place of the game's own copy (WINEDLLOVERRIDES=amd_fidelityfx_framegeneration_dx12=b); see README.md.
set -euo pipefail
cd "$(dirname "$0")"
OUT="${1:?output dir}"
CXX="${CXX:-x86_64-w64-mingw32-g++}"
OBJ="$(mktemp -d)"; trap 'rm -rf "$OBJ"' EXIT
AMD=amd/Kits/FidelityFX/framegeneration/fsr3/dx12
FLAGS=(-std=c++20 -O2 -fms-extensions -Isrc/compat -include src/compat.h
  -DFFX_FRAMEGENERATION -DFFX_BACKEND_DX12=0 -DUNICODE -D_UNICODE -DNDEBUG)
# llvm-mingw clang honors #pragma comment(lib, "Dwmapi.lib") with case-sensitive lookup; libs are passed explicitly below.
if "$CXX" --version 2>/dev/null | grep -qi clang; then FLAGS+=(-fno-autolink); fi
# AMD's sources are kept as they ship (plus the few [silver] edits); their warnings are theirs
for f in "$AMD"/FrameInterpolationSwapchainDX12.cpp "$AMD"/FrameInterpolationSwapchainDX12_Helpers.cpp \
         "$AMD"/FrameInterpolationSwapchainDX12_UiComposition.cpp "$AMD"/FrameInterpolationSwapchainDX12_DebugPacing.cpp \
         "$AMD"/ffx_provider_fsr3framegenerationswapchain_dx12.cpp; do
  "$CXX" "${FLAGS[@]}" -w -c "$f" -o "$OBJ/$(basename "${f%.cpp}").o" &
done
for f in src/*.cpp; do
  "$CXX" "${FLAGS[@]}" -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers -Wno-unknown-pragmas -Wno-unused-variable -c "$f" -o "$OBJ/src_$(basename "${f%.cpp}").o" &
done
wait
for o in "$OBJ"/*.o; do [ -s "$o" ] || { echo "fsrmfx: compile failed" >&2; exit 1; }; done
[ "$(ls "$OBJ"/*.o | wc -l)" -eq $((5 + $(ls src/*.cpp | wc -l))) ] || { echo "fsrmfx: compile failed" >&2; exit 1; }
mkdir -p "$OUT"
DLL="$OUT/amd_fidelityfx_framegeneration_dx12.dll"
"$CXX" -shared -s -o "$DLL" "$OBJ"/*.o src/exports.def \
  -static -static-libgcc -static-libstdc++ -ld3d12 -ldxgi -ldxguid -luuid -lwinmm -ldwmapi -lole32
# Wine loads a dll from WINEDLLPATH as a builtin only if it carries Wine's builtin marker: the
# 32-byte text "Wine builtin DLL" right after the 64-byte DOS header (what winebuild --builtin writes).
python3 - "$DLL" <<'PY'
import sys
p = sys.argv[1]
b = bytearray(open(p, "rb").read())
assert b[:2] == b"MZ"
pe = int.from_bytes(b[0x3c:0x40], "little")
assert pe >= 0x60, "no room for the builtin marker"
b[0x40:0x60] = b"Wine builtin DLL".ljust(32, b"\0")
open(p, "wb").write(b)
PY
echo "fsrmfx: built $DLL"

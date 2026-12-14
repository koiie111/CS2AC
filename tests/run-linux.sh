#!/usr/bin/env bash
set -euo pipefail

cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."
out="$(mktemp -d)"
trap 'rm -rf -- "$out"' EXIT
compiler="${CXX:-clang++}"
build_dir="${1:-build-linux-release}"
protobuf="$build_dir/cs2ac-protobuf/linux-x86_64"
if [[ ! -f "$protobuf/network_connection.pb.h" ]]; then
  echo "Build CS2AC for Linux first, then pass the build directory to this script." >&2
  exit 1
fi
flags=(-std=c++17 -O3 -I src -D_GLIBCXX_USE_CXX11_ABI=0)
if [[ "${CS2AC_SANITIZE:-0}" == 1 ]]; then
  flags+=(-g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
fi

"$compiler" "${flags[@]}" tests/detection_dependencies.cpp -o "$out/dependencies"
"$compiler" "${flags[@]}" tests/command_numbers.cpp -o "$out/commands"
"$compiler" "${flags[@]}" tests/module_file_linux.cpp -o "$out/module-file"
"$compiler" "${flags[@]}" tests/position_history.cpp -o "$out/positions"
"$compiler" "${flags[@]}" -DLINUX -D_LINUX -DPOSIX -DGNUC -DCOMPILER_GCC -DX64BITS -DPLATFORM_64BITS -DMETA_IS_SOURCE2 -DSOURCE_ENGINE=25 -DSE_CS2=25 \
  -I metamod-source/core -I metamod-source/third_party/khook/include \
  -I hl2sdk-cs2/public -I hl2sdk-cs2/public/engine2 -I hl2sdk-cs2/public/tier0 \
  -I hl2sdk-cs2/public/mathlib -I hl2sdk-cs2/public/entity2 -I hl2sdk-cs2/game/shared \
  -I "$protobuf" -I hl2sdk-cs2/thirdparty/protobuf-3.21.8/src \
  -Wno-invalid-offsetof -Wno-register tests/timer_lifecycle.cpp -o "$out/timers"

"$out/module-file"
echo "Linux module file identity: checks passed"
"$out/dependencies"
echo "Detection dependencies: all masks passed"
"$out/commands"
echo "Command numbers: deque parity passed"
"$out/positions"
echo "Position history: deque parity passed"
"$out/timers"

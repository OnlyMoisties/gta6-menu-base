#!/bin/sh
set -e
cd "$(dirname "$0")"
SDK="${SDK:-C:/Program Files (x86)/SCE/Prospero SDKs/4.000}"
CC="$SDK/host_tools/bin/prospero-clang.exe"
[ -x "$CC" ] || CC="$SDK/host_tools/bin/prospero-clang"
mkdir -p out/obj
FLAGS="-fPIC -O2 -std=c++17 -Wall -Wno-unused-variable -Wno-unused-function -fno-exceptions -Isrc -Isrc/base"
OBJS=""
for f in src/*.cpp src/base/*.cpp; do
  o="out/obj/$(basename "${f%.cpp}").o"
  "$CC" $FLAGS -c "$f" -o "$o"
  OBJS="$OBJS $o"
done
"$CC" -shared -fPIC $OBJS -o out/MenuBase.prx -L"$SDK/target/lib" \
  -lkernel_stub_weak -lc_stub_weak -lScePad_stub_weak -lSceSysmodule_stub_weak -lSceVideoOut_stub_weak \
  -lSceNpManager_stub_weak -lSceUserService_stub_weak -lSceImeDialog_stub_weak -lSceAudioOut_stub_weak \
  -lSceNet_stub_weak -lSceNetCtl_stub_weak
if [ -n "$FSELF" ]; then "$FSELF" out/MenuBase.prx out/MenuBase.sprx; fi
ls -la out/MenuBase.prx

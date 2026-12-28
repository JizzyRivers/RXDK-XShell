#!/bin/sh
# Rebuild analysis/xshell_rxdk.xbe from the console binary with the RXDK libraries.
set -e
cd "$(dirname "$0")/.."
XDK=/d/Git/RXDK/POC/XDKSetup5849.17/XDK/xbox
SDK=${RXDK_SDK_LIB:-C:/ProgramData/RXDK/sdk/lib}
LLVM=C:/ProgramData/RXDK/llvm/xbox-windows-x64
PYTHONPATH=tools python -c 'import prepare; prepare.check_sdk()'
# Not piped straight to grep: a failure would be lost and the old object linked.
python tools/delink.py $XDK/lib $SDK xshell_rxdk.obj > analysis/delink_rxdk.log 2>&1 ||
    { tail -5 analysis/delink_rxdk.log; echo delink failed; exit 1; }
grep -E 'RXDK names|static|variables|placeholders|mismatched' analysis/delink_rxdk.log | tail -5
cd analysis
export MSYS_NO_PATHCONV=1
CC="$LLVM/bin/clang.exe"
TARGET="-target i686-pc-windows-gnu -march=pentium3"
# RXDK's linker tool generates the .eh_frame bracket sources; let it make them.
mkdir -p rxdk_eh
printf 'int main(void){return 0;}\n' > rxdk_eh/t.c
(cd rxdk_eh && "$CC" -c t.c $TARGET -o t.obj &&
    /c/ProgramData/RXDK/tools/Rxdk.Cli.exe link-exe -o t.exe t.obj libc.lib libcpp.lib libcompat.lib libxapi.lib libkernel.lib > log.txt 2>&1) ||
    { echo "bracket link failed"; exit 1; }
"$CC" -c ../tools/rxdk_shims.c $TARGET -ffreestanding -o rxdk_shims.obj
# XShell's source written so far.
srcobjs=""
for source in ../src/*.cpp; do
    object="xs_$(basename "$source" .cpp).obj"
    "$CC" -c "$source" $TARGET -mlong-double-64 -O2 -ffreestanding -fms-extensions -fno-exceptions -fno-rtti \
        -nostdinc -isystem "$LLVM/lib/clang/24/include" -isystem C:/ProgramData/RXDK/sdk/include \
        -include picolibc.h -D_XBOX -DXBOX -Wno-invalid-offsetof -o "$object"
    srcobjs="$srcobjs $object"
done
libs=""
for name in c xonline cpp d3d8 d3dx8 dsound xgraphics xneto xapi xbdm kernel; do
    libs="$libs $SDK/lib$name.lib"
done
"$CC" rxdk_eh/rxdk_eh_begin.o xshell_rxdk.obj rxdk_shims.obj $srcobjs \
    -Wl,--whole-archive $SDK/libcompat.lib -Wl,--no-whole-archive \
    -Wl,--start-group $libs $LLVM/lib/clang/24/lib/windows/libclang_rt.builtins-i386.a -Wl,--end-group \
    rxdk_eh/rxdk_eh_end.o $TARGET -nostdlib -nostartfiles -Wl,--image-base=0x10000 -fuse-ld=lld \
    -e XapiTitleStartup -Wl,--allow-multiple-definition -Wl,--error-limit=0 \
    -Wl,-Map=xshell_rxdk.map -o xshell_rxdk.exe > link_rxdk.log 2>&1 || { echo link failed; exit 1; }
/c/ProgramData/RXDK/tools/Rxdk.Cli.exe make-xbe --exe xshell_rxdk.exe --title-name "XShell RXDK" --title-id 0xfffe0000 \
    --stack 65536 --image-build ../tools/imagebuild.json > imagebld_rxdk.log 2>&1 || { echo make-xbe failed; exit 1; }
echo built

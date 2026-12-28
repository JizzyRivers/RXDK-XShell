#!/bin/sh
# Rebuild analysis/xshell_5849.xbe from the console binary with the XDK 5849 tools.
set -e
cd "$(dirname "$0")/.."
XDK=/d/Git/RXDK/POC/XDKSetup5849.17/XDK/xbox
python tools/delink.py $XDK/lib $XDK/lib xshell_5849.obj | grep -E 'static|placeholders|mismatched|recovered that|misread' | tail -5
cd analysis
export MSYS_NO_PATHCONV=1
"$XDK/bin/vc71/Link.Exe" /nologo /subsystem:xbox /machine:x86 /nodefaultlib /entry:mainCRTStartup /incremental:no /map:xshell_5849.map /out:xshell_5849.exe /libpath:"$(cygpath -w $XDK/lib)" xshell_5849.obj libcmt.lib libcpmt.lib xapilib.lib d3d8.lib d3dx8.lib dsound.lib xgraphics.lib xonline.lib xboxkrnl.lib xbdm.lib > link5849.log 2>&1
"$XDK/bin/imagebld.exe" /nologo /in:xshell_5849.exe /out:xshell_5849.xbe /debug /testid:0xfffe0000 "/testname:XShell relink" /stack:0x10000 /dontmountud > imagebld.log 2>&1
echo built

// The strings and pointer lists XShell's objects hold, laid out as Microsoft's
// wstring and vector are, with our own code behind them. Their storage comes
// from xs_new, as the console's did.
#pragma once

#include "menu.h"

// A list of pointers: a vector<T*>.
struct XsPointers {
    DWORD allocator;
    void** first;
    void** last;
    void** end;
};

extern "C" XsString* XS_THISCALL StringConstruct(XsString* string) XS_REPLACE(00013b1e);
extern "C" XsString* XS_THISCALL StringConstructFrom(XsString* string, const wchar_t* text)
    XS_REPLACE(0001a4ba);
extern "C" void XS_THISCALL StringAssign(XsString* string, const wchar_t* text)
    XS_REPLACE(00014383);
// Frees the storage, keeping the first `keep` characters. `built` is 0 for a
// string that has none yet.
extern "C" void XS_THISCALL StringTidy(XsString* string, int built, int keep)
    XS_REPLACE(00013655);

extern "C" void XS_THISCALL DestroyListeners(void* list) XS_REPLACE(000136a8);
extern "C" void XS_THISCALL AppendListener(void* list, void** listener) XS_REPLACE(00025474);
extern "C" void XS_THISCALL AppendSetting(void* list, void** item) XS_REPLACE(000257d0);
// A text setting's string and listeners.
extern "C" void XS_THISCALL DestructStringValue(void* value) XS_REPLACE(0001a263);
// Takes `position` out, and puts in `result` where the entry after it now is.
extern "C" void XS_THISCALL EraseListener(void* list, void*** result, void** position)
    XS_REPLACE(00024d4f);

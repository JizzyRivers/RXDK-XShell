// Reading what a program's file says about itself. Written from the console's
// binary.
#pragma once

#include <xtl.h>

#include "xshell_original.h"

extern "C" HRESULT XS_STDCALL LoadImageSection(const char* path, const char* name, BYTE** data,
                                               DWORD* size) XS_REPLACE(000a9a40);
extern "C" HRESULT XS_STDCALL ReadXbeInfo(const char* path, DWORD* titleId, wchar_t* name,
                                          DWORD count, void** icon) XS_REPLACE(000a9ad0);

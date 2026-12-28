// The fonts opened so far, shared between the controls that use them. Written from the
// console's binary; names are descriptions.
#pragma once

#include <xtl.h>
#define XFONT_TRUETYPE
#include <xfont.h>

#include "dialogs.h"

extern "C" char g_fontCache[] XS_ORIGINAL(001c9864);

extern "C" HRESULT XS_THISCALL OpenCachedFont(void* cache, void* context,
                                              const FontDescription* description,
                                              XFONT** font) XS_REPLACE(000a6bd0);
extern "C" void XS_THISCALL ReleaseCachedFont(void* cache, XFONT* font) XS_REPLACE(000a6ef0);

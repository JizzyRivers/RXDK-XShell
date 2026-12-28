// Deleting folders, and the two screens that do it to the development areas:
// wipe, and restore to factory state. Written from the console's binary.
#pragma once

#include <xtl.h>

#include "popups.h"
#include "xshell_original.h"

// Whether a file or folder is to be left alone.
typedef bool(XS_STDCALL* KeepFile)(const char* path);

// Deletes a folder and what is in it: 0 done, 1 something would not go, 2
// cancelled from the progress box. `progress` and `keep` may be null.
extern "C" int XS_STDCALL RemoveDirectoryTree(CProgressControl* progress, const char* path,
                                              KeepFile keep) XS_REPLACE(00026d87);

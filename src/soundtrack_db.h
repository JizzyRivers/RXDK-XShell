// The console's soundtrack database, T:\MUSIC\ST.DB, as far as XShell writes
// it. Written from the console's binary. One database can be open at a time.
#pragma once

#include <xtl.h>
#include <stddef.h>

#include "xshell_original.h"

int OpenSoundtrackDatabase() XS_REPLACE(000a158a);  // makes one if there is none
void CloseSoundtrackDatabase() XS_REPLACE(000a16da);
DWORD SoundtrackCount() XS_REPLACE(000a24ad);
// Adds an empty soundtrack and gives its number.
BOOL XS_STDCALL AddSoundtrack(const wchar_t* name, int* id) XS_REPLACE(000a1742);
// Deletes a soundtrack and its songs' files.
BOOL XS_STDCALL DeleteSoundtrack(UINT id) XS_REPLACE(000a184a);

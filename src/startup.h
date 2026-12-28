// Starting the launcher, its main loop and what it draws over every screen.
#pragma once

#include <xtl.h>

#include "menu.h"

// Makes a new device for the given mode, releasing the old one.
extern "C" HRESULT XS_STDCALL ResetDisplay(int width, int height,
                                           int widescreen) XS_REPLACE(0002b320);

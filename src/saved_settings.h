// What the launcher remembers from one run to the next, kept as text in
// y:\xlaunch.ini. Written from the console's binary.
#pragma once

#include <xtl.h>

#include "xshell_original.h"

// The block at g_settings.
struct CSavedSettings {
    wchar_t language[0x18];        // 000
    wchar_t selectedProgram[0x104];  // 030
    wchar_t lastGamertag[0x10];    // 238
    bool safeArea;                 // 258
    bool hdtvSafeArea;             // 259
    DWORD memoryUnit;              // 25c
    DWORD memoryUnitAction;        // 260
    DWORD accountOption;           // 264
    bool restartOnLanguage;        // 268
    bool expandedView;             // 269
    bool noIconView;               // 26a

    void Clear() XS_REPLACE(0001dcba);
    void Load() XS_REPLACE(0001e132);
    void Save() XS_REPLACE(0001e25a);
    void Reset() XS_REPLACE(0001e3ab);  // to nothing remembered

    // Each of these saves only when something changed.
    void SetLanguage(const wchar_t* name) XS_REPLACE(0001e3b7);
    void SetLastGamertag(const wchar_t* name) XS_REPLACE(0001e457);
    void SetMemoryUnit(DWORD id) XS_REPLACE(0001e47f);
    void SetMemoryUnitAction(DWORD id) XS_REPLACE(0001e49d);
    void SetAccountOption(DWORD option) XS_REPLACE(0001e4bb);
    void SetSafeArea(BYTE on) XS_REPLACE(0001e4d9);
    void SetHdtvSafeArea(BYTE on) XS_REPLACE(0001e4f7);
    void SetExpandedView(BYTE on) XS_REPLACE(0001e515);
    void SetNoIconView(BYTE on) XS_REPLACE(0001e533);

private:
    void Read(wchar_t* line);
};

inline CSavedSettings* AsSavedSettings(void* settings)
{
    return static_cast<CSavedSettings*>(settings);
}

extern "C" char g_settings[] XS_ORIGINAL(001c5050);
inline CSavedSettings* SavedBlock() { return AsSavedSettings(g_settings); }

static_assert(offsetof(CSavedSettings, selectedProgram) == 0x30);
static_assert(offsetof(CSavedSettings, safeArea) == 0x258);
static_assert(offsetof(CSavedSettings, memoryUnit) == 0x25c);
static_assert(offsetof(CSavedSettings, noIconView) == 0x26a);

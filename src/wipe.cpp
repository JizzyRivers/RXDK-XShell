// Wiping the hard disk's development areas, and restoring the console to its
// factory state. Written from the console's binary.
#include <stdio.h>
#include <string.h>

#include <xtl.h>
#include <xonline.h>

#include "config.h"
#include "dialogs.h"
#include "launch.h"
#include "menu.h"
#include "popups.h"
#include "program_list.h"
#include "saved_settings.h"
#include "wipe.h"

extern "C" char g_programList[] XS_ORIGINAL(001c60c0);
extern "C" void* const CRestoreScreen_vtable[] XS_ORIGINAL(0007ce4c);
extern "C" void* const CWipeScreen_vtable[] XS_ORIGINAL(0007cdf4);

namespace {

const size_t kPathSize = 0x400;
const int kYes = 0xBBA;  // what the question boxes answer for "yes"

// What the progress box's result and the question boxes are about.
enum Step { Asked, Finished, Leave, Restart };

}  // namespace

// A debug kit's own files stay.
extern "C" bool XS_STDCALL KeepDevFile(const char* path) XS_REPLACE(00026989);
extern "C" bool XS_STDCALL KeepDevFile(const char* path)
{
    static const char* const kept[] = {
        "c:\\devkit\\Cert",   "c:\\devkit\\dxt",      "c:\\devkit\\Tools",
        "c:\\devkit\\VTune",  "c:\\devkit\\xbdm.ini", "c:\\TDATA\\FFFE0000",
        "c:\\UDATA\\FFFE0000"};
    for (const char* name : kept) {
        if (!_stricmp(path, name))
            return true;
    }
    return false;
}

namespace {

void ClearReadOnly(const char* path, DWORD attributes)
{
    if (attributes & FILE_ATTRIBUTE_READONLY)
        SetFileAttributesA(path, attributes & ~FILE_ATTRIBUTE_READONLY);
}

}  // namespace

// Not inlined, so that tools/test_restore.py can see the restore reach it.
extern "C" __attribute__((noinline)) int XS_STDCALL
RemoveDevFolders(CProgressControl* progress) XS_REPLACE(00027086);
extern "C" int XS_STDCALL RemoveDevFolders(CProgressControl* progress)
{
    static const char* const folders[] = {"c:\\devkit", "c:\\TDATA", "c:\\UDATA", "x:\\"};
    int result = 0;
    for (const char* folder : folders) {
        result = RemoveDirectoryTree(progress, folder, KeepDevFile);
        if (result)
            break;
    }
    return result;
}

// Blanks the settings sectors at the start of the disk, but for the fourth.
// 0 done, 1 the disk would not open.
extern "C" int ClearConfigSectors() XS_REPLACE(00026a0b);
extern "C" int ClearConfigSectors()
{
    static const char path[] = "\\Device\\Harddisk0\\partition0";
    ANSI_STRING name = {sizeof(path) - 1, sizeof(path), const_cast<char*>(path)};
    OBJECT_ATTRIBUTES attributes = {nullptr, &name, 0x40};
    IO_STATUS_BLOCK status;
    HANDLE disk;
    if (NtOpenFile(&disk, 0xC0100000, &attributes, &status,
                   FILE_SHARE_READ | FILE_SHARE_WRITE, 0x10) < 0)
        return 1;
    BYTE blank[0x200] = {};
    for (DWORD offset = 0; offset < 0x4000; offset += sizeof(blank)) {
        if (offset == 0x600)
            continue;
        LARGE_INTEGER at;
        at.QuadPart = offset;
        NtWriteFile(disk, nullptr, nullptr, nullptr, &status, blank, sizeof(blank), &at);
    }
    NtClose(disk);
    return 0;
}

extern "C" int XS_STDCALL WipeWork(void* progress, void*) XS_REPLACE(000270e3);
extern "C" int XS_STDCALL WipeWork(void* progress, void*)
{
    return RemoveDevFolders(static_cast<CProgressControl*>(progress));
}

extern "C" int XS_STDCALL RestoreWork(void* context, void*) XS_REPLACE(0002712c);
extern "C" int XS_STDCALL RestoreWork(void* context, void*)
{
    CProgressControl* progress = static_cast<CProgressControl*>(context);
    RemoveDevFolders(progress);
    progress->SetText(LocalisedString(0x165));
    int result = ClearConfigSectors();
    if (SUCCEEDED(XOnlineCleanup()))
        result = RemoveDirectoryTree(progress, "c:\\CACHE", KeepDevFile);
    progress->SetText(LocalisedString(0x164));
    g_config.FactoryReset();
    g_config.SetDebugNameNarrow("");
    AsSavedSettings(g_settings)->Reset();
    progress->SetText(LocalisedString(0x166));
    NotifyDebugMonitor(0x19);
    return result;
}

namespace {

void ShowWork(void* screen, DWORD title, CProgressControl::Work work)
{
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(title), nullptr, nullptr, 1,
                 reinterpret_cast<void*>(work), screen, reinterpret_cast<void*>(Finished), nullptr);
}

}  // namespace

extern "C" void StartWipe(void* screen) XS_REPLACE(000270f2);
extern "C" void StartWipe(void* screen) { ShowWork(screen, 0x169, WipeWork); }

extern "C" void StartRestore(void* screen) XS_REPLACE(000271fb);
extern "C" void StartRestore(void* screen)
{
    reinterpret_cast<CLaunchMenu*>(g_programList)->StopScanning();
    ShowWork(screen, 0x15F, RestoreWork);
}

namespace {

// Says how the work went, then does what `next` says. Leaves the screen if the
// box cannot be shown.
void Report(DWORD message, Step next)
{
    if (!AskConfirm(g_menuSystem, g_messageDescription, LocalisedString(message),
                    reinterpret_cast<void*>(next), 0, nullptr))
        g_menuSystem->Back();
}

}  // namespace

// 0 done, 2 cancelled, otherwise something was left.
extern "C" void XS_STDCALL RestoreDone(int result) XS_REPLACE(00026bd8);
extern "C" void XS_STDCALL RestoreDone(int result)
{
    if (result == 0)
        Report(0x161, Restart);
    else
        Report(result == 2 ? 0x163 : 0x162, Leave);
}

extern "C" void XS_STDCALL WipeDone(int result) XS_REPLACE(00026cc3);
extern "C" void XS_STDCALL WipeDone(int result)
{
    // The program list has to look again.
    if (CTitleScanner* scanner = reinterpret_cast<CLaunchMenu*>(g_programList)->m_scanner)
        scanner->m_accessCount = 0xFFFFFFFF;
    Report(result == 0 ? 0x16B : result == 2 ? 0x16D : 0x16C, Leave);
}

namespace {

void Ask(DWORD question)
{
    if (!ShowMessage(g_menuSystem, g_confirmDescription, question, Asked, kYes, 0))
        g_menuSystem->Back();
}

}  // namespace


// The two screens share everything but their question and what they do. Their
// objects are the ordinary screen's three words.

bool XS_THISCALL ConfirmScreenButton(void*, int) XS_REPLACE(00026b37);
bool XS_THISCALL ConfirmScreenButton(void*, int) { return true; }
int XS_THISCALL ConfirmScreenHint(void*, int) XS_REPLACE(00026b3c);
int XS_THISCALL ConfirmScreenHint(void*, int) { return 0; }
void XS_THISCALL ConfirmScreenDraw(void*, void*) XS_REPLACE(00026b41);
void XS_THISCALL ConfirmScreenDraw(void*, void*) {}
void XS_THISCALL ConfirmScreenInput(void*, void*, DWORD) XS_REPLACE(00026b44);
void XS_THISCALL ConfirmScreenInput(void*, void*, DWORD) {}

// The wipe screen's vtable has its own copies of those four.
bool XS_THISCALL WipeScreenButton(void*, int) XS_REPLACE(00026b17);
bool XS_THISCALL WipeScreenButton(void*, int) { return true; }
int XS_THISCALL WipeScreenHint(void*, int) XS_REPLACE(00026b1c);
int XS_THISCALL WipeScreenHint(void*, int) { return 0; }
void XS_THISCALL WipeScreenDraw(void*, void*) XS_REPLACE(00026b21);
void XS_THISCALL WipeScreenDraw(void*, void*) {}
void XS_THISCALL WipeScreenInput(void*, void*, DWORD) XS_REPLACE(00026b24);
void XS_THISCALL WipeScreenInput(void*, void*, DWORD) {}

void XS_THISCALL RestoreScreenEnter(void*) XS_REPLACE(00026b9b);
void XS_THISCALL RestoreScreenEnter(void*) { Ask(0x15E); }
void XS_THISCALL WipeScreenEnter(void*) XS_REPLACE(00026c86);
void XS_THISCALL WipeScreenEnter(void*) { Ask(0x168); }

void XS_THISCALL RestoreScreenResult(void* screen, int result, int step) XS_REPLACE(0002728e);
void XS_THISCALL RestoreScreenResult(void* screen, int result, int step)
{
    switch (step) {
    case Asked:
        if (result == kYes)
            g_menuSystem->Back();
        else
            StartRestore(screen);
        break;
    case Finished:
        RestoreDone(result);
        break;
    case Leave:
        g_menuSystem->Back();
        break;
    case Restart:
        NotifyDebugMonitor(2);
        HalReturnToFirmware(HalRebootRoutine);
        break;
    }
}

void XS_THISCALL WipeScreenResult(void* screen, int result, int step) XS_REPLACE(00027247);
void XS_THISCALL WipeScreenResult(void* screen, int result, int step)
{
    switch (step) {
    case Asked:
        if (result == kYes)
            g_menuSystem->Back();
        else
            StartWipe(screen);
        break;
    case Finished:
        WipeDone(result);
        break;
    case Leave:
        g_menuSystem->Back();
        break;
    }
}

static HRESULT MakeScreen(void* const* vtable, void** created)
{
    *created = nullptr;
    void** screen = static_cast<void**>(xs_new(3 * sizeof(void*)));
    if (!screen)
        return E_OUTOFMEMORY;
    screen[0] = const_cast<void**>(vtable);
    screen[1] = nullptr;  // no title yet; the parent is set by the caller
    *created = screen;
    return S_OK;
}

extern "C" HRESULT XS_STDCALL Create_00026b59(void*, void*, void* created) XS_REPLACE(00026b59);
extern "C" HRESULT XS_STDCALL Create_00026b59(void*, void*, void* created)
{
    return MakeScreen(CRestoreScreen_vtable, static_cast<void**>(created));
}

extern "C" HRESULT XS_STDCALL Create_00026c44(void*, void*, void* created) XS_REPLACE(00026c44);
extern "C" HRESULT XS_STDCALL Create_00026c44(void*, void*, void* created)
{
    return MakeScreen(CWipeScreen_vtable, static_cast<void**>(created));
}

// -- deleting a folder --------------------------------------------------------

// Goes down into the first folder found, empties it, removes it and starts its
// parent again. As on the console, a file that will not be deleted leaves its
// folder to be gone into over and over.
extern "C" int XS_STDCALL RemoveDirectoryTree(CProgressControl* progress, const char* path,
                                              KeepFile keep)
{
    const wchar_t* title = LocalisedString(0x16A);
    char folder[kPathSize];
    strncpy(folder, path, sizeof(folder) - 1);
    folder[sizeof(folder) - 1] = 0;
    const DWORD own = GetFileAttributesA(folder);
    if (own != 0xFFFFFFFF)
        ClearReadOnly(folder, own);

    bool failed = false;
    int depth = 0;
    for (;;) {
        char name[kPathSize];
        _snprintf(name, sizeof(name), "%s\\*", folder);
        name[sizeof(name) - 1] = 0;
        WIN32_FIND_DATAA found;
        const HANDLE find = FindFirstFileA(name, &found);
        bool descended = false;
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if (progress && progress->Cancelled()) {
                    FindClose(find);
                    return 2;
                }
                _snprintf(name, sizeof(name), "%s\\%s", folder, found.cFileName);
                name[sizeof(name) - 1] = 0;
                if (keep && keep(name))
                    continue;
                if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    strcpy(folder, name);
                    ++depth;
                    descended = true;
                    break;
                }
                wchar_t text[0x400];
                PrintWide(text, 0x400, title, name);
                text[0x3FF] = 0;
                if (progress)
                    progress->SetText(text);
                const DWORD attributes = GetFileAttributesA(name);
                if (attributes != 0xFFFFFFFF) {
                    ClearReadOnly(name, attributes);
                    if (DeleteFileA(name))
                        continue;
                }
                failed = true;
            } while (FindNextFileA(find, &found));
        }
        if (find != INVALID_HANDLE_VALUE)
            FindClose(find);
        if (descended)
            continue;

        if (depth <= 0)
            break;
        if (!RemoveDirectoryA(folder))
            failed = true;
        char* slash = strrchr(folder, '\\');
        if (!slash || slash - folder <= 3)
            break;
        *slash = 0;
        --depth;
    }
    return failed;
}

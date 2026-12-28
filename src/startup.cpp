// Starting the launcher, its main loop and what it draws over every screen. Written from
// the console's binary; names are descriptions.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <xtl.h>
#include <xonline.h>

#include "strings.h"
#include "config.h"
#include "dialogs.h"
#include "keyboard.h"
#include "launch.h"
#include "program_list.h"
#include "render_frame.h"
#include "settings.h"
#include "startup.h"
#include "storage.h"
#include "value_popups.h"
#include "saved_settings.h"
#include "sounds.h"

extern "C" DWORD WINAPI XWriteTitleInfoAndRebootA(const char* title, const char* drive,
                                                  DWORD dataType, DWORD titleId,
                                                  void* data);

extern "C" CXboxConfig g_config XS_ORIGINAL(001c5908);
extern "C" DWORD g_insertedUnits XS_ORIGINAL(001c5794);
extern "C" DWORD g_unitsChanged XS_ORIGINAL(001bdd80);
extern "C" const DWORD g_unitBits[] XS_ORIGINAL(001bc750);
extern "C" const DWORD g_unitChangeBits[] XS_ORIGINAL(001bdd88);
extern "C" char g_certSettingA XS_ORIGINAL(001c52a8);
extern "C" char g_certSettingB XS_ORIGINAL(001c52a9);
extern "C" bool g_startupDone XS_ORIGINAL(001c52b8);
extern "C" bool g_languageTried XS_ORIGINAL(001c62d1);
extern "C" bool g_debugAddress XS_ORIGINAL(001c62d2);
extern "C" char g_shutdownState[] XS_ORIGINAL(001c60c0);  // the program list's screen

extern "C" IDirect3DDevice8* g_device XS_ORIGINAL(001c5798);
extern "C" IDirectSound* g_directSound XS_ORIGINAL(001c579c);
extern "C" BOOL g_onlineStarted XS_ORIGINAL(001c57a0);
extern "C" BOOL g_dimmed XS_ORIGINAL(001c57ac);
extern "C" DWORD g_linkStatus XS_ORIGINAL(001c57b0);
extern "C" HANDLE g_pads[4] XS_ORIGINAL(001c57b4);
extern "C" XINPUT_STATE g_padStates[4] XS_ORIGINAL(001c57c8);
extern "C" const PadState* g_padPointers[4] XS_ORIGINAL(001c5820);
extern "C" BYTE g_startupBytes[5] XS_ORIGINAL(001c578c);
extern "C" DWORD g_direct3dFlag XS_ORIGINAL(001263c8);

// The frame's buffers, the list of titles being looked for and other objects whose
// classes are still the console's own.
extern "C" char g_tasks[] XS_ORIGINAL(001bdda8);

extern "C" CCommonControl* g_background XS_ORIGINAL(001c5788);
extern "C" CCommonControl* g_otherBackground XS_ORIGINAL(001c5784);
extern "C" CCommonControl* g_overlay XS_ORIGINAL(001c5780);
extern "C" CCommonControl* g_otherOverlay XS_ORIGINAL(001c577c);
extern "C" CTextControl* g_headingText XS_ORIGINAL(001c5764);
extern "C" CTextControl* g_titleText XS_ORIGINAL(001c5760);
extern "C" CTextControl* g_freeSpaceText XS_ORIGINAL(001c575c);
extern "C" CTextControl* g_helpText XS_ORIGINAL(001c5758);
extern "C" CTextControl* g_addressText XS_ORIGINAL(001c5754);
extern "C" CTextControl* g_versionText XS_ORIGINAL(001c5750);

extern "C" char g_backgroundDescription[] XS_ORIGINAL(001a7c6c);
extern "C" char g_otherBackgroundDescription[] XS_ORIGINAL(001a7ca4);
extern "C" char g_overlayDescription[] XS_ORIGINAL(001a7cdc);
extern "C" char g_otherOverlayDescription[] XS_ORIGINAL(001a7d14);
extern "C" char g_headingDescription[] XS_ORIGINAL(001a7f0c);
extern "C" char g_titleDescription[] XS_ORIGINAL(001a7f44);
extern "C" char g_freeSpaceDescription[] XS_ORIGINAL(001a7f7c);
extern "C" char g_helpDescription[] XS_ORIGINAL(001a7fec);
extern "C" char g_addressDescription[] XS_ORIGINAL(001a8024);
extern "C" char g_versionDescription[] XS_ORIGINAL(001a7fb4);
extern "C" char g_programListDescription[] XS_ORIGINAL(001a8554);
extern "C" ControlDescription g_keyboardDescription XS_ORIGINAL(001aae60);
extern "C" char TypeTextControlInfo[] XS_ORIGINAL(001a76e0);
extern "C" char TypeSwitchValue[] XS_ORIGINAL(001bcde8);
extern "C" char TypeRegionValue[] XS_ORIGINAL(001bcd24);

extern "C" void* XS_STDCALL LoadStrings(const char* path,
                                        const void* language) XS_REPLACE(000a1132);
extern "C" bool XS_THISCALL InputHeld(CMenuSystem* menu, int input) XS_REPLACE(0001aa14);
extern "C" bool XS_THISCALL InputHeld(CMenuSystem* menu, int input)
{
    return menu->m_held[input];
}
extern "C" bool LinkStatusChanged() XS_REPLACE(0001ede5);
// The console only notes the time of the first call here, and nothing reads it.
extern "C" void PollTitleScanner() XS_REPLACE(00021eed);
extern "C" void PollTitleScanner() {}
// RXDK's _vsnwprintf with the console's behaviour.
extern "C" int FormatArguments(wchar_t* out, size_t count, const wchar_t* format,
                               va_list arguments) __asm__("__vsnwprintf");

extern "C" HRESULT XS_STDCALL CreateFrame(void* context, int width,
                                          int height) XS_REPLACE(0001c4e4);
extern "C" HRESULT XS_THISCALL CreateTasks(void* hints, void* context) XS_REPLACE(00014fe8);
extern "C" void XS_THISCALL RunTasks(void* hints, CMenuSystem* menu) XS_REPLACE(000152cc);
extern "C" void XS_THISCALL DrawTasks(void* hints, void* surface) XS_REPLACE(0001555c);
extern "C" HRESULT XS_STDCALL RegisterMessageControl() XS_REPLACE(0001c187);
extern "C" HRESULT XS_STDCALL RegisterProgressControl() XS_REPLACE(0001c45c);

// What start-up registers, in the order it does.
extern "C" HRESULT XS_STDCALL RegisterPasscodeControl() XS_REPLACE(0002049b);
extern "C" HRESULT XS_STDCALL RegisterDateTimeControl() XS_REPLACE(00015dfb);
extern "C" HRESULT XS_STDCALL RegisterEnumEditControl() XS_REPLACE(00016507);
extern "C" void RegisterStrings() XS_REPLACE(0001fafd);
extern "C" void RegisterSettings() XS_REPLACE(00023695);
extern "C" HRESULT RegisterTextures() XS_REPLACE(00020bb7);
extern "C" HRESULT Register21eb0() XS_REPLACE(00021eb0);
extern "C" HRESULT Register23d1e() XS_REPLACE(00023d1e);
extern "C" HRESULT Register259fa() XS_REPLACE(000259fa);
extern "C" HRESULT Register25a37() XS_REPLACE(00025a37);
extern "C" HRESULT Register24b05() XS_REPLACE(00024b05);
extern "C" HRESULT Register1938c() XS_REPLACE(0001938c);
extern "C" HRESULT Register193b1() XS_REPLACE(000193b1);
extern "C" HRESULT Register193d6() XS_REPLACE(000193d6);
extern "C" HRESULT Register19be5() XS_REPLACE(00019be5);
extern "C" HRESULT Register1d866() XS_REPLACE(0001d866);
extern "C" HRESULT Register1d8a3() XS_REPLACE(0001d8a3);
extern "C" HRESULT Register1a134() XS_REPLACE(0001a134);
extern "C" HRESULT Register1a171() XS_REPLACE(0001a171);
extern "C" HRESULT Register1d841() XS_REPLACE(0001d841);
extern "C" HRESULT Register26d3d() XS_REPLACE(00026d3d);
extern "C" HRESULT Register14b87() XS_REPLACE(00014b87);
extern "C" HRESULT Register13c37() XS_REPLACE(00013c37);
extern "C" HRESULT Register13c74() XS_REPLACE(00013c74);
extern "C" HRESULT Register26d62() XS_REPLACE(00026d62);

extern "C" void XS_STDCALL RebootToDashboard(void* data) XS_REPLACE(0002a802);
extern "C" DWORD XS_STDCALL ReadLaunchData(DWORD* type, void* data,
                                           DWORD* titleId) XS_REPLACE(0002ab5b);
extern "C" void UpdateMemoryUnits() XS_REPLACE(0002abf3);
extern "C" BOOL LaunchedFromDisc() XS_REPLACE(0002ac7a);
extern "C" void UpdateFreeSpace() XS_REPLACE(0002b26b);
extern "C" void CreateSoundDevice() XS_REPLACE(0002b2f2);
extern "C" DWORD StartupFlags() XS_REPLACE(0002b543);
extern "C" bool XS_STDCALL ShowStartupSetting(DWORD id, DWORD remaining) XS_REPLACE(0002b659);
extern "C" void XS_STDCALL StartupStep(int result, void* flags) XS_REPLACE(0002b6aa);
extern "C" int ShutDown() XS_REPLACE(0002b7eb);
extern "C" int PollPads() XS_REPLACE(0002b85e);
extern "C" HRESULT CreateMainControls() XS_REPLACE(0002b95a);
extern "C" void RegisterAll() XS_REPLACE(0002bd57);
extern "C" void UpdateAddressText() XS_REPLACE(0002bf15);
extern "C" void CheckButtonCombinations() XS_REPLACE(0002c04c);
extern "C" DWORD DisplayWidth() XS_REPLACE(0002c1df);
extern "C" DWORD DisplayHeight() XS_REPLACE(0002c207);
extern "C" void XS_STDCALL SetBrightness(float scale) XS_REPLACE(0002c22f);
extern "C" void XS_STDCALL DrawSafeArea(IDirect3DDevice8* device, float percent,
                                        DWORD colour) XS_REPLACE(0002c3cb);
extern "C" HRESULT Initialise() XS_REPLACE(0002c46e);
extern "C" void DimWhenIdle() XS_REPLACE(0002c75c);
extern "C" int RunLauncher() XS_REPLACE(0002c7ff);
extern "C" void FormatString(XsString* to, DWORD id, ...) XS_REPLACE(0002caa3);

namespace {

const char kPartition1[] = "\\Device\\Harddisk0\\Partition1";
const char kPartition2[] = "\\Device\\Harddisk0\\Partition2";
const char kDisc[] = "\\Device\\CdRom0";
const char kStrings[] = "y:\\media\\xlaunch.strings";

const DWORD kLaunchDataSize = 0xC00;
const DWORD kDimAfter = 300000;  // five minutes
const DWORD kFreeSpaceEvery = 5000;

// StartupFlags: what is still to be asked or done before the list is used.
enum : DWORD {
    kChooseLanguage = 1,
    kSetClock = 2,
    kSetTimeZone = 4,
    kSetDaylight = 8,
    kSetName = 0x10,
    kSayFirstRun = 0x20,
};

bool g_timing;
DWORD g_usedAt;

wchar_t* Terminated(wchar_t* text, size_t count)
{
    text[count - 1] = 0;
    return text;
}

// A rectangle's outline as a line strip.
void DrawOutline(float left, float top, float right, float bottom, DWORD colour)
{
    struct Vertex {
        float x, y, z, rhw;
        DWORD colour;
    };
    const float z = 0.000001f, rhw = 1000000.0f;
    const Vertex corners[5] = {
        { left, bottom, z, rhw, colour }, { left, top, z, rhw, colour },
        { right, top, z, rhw, colour },   { right, bottom, z, rhw, colour },
        { left, bottom, z, rhw, colour },
    };
    D3DDevice_SetVertexShader(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    D3DDevice_SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    D3DDevice_SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    D3DDevice_DrawVerticesUP(D3DPT_LINESTRIP, 5, corners, sizeof(Vertex));
    D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    D3DDevice_SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
}

void SetRamp(float scale, D3DGAMMARAMP* ramp)
{
    for (int i = 0; i < 0x100; ++i) {
        const BYTE level = static_cast<BYTE>(static_cast<int>(i * scale));
        ramp->red[i] = ramp->green[i] = ramp->blue[i] = level;
    }
}

bool Failed(HRESULT hr) { return hr < 0; }

void SetAddressing(DWORD mode)
{
    D3DDevice_SetTextureStageState(0, D3DTSS_ADDRESSU, mode);
    D3DDevice_SetTextureStageState(0, D3DTSS_ADDRESSV, mode);
}

HRESULT MakeText(const char* description, CTextControl** text)
{
    CCommonControl* control;
    const HRESULT hr = CreateControl(g_controlContext, description, &control);
    if (hr >= 0)
        *text = ControlAs<CTextControl>(control, TypeTextControlInfo);
    return hr;
}

template <class T> T* SettingAs(DWORD id, char* type)
{
    return static_cast<T*>(DynamicCast(FindSetting(reinterpret_cast<void*>(id)), 0,
                                       TypeValueItem, type, FALSE));
}

}  // namespace

extern "C" const wchar_t* XS_STDCALL LocalisedString(DWORD id)
{
    const wchar_t* text = nullptr;
    if (g_controlContext)
        text = LookupString(g_controlContext, id);
    return text ? text : L"";
}

extern "C" void XS_STDCALL FormatSize(DWORD low, DWORD high, wchar_t* out, DWORD count)
{
    double size = static_cast<double>((static_cast<ULONGLONG>(high) << 32) | low);
    DWORD unit = 0x5B;  // the formats for bytes, KB, MB and GB
    while (!(size < 1024.0) && unit != 0x5E) {
        size *= 1.0 / 1024;
        ++unit;
    }
    PrintWide(out, count, LocalisedString(unit), size);
    out[count - 1] = 0;
}

extern "C" void XS_STDCALL RebootToDashboard(void* data)
{
    if (!HardDisk()->Exists("y:\\XBOXDASH.XBE"))
        return;
    char drive[0x105];
    _snprintf(drive, 0x104, "%s", kPartition2);
    drive[0x104] = 0;
    XWriteTitleInfoAndRebootA("XBOXDASH.XBE", drive, 1, 0, data);
}

// Takes what the last program left for this one, and frees it.
extern "C" DWORD XS_STDCALL ReadLaunchData(DWORD* type, void* data, DWORD* titleId)
{
    if (!type || !data || !titleId)
        return ERROR_INVALID_PARAMETER;
    if (!LaunchDataPage)
        return ERROR_NOT_FOUND;
    const BYTE* page = reinterpret_cast<const BYTE*>(LaunchDataPage);
    const DWORD* header = reinterpret_cast<const DWORD*>(page);
    *type = header[0];
    *titleId = header[1];
    if (header[0] == 1 || header[0] == 2)
        memcpy(data, page + 0x400, kLaunchDataSize);
    void* old = LaunchDataPage;
    LaunchDataPage = nullptr;
    MmFreeContiguousMemory(old);
    return ERROR_SUCCESS;
}

extern "C" void UpdateMemoryUnits()
{
    DWORD inserted, removed;
    g_unitsChanged = XGetDeviceChanges(XDEVICE_TYPE_MEMORY_UNIT, &inserted, &removed);
    if (!g_unitsChanged)
        return;
    for (int i = 0; i < kMemoryUnits; ++i) {
        if (removed & g_unitChangeBits[i]) {
            g_insertedUnits &= ~g_unitChangeBits[i];
            MemoryUnits()[i].Unmount();
        }
        if (inserted & g_unitChangeBits[i]) {
            g_insertedUnits |= g_unitChangeBits[i];
            MemoryUnits()[i].Mount(0);
        }
    }
}

extern "C" BOOL LaunchedFromDisc()
{
    return _strnicmp(XeImageFileName->Buffer, "\\Device\\Cdrom", 0xC) == 0;
}

extern "C" void UpdateFreeSpace()
{
    ULARGE_INTEGER available, total, free_;
    if (!GetDiskFreeSpaceExA("c:\\", &available, &total, &free_))
        return;
    wchar_t size[20];
    FormatSize(free_.LowPart, free_.HighPart, size, 20);
    wchar_t text[100];
    PrintWide(text, 100, LocalisedString(0x18), size);
    g_freeSpaceText->SetText(Terminated(text, 100), FALSE);
}

extern "C" void CreateSoundDevice()
{
    if (g_directSound) {
        g_directSound->Release();
        g_directSound = nullptr;
    }
    DirectSoundCreate(nullptr, &g_directSound, nullptr);
}

extern "C" HRESULT XS_STDCALL ResetDisplay(int width, int height, int widescreen)
{
    // The console asks for 640 by 480 whatever it is given.
    (void)width;
    (void)height;
    if (g_device) {
        g_frame.Detach();
        D3DDevice_Release();
        g_device = nullptr;
    }
    g_direct3dFlag = 0;
    IDirect3D8* direct3d = Direct3DCreate8(0);
    if (!direct3d)
        return E_FAIL;

    D3DPRESENT_PARAMETERS present = {};
    present.BackBufferWidth = 640;
    present.BackBufferHeight = 480;
    present.BackBufferFormat = D3DFMT_X8R8G8B8;
    present.BackBufferCount = 1;
    present.SwapEffect = D3DSWAPEFFECT_DISCARD;
    present.EnableAutoDepthStencil = FALSE;
    present.AutoDepthStencilFormat = D3DFMT_D24S8;
    if (XGetAVPack() == 1)
        present.Flags |= D3DPRESENTFLAG_INTERLACED;
    if (widescreen)
        present.Flags |= D3DPRESENTFLAG_WIDESCREEN;
    present.FullScreen_PresentationInterval = 0x80000001;
    present.FullScreen_RefreshRateInHz =
        g_config.AvRegion() == 0x800300 && !g_config.HasPal60() ? 50 : 60;

    const HRESULT hr = direct3d->CreateDevice(0, D3DDEVTYPE_HAL, nullptr,
                                              D3DCREATE_HARDWARE_VERTEXPROCESSING, &present,
                                              &g_device);
    if (g_device) {
        g_frame.Attach(g_device, 0, 0);
        D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        D3DDevice_SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        D3DDevice_SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    }
    return hr;
}

extern "C" DWORD StartupFlags()
{
    DWORD data[kLaunchDataSize / 4] = {};
    DWORD type = 0;
    DWORD titleId = 0;
    DWORD flags = 0;
    if (!ReadLaunchData(&type, data, &titleId) && type == 1) {
        const DWORD reason = data[2];
        if (data[0] == 1) {
            if (reason == 1)
                flags = kSayFirstRun;
            else
                RebootToDashboard(data);
        } else if (data[0] == 3) {
            if ((reason & ~7u) || titleId)
                RebootToDashboard(data);
            if (reason & 1)
                flags = kSetDaylight;
            if (reason & 2)
                flags |= kSetTimeZone;
            if (reason & 4)
                flags |= kSetClock;
        }
    }
    wchar_t name[0x3C];
    DWORD size = 0x3C;
    g_config.GetDebugName(name, &size);
    if (!name[0])
        flags |= kSetName;
    return flags;
}

// Puts up the pop-up that changes a setting; `remaining` is done when it closes.
extern "C" bool XS_STDCALL ShowStartupSetting(DWORD id, DWORD remaining)
{
    CValueItem* setting = FindSetting(reinterpret_cast<void*>(id));
    if (!setting)
        return false;
    setting->Reset();
    CPopupHandler* popup = setting->Handler();
    if (!popup)
        return false;
    return g_menuSystem->ShowPopup(popup, reinterpret_cast<void*>(remaining), StartupStep,
                                   false);
}

// One pop-up at a time, until nothing in `flags` is left.
extern "C" void XS_STDCALL StartupStep(int, void* context)
{
    const DWORD flags = reinterpret_cast<DWORD>(context);
    if (flags & kChooseLanguage) {
        g_languageTried = true;
        if (ShowStartupSetting(0x87, flags & ~kChooseLanguage))
            return;
    }
    if (g_languageTried) {
        if (wcscmp(reinterpret_cast<const wchar_t*>(g_settings), L"English"))
            ReloadForLanguage(flags);
        g_languageTried = false;
    }
    if ((flags & kSetClock) && ShowStartupSetting(0x86, flags & ~kSetClock))
        return;
    if ((flags & kSetTimeZone) && ShowStartupSetting(0x83, flags & ~kSetTimeZone))
        return;
    if (flags & kSetDaylight) {
        FindSetting(reinterpret_cast<void*>(0x84))->Reset();
        if (ShowStartupSetting(0x82, flags & ~kSetDaylight))
            return;
    }
    if ((flags & kSetName) && ShowStartupSetting(0x65, flags & ~kSetName))
        return;
    if ((flags & kSayFirstRun) &&
        ShowMessage(g_menuSystem, g_messageDescription, 0x2EE0,
                    static_cast<int>(flags & ~kSayFirstRun), 0,
                    reinterpret_cast<int>(&StartupStep)))
        return;
    g_startupDone = true;
}

extern "C" int ShutDown()
{
    if (g_device) {
        D3DDevice_Release();
        g_device = nullptr;
    }
    if (g_directSound) {
        g_directSound->Release();
        g_directSound = nullptr;
    }
    if (g_onlineStarted)
        XOnlineCleanup();
    HardDisk()->Unmap('C');
    HardDisk()->Unmap('Y');
    HardDisk()->Unmap('B');
    return 0;
}

extern "C" int PollPads()
{
    DWORD inserted, removed;
    if (XGetDeviceChanges(XDEVICE_TYPE_GAMEPAD, &inserted, &removed)) {
        for (DWORD i = 0; i < 4; ++i) {
            if ((removed & (1u << i)) && g_pads[i]) {
                XInputClose(g_pads[i]);
                g_pads[i] = nullptr;
                g_padPointers[i] = nullptr;
            }
            if (inserted & (1u << i)) {
                g_pads[i] = XInputOpen(XDEVICE_TYPE_GAMEPAD, i, 0, nullptr);
                if (g_pads[i])
                    g_padPointers[i] = reinterpret_cast<const PadState*>(&g_padStates[i]);
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        if (g_pads[i])
            XInputGetState(g_pads[i], &g_padStates[i]);
    }
    g_menuSystem->HandlePads(g_padPointers);
    return 0;
}

extern "C" HRESULT CreateMainControls()
{
    CCommonControl** full[] = { &g_background, &g_otherBackground, &g_overlay,
                                &g_otherOverlay };
    const char* descriptions[] = { g_backgroundDescription, g_otherBackgroundDescription,
                                   g_overlayDescription, g_otherOverlayDescription };
    HRESULT hr;
    for (int i = 0; i < 4; ++i) {
        if (Failed(hr = CreateControl(g_controlContext, descriptions[i], full[i])))
            return hr;
    }
    if (Failed(hr = MakeText(g_headingDescription, &g_headingText)) ||
        Failed(hr = MakeText(g_titleDescription, &g_titleText)) ||
        Failed(hr = MakeText(g_freeSpaceDescription, &g_freeSpaceText)) ||
        Failed(hr = MakeText(g_helpDescription, &g_helpText)) ||
        Failed(hr = MakeText(g_addressDescription, &g_addressText)) ||
        Failed(hr = MakeText(g_versionDescription, &g_versionText)))
        return hr;

    const RECT screen = { 0, 0, 640, 480 };
    CCommonControl* all[] = { g_background,    g_otherBackground, g_overlay,
                              g_otherOverlay,  g_headingText,     g_titleText,
                              g_freeSpaceText, g_helpText,        g_addressText,
                              g_versionText };
    for (CCommonControl* control : all) {
        control->SetBounds(&screen);
        control->SetOrigin(640, 480);
    }

    hr = CreateTasks(g_tasks, g_controlContext);
    if (hr >= 0) {
        wchar_t version[0x80];
        PrintWide(version, 0x80, L"%hs", "1.00.5849.1");
        g_versionText->SetText(Terminated(version, 0x80), FALSE);
        UpdateFreeSpace();
    }
    return hr;
}

// The menu system, and the two controls its message boxes are made from.
extern "C" HRESULT XS_STDCALL CreateFrame(void*, int width, int height)
{
    if (g_menuSystem)
        return E_FAIL;
    CMenuSystem* menu = static_cast<CMenuSystem*>(xs_new(0x258));
    g_menuSystem = menu ? menu->Construct(width, height) : nullptr;
    if (!g_menuSystem)
        return E_OUTOFMEMORY;
    RegisterMessageControl();
    RegisterProgressControl();
    return S_OK;
}

// Stops at the first that fails.
extern "C" void RegisterAll()
{
    if (CreateFrame(g_controlContext, 640, 480) < 0)
        return;
    RegisterStrings();
    RegisterSettings();
    HRESULT(*const first[])() = { RegisterTextures, Register21eb0, Register23d1e,
                                  Register259fa, Register25a37 };
    for (auto step : first) {
        if (step() < 0)
            return;
    }
    if (RegisterPasscodeControl() < 0 || RegisterDateTimeControl() < 0 ||
        RegisterEnumEditControl() < 0)
        return;
    HRESULT(*const rest[])() = { Register24b05, Register1938c, Register193b1, Register193d6,
                                 Register19be5, Register1d866, Register1d8a3, Register1a134,
                                 Register1a171, Register1d841, Register26d3d, Register14b87,
                                 Register13c37, Register13c74, Register26d62 };
    for (auto step : rest) {
        if (step() < 0)
            return;
    }
    if (CVirtualKeyboard::Create(g_controlContext, &g_keyboardDescription) < 0)
        return;
    reinterpret_cast<CLaunchMenu*>(g_shutdownState)
        ->InitBody(g_controlContext,
                   reinterpret_cast<const ControlDescription*>(g_programListDescription));
    g_menuSystem->m_unknown04 = reinterpret_cast<DWORD>(g_shutdownState);
}

extern "C" void UpdateAddressText()
{
    bool title = false;
    bool changed = false;
    if (g_menuSystem) {
        // Holding input 4 where it has no use shows the title address.
        if (InputHeld(g_menuSystem, 4) && !g_menuSystem->GetButtonHint(4))
            title = true;
        changed = g_debugAddress != title;
    }
    const bool linkChanged = LinkStatusChanged();
    if (!(linkChanged || changed) || !g_addressText)
        return;
    XNADDR address;
    const DWORD found = title ? XNetGetTitleXnAddr(&address) : XNetGetDebugXnAddr(&address);
    if (!found)
        return;
    g_debugAddress = title;
    wchar_t name[0x3C];
    DWORD size = 0x3C;
    g_config.GetDebugName(name, &size);
    const BYTE* ip = reinterpret_cast<const BYTE*>(&address.ina);
    wchar_t text[0x200];
    PrintWide(text, 0x200, title ? L"%s (%d.%d.%d.%d T)" : L"%s (%d.%d.%d.%d)", name, ip[0],
              ip[1], ip[2], ip[3]);
    g_addressText->SetText(Terminated(text, 0x200), FALSE);
}

// Held button combinations that change the video mode.
extern "C" void CheckButtonCombinations()
{
    CMenuSystem* menu = g_menuSystem;
    if (!InputHeld(menu, 6) || !InputHeld(menu, 7))
        return;
    DWORD region;
    if (InputHeld(menu, 0xC) || InputHeld(menu, 0xD)) {
        CIntegerValue* value = SettingAs<CIntegerValue>(0x9A, TypeSwitchValue);
        if (value)
            value->Set(InputHeld(menu, 0xC) ? 0x1117 : 0x1116);
        region = 0x1102;
    } else if (InputHeld(menu, 0xE)) {
        region = 0x1100;
    } else if (InputHeld(menu, 0xF)) {
        region = 0x1101;
    } else {
        return;
    }
    CIntegerValue* value = SettingAs<CIntegerValue>(0x8A, TypeRegionValue);
    if (value)
        value->Set(region);
}

extern "C" DWORD DisplayWidth()
{
    D3DDISPLAYMODE mode = {};
    D3DDevice_GetDisplayMode(&mode);
    return mode.Width;
}

extern "C" DWORD DisplayHeight()
{
    D3DDISPLAYMODE mode = {};
    D3DDevice_GetDisplayMode(&mode);
    return mode.Height;
}

extern "C" void XS_STDCALL SetBrightness(float scale)
{
    D3DGAMMARAMP ramp;
    SetRamp(scale, &ramp);
    D3DDevice_SetGammaRamp(0, &ramp);
}

// The outline of the middle `percent` of the screen.
extern "C" void XS_STDCALL DrawSafeArea(IDirect3DDevice8*, float percent, DWORD colour)
{
    const float width = static_cast<float>(DisplayWidth());
    const float height = static_cast<float>(DisplayHeight());
    const float left = (width - width * percent * 0.01f) * 0.5f;
    const float top = (height - height * percent * 0.01f) * 0.5f;
    DrawOutline(left, top, width - left, height - top, colour);
}

extern "C" HRESULT Initialise()
{
    XInitDevices(0, nullptr);
    XSetFileCacheSize(0x200000);
    HardDisk()->Map('C', kPartition1);
    HardDisk()->Map('Y', kPartition2);
    HardDisk()->Map('A', kDisc);
    DWORD flags = StartupFlags();

    if (LaunchedFromDisc()) {
        HardDisk()->Map('B', kDisc);
    } else {
        // B: is the dashboard's folder when it is there.
        char path[] = "\\Device\\Harddisk0\\partition2\\xodash\\media\\tahoma.ttf";
        ANSI_STRING name = { sizeof(path) - 1, sizeof(path), path };
        OBJECT_ATTRIBUTES attributes = { nullptr, &name, 0x40 };
        IO_STATUS_BLOCK status;
        HANDLE file;
        const char* folder = kPartition2;
        if (NtOpenFile(&file, 0x80100000, &attributes, &status, FILE_SHARE_READ, 0x10) >= 0) {
            // The console closes the name instead of the file.
            NtClose(reinterpret_cast<HANDLE>(&name));
            folder = "\\Device\\Harddisk0\\Partition2\\XODash";
        }
        HardDisk()->Map('B', folder);
    }

    AsSavedSettings(g_settings)->Load();
    g_controlContext = LoadStrings(kStrings, g_settings);
    if (g_controlContext == INVALID_HANDLE_VALUE) {
        flags |= kChooseLanguage;
        g_controlContext = LoadStrings(kStrings, L"English");
        if (g_controlContext == INVALID_HANDLE_VALUE)
            return E_FAIL;
    }

    ResetDisplay(640, 480, 0);
    CreateSoundDevice();
    reinterpret_cast<CSoundBank*>(g_sounds)->Load(g_directSound);
    const wchar_t* unitName = LocalisedString(0x125C);
    for (int i = 0; i < kMemoryUnits; ++i)
        MemoryUnits()[i].SetPosition(unitName, i / 2, i % 2);
    g_insertedUnits = XGetDevices(XDEVICE_TYPE_MEMORY_UNIT);
    for (int i = 0; i < kMemoryUnits; ++i) {
        if (g_insertedUnits & g_unitChangeBits[i])
            MemoryUnits()[i].Mount(0);
    }
    g_config.CheckKeyAndReload();
    XONLINE_STARTUP_PARAMS online = {};
    if (XOnlineStartup(&online) >= 0)
        g_onlineStarted = TRUE;
    g_linkStatus = XNetGetEthernetLinkStatus();
    memset(g_startupBytes, 0, sizeof(g_startupBytes));

    RegisterAll();
    const HRESULT hr = CreateMainControls();
    if (hr < 0)
        return hr;
    g_menuSystem->m_unknown04 = reinterpret_cast<DWORD>(g_shutdownState);
    g_menuSystem->SetScreen(reinterpret_cast<CMenuScreen*>(g_shutdownState));
    StartupStep(0, reinterpret_cast<void*>(flags));
    return S_OK;
}

extern "C" void DimWhenIdle()
{
    if (!g_timing) {
        g_timing = true;
        g_usedAt = GetTickCount();
    }
    if (!g_menuSystem->m_idle) {
        g_usedAt = GetTickCount();
        if (g_dimmed) {
            g_dimmed = FALSE;
            SetBrightness(0.9f);
        }
    }
    if (GetTickCount() - g_usedAt > kDimAfter && !g_dimmed) {
        g_dimmed = TRUE;
        SetBrightness(0.15f);
    }
}

// main(). Returns only if the launcher could not start.
extern "C" int RunLauncher()
{
    DWORD measured = 0;
    if (Initialise() < 0)
        return 0;
    SetAddressing(D3DTADDRESS_CLAMP);
    for (;;) {
        PollPads();
        void* surface = g_frame.Begin();
        if (surface) {
            (g_menuSystem->Query5() == 1 ? g_background : g_otherBackground)->Draw(surface);
            const DWORD now = GetTickCount();
            if (static_cast<int>(now - measured) > static_cast<int>(kFreeSpaceEvery)) {
                measured = now;
                UpdateFreeSpace();
            }
            UpdateMemoryUnits();
            CheckButtonCombinations();
            DimWhenIdle();
            PollTitleScanner();
            UpdateAddressText();
            g_menuSystem->HandleInput(reinterpret_cast<void*>(GetTickCount()), 0);
            RunTasks(g_tasks, g_menuSystem);
            g_menuSystem->Draw(surface);
            if (g_menuSystem->Query3())
                g_otherOverlay->Draw(surface);
            if (g_menuSystem->Query4())
                g_overlay->Draw(surface);
            DrawTasks(g_tasks, surface);
            g_headingText->Draw(surface);
            if (g_menuSystem->m_titleStale)
                g_titleText->SetText(g_menuSystem->Title(), FALSE);
            g_titleText->Draw(surface);
            g_addressText->Draw(surface);
            g_versionText->Draw(surface);
            g_freeSpaceText->Draw(surface);
            if (g_menuSystem->m_helpStale) {
                g_helpText->SetColour(g_menuSystem->m_helpColour);
                g_menuSystem->m_helpStale = false;
                g_helpText->SetText(g_menuSystem->m_help, g_menuSystem->m_helpFlag);
            }
            g_helpText->Draw(surface);
        }
        g_frame.End();
        SetAddressing(D3DTADDRESS_WRAP);
        if (g_certSettingB)
            DrawSafeArea(g_device, 90.0f, 0xFFFFFF00);
        if (g_certSettingA)
            DrawSafeArea(g_device, 85.0f, 0xFFFFFFFF);
        D3DDevice_Swap(0);
    }
}

// Formats a string from the table into `to`.
extern "C" void FormatString(XsString* to, DWORD id, ...)
{
    wchar_t text[0x1000];
    va_list arguments;
    va_start(arguments, id);
    FormatArguments(text, 0x1000, LocalisedString(id), arguments);
    va_end(arguments);
    StringAssign(to, Terminated(text, 0x1000));
}

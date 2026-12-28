// The kinds of control and screen a description can name, and what start-up
// registers for them. Written from the console's binary.
#include <xtl.h>

#include "menu.h"
#include "variables.h"

namespace {

typedef HRESULT(XS_STDCALL* ControlCreate)(void* context, const void* description,
                                           CCommonControl** created);
typedef HRESULT(XS_STDCALL* ScreenCreate)(void* context, void* description,
                                          CMenuScreen** created);

struct ControlKind {
    DWORD group;  // matches the description's first word
    DWORD type;   // and its third
    ControlCreate create;
};

struct ScreenKind {
    DWORD type;
    ScreenCreate create;
};

struct BuiltInKind {
    DWORD group;
    ControlCreate create;
};

// The console keeps these in C++ library containers. It registers 7 control and
// 11 screen kinds.
const int kMost = 32;
ControlKind s_controls[kMost];
ScreenKind s_screens[kMost];
int s_controlCount;
int s_screenCount;

}  // namespace

// The functions that make each kind, most of them in other files of src/.
#define MADE_BY(address) \
    extern "C" HRESULT XS_STDCALL Create_##address(void*, void*, void*) XS_REPLACE(address)
// How each kind the description's first word can name is made.
MADE_BY(000a8040);  // composite
MADE_BY(000a8140);  // text
MADE_BY(000a82b0);  // list
MADE_BY(000a8400);  // picture from a file
MADE_BY(000a8580);  // a title's picture
MADE_BY(000a86b0);  // picture from a texture
MADE_BY(000a87f0);  // frame
MADE_BY(000a8a00);  // grid

#define BUILT_IN(group, address) {group, reinterpret_cast<ControlCreate>(Create_##address)}
static const BuiltInKind g_builtInControls[8] = {
    BUILT_IN(0, 000a8040),
    BUILT_IN(1, 000a8140),
    BUILT_IN(2, 000a82b0),
    BUILT_IN(3, 000a8400),
    BUILT_IN(4, 000a8580),
    BUILT_IN(5, 000a86b0),
    BUILT_IN(6, 000a87f0),
    BUILT_IN(7, 000a8a00),
};

// Registering a kind again replaces how it is made.
extern "C" bool XS_STDCALL RegisterControlType(const void* type) XS_REPLACE(000a2510);
extern "C" bool XS_STDCALL RegisterControlType(const void* type)
{
    const ControlKind& kind = *static_cast<const ControlKind*>(type);
    for (int i = 0; i < s_controlCount; ++i) {
        if (s_controls[i].group == kind.group && s_controls[i].type == kind.type) {
            s_controls[i].create = kind.create;
            return true;
        }
    }
    if (s_controlCount == kMost)
        return false;
    s_controls[s_controlCount++] = kind;
    return true;
}

extern "C" HRESULT XS_STDCALL CreateControl(void* context, const void* description,
                                            CCommonControl** created) XS_REPLACE(000a25b0);
extern "C" HRESULT XS_STDCALL CreateControl(void* context, const void* description,
                                            CCommonControl** created)
{
    *created = nullptr;
    const DWORD* words = static_cast<const DWORD*>(description);
    if (words[2]) {
        for (int i = 0; i < s_controlCount; ++i) {
            if (s_controls[i].group == words[0] && s_controls[i].type == words[2])
                return s_controls[i].create(context, description, created);
        }
    }
    for (const BuiltInKind& kind : g_builtInControls) {
        if (kind.group == words[0])
            return kind.create(context, description, created);
    }
    return E_INVALIDARG;
}

extern "C" HRESULT XS_STDCALL RegisterScreenType(const void* type) XS_REPLACE(0001ca54);
extern "C" HRESULT XS_STDCALL RegisterScreenType(const void* type)
{
    const ScreenKind& kind = *static_cast<const ScreenKind*>(type);
    if (!kind.type || s_screenCount == kMost)
        return E_INVALIDARG;
    for (int i = 0; i < s_screenCount; ++i) {
        if (s_screens[i].type == kind.type)
            return E_INVALIDARG;
    }
    s_screens[s_screenCount++] = kind;
    return S_OK;
}

// Type 0 is the ordinary menu screen.
extern "C" HRESULT XS_STDCALL CreateScreen(void* context, void* type, void* description,
                                           CMenuScreen** created) XS_REPLACE(0001c0c3);
extern "C" HRESULT XS_STDCALL CreateScreen(void* context, void* type, void* description,
                                           CMenuScreen** created)
{
    *created = nullptr;
    if (!type) {
        return CStdMenuScreen::Create(context,
                                      static_cast<const ControlDescription*>(description),
                                      reinterpret_cast<CStdMenuScreen**>(created));
    }
    for (int i = 0; i < s_screenCount; ++i) {
        if (s_screens[i].type == reinterpret_cast<DWORD>(type))
            return s_screens[i].create(context, description, created);
    }
    return E_INVALIDARG;
}

// -- what start-up registers --------------------------------------------------

MADE_BY(00012d5e);  // certification tools screen
MADE_BY(0001d2da);  // memory unit screen
MADE_BY(0001d6c2);  // unit chooser
MADE_BY(0001d792);  // unit actions
MADE_BY(00021d27);  // sub-menu entry
MADE_BY(0002452f);  // setting value screen
MADE_BY(0002585c);  // setting value entry
MADE_BY(0002592b);  // setting value entry, the other kind
extern "C" HRESULT XS_STDCALL Create_000139a4(void*, void*, void*) XS_REPLACE(000139a4);  // utility partition chooser
extern "C" HRESULT XS_STDCALL Create_00013a5b(void*, void*, void*) XS_REPLACE(00013a5b);  // saved game title chooser
extern "C" HRESULT XS_STDCALL Create_00023b12(void*, void*, void*) XS_REPLACE(00023b12);
extern "C" HRESULT XS_STDCALL Create_00026b59(void*, void*, void*) XS_REPLACE(00026b59);  // wipe confirmation
extern "C" HRESULT XS_STDCALL Create_00026c44(void*, void*, void*) XS_REPLACE(00026c44);  // restore confirmation

typedef HRESULT(XS_STDCALL* Creator)(void*, void*, void*);

static HRESULT Control(DWORD type, Creator create)
{
    const ControlKind kind = {0, type, reinterpret_cast<ControlCreate>(create)};
    return RegisterControlType(&kind) ? S_OK : E_FAIL;
}

static HRESULT Screen(DWORD type, Creator create)
{
    const ScreenKind kind = {type, reinterpret_cast<ScreenCreate>(create)};
    return RegisterScreenType(&kind);
}

#define REGISTER(name, address, call)             \
    extern "C" HRESULT name() XS_REPLACE(address); \
    extern "C" HRESULT name() { return call; }

REGISTER(Register21eb0, 00021eb0, Control(0x66, Create_00021d27))
REGISTER(Register23d1e, 00023d1e, Control(0x73, Create_00023b12))
REGISTER(Register259fa, 000259fa, Control(0x67, Create_0002585c))
REGISTER(Register25a37, 00025a37, Control(0x68, Create_0002592b))
REGISTER(Register1d866, 0001d866, Control(0x6f, Create_0001d6c2))
REGISTER(Register1d8a3, 0001d8a3, Control(0x70, Create_0001d792))
REGISTER(Register13c37, 00013c37, Control(0x74, Create_000139a4))
REGISTER(Register13c74, 00013c74, Control(0x76, Create_00013a5b))
REGISTER(Register24b05, 00024b05, Screen(1, Create_0002452f))
REGISTER(Register1d841, 0001d841, Screen(6, Create_0001d2da))
REGISTER(Register26d3d, 00026d3d, Screen(0xb, Create_00026b59))
REGISTER(Register26d62, 00026d62, Screen(0xa, Create_00026c44))

// The certification screen's settings are made with it.
extern "C" void* XS_THISCALL ConstructEepromSum(void*) XS_REPLACE(000149bd);
extern "C" void* XS_THISCALL ConstructFactorySum(void*) XS_REPLACE(000149f2);
extern "C" void* XS_THISCALL ConstructUserSum(void*) XS_REPLACE(00014a27);
extern "C" void* XS_THISCALL ConstructEncryptedSum(void*) XS_REPLACE(00014a5c);

extern "C" void CreateChecksumSettings() XS_REPLACE(00014a91);
extern "C" void CreateChecksumSettings()
{
    if (g_eepromSumSetting)
        return;
    const struct {
        void*(XS_THISCALL* construct)(void*);
        void** setting;
    } sums[] = {{ConstructEepromSum, &g_eepromSumSetting},
                {ConstructFactorySum, &g_factorySumSetting},
                {ConstructUserSum, &g_userSumSetting},
                {ConstructEncryptedSum, &g_encryptedSumSetting}};
    for (const auto& sum : sums) {
        void* memory = xs_new(0x24);
        *sum.setting = memory ? sum.construct(memory) : nullptr;
    }
}

extern "C" HRESULT Register14b87() XS_REPLACE(00014b87);
extern "C" HRESULT Register14b87()
{
    CreateChecksumSettings();
    return Screen(0xc, Create_00012d5e);
}

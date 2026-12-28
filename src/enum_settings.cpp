// The settings that are picked from a list, and the date and time.
#include <string.h>
#include <wchar.h>

#include "strings.h"
#include "startup.h"
#include "config.h"
#include "value_popups.h"
#include "dialogs.h"
#include "program_list.h"
#include "saved_settings.h"


extern "C" bool g_savedShowIcons XS_ORIGINAL(001c52ba);
static const wchar_t* SavedLanguage() { return reinterpret_cast<const wchar_t*>(g_settings); }

extern "C" const struct {
    DWORD language;
    DWORD stringId;
} g_languages[9] XS_ORIGINAL(001bcb98);
extern "C" bool g_randomSeeded XS_ORIGINAL(001c5498);
extern "C" int XsRandom() XS_ORIGINAL(00093865);
extern "C" void XsSeedRandom(unsigned seed) XS_ORIGINAL(00093858);
extern "C" unsigned XsTime(void* result) XS_ORIGINAL(00093887);

// Restarting the console: the program list stops looking for titles first.
extern "C" char g_shutdownState[] XS_ORIGINAL(001c60c0);

[[noreturn]] static void Restart(int routine)
{
    reinterpret_cast<CLaunchMenu*>(g_shutdownState)->StopScanning();
    // What the original does here through the processor block: tell whatever
    // has hooked shutting down.
    char* block;
    __asm__("movl %%fs:0x20, %0" : "=r"(block));
    void** hook = *reinterpret_cast<void***>(block + 0x250);
    if (hook)
        reinterpret_cast<void(XS_STDCALL*)(int, int)>(hook[5])(2, 0);
    HalReturnToFirmware(static_cast<FIRMWARE_REENTRY>(routine));
}

extern "C" char TypeEnumControl[] XS_ORIGINAL(001bc4a0);
extern "C" char TypeDateControl[] XS_ORIGINAL(001bc414);
extern "C" void* const EnumValue_table[] XS_ORIGINAL(0007bae4);
extern "C" void* const DateTimeValue_table[] XS_ORIGINAL(0007c6dc);

// A control made from a description, cast to what the setting drives. Its
// pop-up handler is at 0x64.
static void MakeControl(const void* description, char* type, void*& control)
{
    CCommonControl* made;
    if (CreateControl(g_controlContext, description, &made) >= 0)
        control = DynamicCast(made, 0, TypeCommonControl, type, FALSE);
}

static CPopupHandler* HandlerOf(void* control)
{
    return control ? reinterpret_cast<CPopupHandler*>(static_cast<char*>(control) + 0x64)
                   : nullptr;
}

// A setting picked from a list of string identifiers.
class CEnumValueItem : public CValueItem {
public:
    virtual void* Destroy(unsigned flags);  // 9
    virtual bool Set(DWORD id);             // 10
    virtual DWORD Get();                    // 11

    CEnumValueItem* Construct(const void* description) XS_REPLACE(00022bf9);
    void Destruct() XS_REPLACE(00016544);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00016595);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(00015f43);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(00016590);
    CPopupHandler* HandlerBody() XS_REPLACE(000161b8);

    const void* m_description;  // 24
    void* m_control;            // 28
};

static_assert(sizeof(CEnumValueItem) == 0x2c);

CEnumValueItem* CEnumValueItem::Construct(const void* description)
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = EnumValue_table;
    m_description = description;
    m_control = nullptr;
    return this;
}

void CEnumValueItem::Destruct()
{
    *reinterpret_cast<void* const**>(this) = EnumValue_table;
    if (m_control)
        static_cast<CCommonControl*>(m_control)->Destroy(1);
    DestroyListeners(&m_allocator);
}

void* CEnumValueItem::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

bool CEnumValueItem::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD size = *count;
    wcsncpy(text, LocalisedString(Get()), size);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

bool CEnumValueItem::SetTextBody(const wchar_t*) { return false; }

CPopupHandler* CEnumValueItem::HandlerBody()
{
    if (!m_control)
        MakeControl(m_description, TypeEnumControl, m_control);
    if (m_control)
        static_cast<CEnumEditControl*>(m_control)->Attach(
            reinterpret_cast<CChoiceValue*>(this));
    return HandlerOf(m_control);
}

// -- CTimeZoneValue
extern "C" void* const TimeZoneValue_table[] XS_ORIGINAL(0007c710);
extern "C" char TimeZoneValue_description[] XS_ORIGINAL(001b3314);

class CTimeZoneValue : public CEnumValueItem {
public:
    CTimeZoneValue* Construct() XS_REPLACE(00022d14);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00022d83);
    DWORD StateBody() XS_REPLACE(00022d80);
    bool ResetBody() XS_REPLACE(00022201);
    bool SetBody(DWORD id) XS_REPLACE(000221d2);
    DWORD GetBody() XS_REPLACE(000221c2);
};

CTimeZoneValue* CTimeZoneValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = TimeZoneValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = TimeZoneValue_table;
    Register(0x83, 0xbf, 0x3c8d, 0x36ca);
    return this;
}

void* CTimeZoneValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CTimeZoneValue::StateBody() { return 0; }

// Back to the usual zone for the game region.
bool CTimeZoneValue::ResetBody()
{
    const DWORD region = g_config.GameRegion();
    return Set(region == 2 ? 0x274c : region == 4 ? 0x2729 : 0x271b);
}

bool CTimeZoneValue::SetBody(DWORD id)
{
    if (g_config.SetTimeZone(id) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CTimeZoneValue::GetBody() { return g_config.TimeZone()->id; }

// -- CUseDaylightSavings
extern "C" void* const UseDaylightSavings_table[] XS_ORIGINAL(0007c750);
extern "C" char UseDaylightSavings_description[] XS_ORIGINAL(001b3594);

class CUseDaylightSavings : public CEnumValueItem {
public:
    CUseDaylightSavings* Construct() XS_REPLACE(00022dab);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00022e27);
    DWORD StateBody() XS_REPLACE(00022e17);
    bool ResetBody() XS_REPLACE(00022e1a);
    bool SetBody(DWORD id) XS_REPLACE(0002225b);
    DWORD GetBody() XS_REPLACE(0002223d);
};

CUseDaylightSavings* CUseDaylightSavings::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = UseDaylightSavings_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = UseDaylightSavings_table;
    Register(0x84, 0x1004, 0x3c8e, 0x36cb);
    return this;
}

void* CUseDaylightSavings::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CUseDaylightSavings::StateBody() { return 0; }

bool CUseDaylightSavings::ResetBody() { return Set(0x1005); }

bool CUseDaylightSavings::SetBody(DWORD id)
{
    DWORD flags = g_config.MiscFlags();
    if (id == 0x1005)
        flags &= ~2u;
    else if (id == 0x1006)
        flags |= 2;
    else
        return false;
    if (g_config.SetMiscFlags(flags) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CUseDaylightSavings::GetBody() { return (g_config.MiscFlags() & 2) ? 0x1006 : 0x1005; }

// -- CAutoLogonValue
extern "C" void* const AutoLogonValue_table[] XS_ORIGINAL(0007c790);
extern "C" char AutoLogonValue_description[] XS_ORIGINAL(001b3814);

class CAutoLogonValue : public CEnumValueItem {
public:
    CAutoLogonValue* Construct() XS_REPLACE(00022e4f);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00022ebe);
    DWORD StateBody() XS_REPLACE(00022ebb);
    bool SetBody(DWORD id) XS_REPLACE(000222d5);
    DWORD GetBody() XS_REPLACE(000222b7);
};

CAutoLogonValue* CAutoLogonValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = AutoLogonValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = AutoLogonValue_table;
    Register(0x85, 0x1036, 0x3c8f, 0x36cc);
    return this;
}

void* CAutoLogonValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CAutoLogonValue::StateBody() { return 0; }

bool CAutoLogonValue::SetBody(DWORD id)
{
    DWORD flags = g_config.MiscFlags();
    if (id == 0x1037)
        flags &= ~4u;
    else if (id == 0x1038)
        flags |= 4;
    else
        return false;
    if (g_config.SetMiscFlags(flags) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CAutoLogonValue::GetBody() { return (g_config.MiscFlags() & 4) ? 0x1038 : 0x1037; }

// -- CLanguageValue
extern "C" void* const LanguageValue_table[] XS_ORIGINAL(0007c7d0);
extern "C" char LanguageValue_description[] XS_ORIGINAL(001b40d4);

class CLanguageValue : public CEnumValueItem {
public:
    CLanguageValue* Construct() XS_REPLACE(00022ee6);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00022f5f);
    DWORD StateBody() XS_REPLACE(00022f52);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(00022331);
    bool ResetBody() XS_REPLACE(00022f55);
    bool SetBody(DWORD id) XS_REPLACE(000223f0);
    DWORD GetBody() XS_REPLACE(000223a6);
};

CLanguageValue* CLanguageValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = LanguageValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = LanguageValue_table;
    Register(0x86, 0xc0, 0x3c90, 0x36ce);
    return this;
}

void* CLanguageValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CLanguageValue::StateBody() { return 0; }

bool CLanguageValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD language = g_config.Language();
    DWORD name = 0x1077;
    for (int i = 0; i < 9; i++) {
        if (g_languages[i].language == language) {
            name = g_languages[i].stringId;
            break;
        }
    }
    const DWORD size = *count;
    PrintWide(text, size - 1, LocalisedString(name), language);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

bool CLanguageValue::ResetBody() { return Set(1); }

// 10 picks a language code that no title has a translation for.
bool CLanguageValue::SetBody(DWORD id)
{
    if (id == 10) {
        if (!g_randomSeeded) {
            g_randomSeeded = true;
            XsSeedRandom(XsTime(nullptr));
        }
        id = XsRandom() % 0x7ff6 + 10;
    }
    if (g_config.SetLanguage(id) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CLanguageValue::GetBody() { return g_config.Language(); }

// -- CLauncherLanguageValue
extern "C" void* const LauncherLanguageValue_table[] XS_ORIGINAL(0007c810);
extern "C" char LauncherLanguageValue_description[] XS_ORIGINAL(001b4354);

class CLauncherLanguageValue : public CEnumValueItem {
public:
    CLauncherLanguageValue* Construct() XS_REPLACE(00022f87);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00022ff6);
    DWORD StateBody() XS_REPLACE(00022ff3);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(00022934);
    bool ResetBody() XS_REPLACE(0002248e);
    bool SetBody(DWORD id) XS_REPLACE(00022461);
    DWORD GetBody() XS_REPLACE(00022971);
};

CLauncherLanguageValue* CLauncherLanguageValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = LauncherLanguageValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = LauncherLanguageValue_table;
    Register(0x87, 0xc1, 0x3c91, 0x36cf);
    return this;
}

void* CLauncherLanguageValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CLauncherLanguageValue::StateBody() { return 0; }

bool CLauncherLanguageValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD size = *count;
    wcsncpy(text, SavedLanguage(), size);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

bool CLauncherLanguageValue::ResetBody()
{
    AsSavedSettings(g_settings)->SetLanguage(L"English");
    NotifyChanged();
    return true;
}

bool CLauncherLanguageValue::SetBody(DWORD id)
{
    AsSavedSettings(g_settings)->SetLanguage(LocalisedString(id));
    NotifyChanged();
    return true;
}

// The languages are saved by name.
DWORD CLauncherLanguageValue::GetBody()
{
    for (DWORD id = 0x1086; id <= 0x1087; id++) {
        if (!wcscmp(SavedLanguage(), LocalisedString(id)))
            return id;
    }
    return 0;
}

// -- CLauncherViewValue
extern "C" void* const LauncherViewValue_table[] XS_ORIGINAL(0007c850);
extern "C" char LauncherViewValue_description[] XS_ORIGINAL(001b45d4);

class CLauncherViewValue : public CEnumValueItem {
public:
    CLauncherViewValue* Construct() XS_REPLACE(0002301e);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(0002308d);
    DWORD StateBody() XS_REPLACE(0002308a);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(000224b2);
    bool SetBody(DWORD id) XS_REPLACE(000224f8);
    DWORD GetBody() XS_REPLACE(000229bc);
};

CLauncherViewValue* CLauncherViewValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = LauncherViewValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = LauncherViewValue_table;
    Register(0x88, 0x1091, 0x1094, 0x1095);
    return this;
}

void* CLauncherViewValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CLauncherViewValue::StateBody() { return 0; }

bool CLauncherViewValue::FormatBody(wchar_t* text, DWORD* count)
{
    const wchar_t* name = LocalisedString(Get());
    const DWORD size = *count;
    PrintWide(text, size, name);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

bool CLauncherViewValue::SetBody(DWORD id)
{
    AsSavedSettings(g_settings)->SetNoIconView(id == 0x1093);
    NotifyChanged();
    return true;
}

DWORD CLauncherViewValue::GetBody() { return g_savedShowIcons ? 0x1093 : 0x1092; }

// -- CGameRegionValue
extern "C" void* const GameRegionValue_table[] XS_ORIGINAL(0007c890);
extern "C" char GameRegionValue_description[] XS_ORIGINAL(001b491c);

class CGameRegionValue : public CEnumValueItem {
public:
    CGameRegionValue* Construct() XS_REPLACE(000230b5);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00023124);
    DWORD StateBody() XS_REPLACE(00023121);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(00022527);
    bool SetBody(DWORD id) XS_REPLACE(000229d1);
    DWORD GetBody() XS_REPLACE(000225a4);
};

CGameRegionValue* CGameRegionValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = GameRegionValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = GameRegionValue_table;
    Register(0x89, 0xc2, 0x3c92, 0x36d0);
    return this;
}

void* CGameRegionValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CGameRegionValue::StateBody() { return 0; }

bool CGameRegionValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD region = g_config.GameRegion();
    const DWORD name = region == 1   ? 0x10ce
                       : region == 2 ? 0x10d0
                       : region == 4 ? 0x10d1
                                     : 0x10cd;
    const DWORD size = *count;
    PrintWide(text, size, LocalisedString(name), region);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

// A new region takes effect by restarting the console.
bool CGameRegionValue::SetBody(DWORD id)
{
    if (id == g_config.GameRegion())
        return true;
    if (g_config.SetGameRegion(id) < 0)
        return false;
    Restart(1);
}

DWORD CGameRegionValue::GetBody() { return g_config.GameRegion(); }

// -- CAvRegionValue
extern "C" void* const AvRegionValue_table[] XS_ORIGINAL(0007c8d0);
extern "C" char AvRegionValue_description[] XS_ORIGINAL(001b4c64);

class CAvRegionValue : public CEnumValueItem {
public:
    CAvRegionValue* Construct() XS_REPLACE(0002314c);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000231bb);
    DWORD StateBody() XS_REPLACE(000231b8);
    bool SetBody(DWORD id) XS_REPLACE(00022a3c);
    DWORD GetBody() XS_REPLACE(000225b0);
};

CAvRegionValue* CAvRegionValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = AvRegionValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = AvRegionValue_table;
    Register(0x8a, 0xc3, 0x3c93, 0x36d1);
    return this;
}

void* CAvRegionValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CAvRegionValue::StateBody() { return 0; }

bool CAvRegionValue::SetBody(DWORD id)
{
    const DWORD region = id == 0x1100 ? 0x400100 : id == 0x1101 ? 0x400200
                         : id == 0x1102 ? 0x800300 : 0;
    if (g_config.SetAvRegion(region) < 0)
        return false;
    if (ResetDisplay(640, 480, 0) < 0)
        Restart(2);
    NotifyChanged();
    return true;
}

DWORD CAvRegionValue::GetBody()
{
    switch (g_config.AvRegion()) {
    case 0x400100:
        return 0x1100;
    case 0x400200:
        return 0x1101;
    case 0x800300:
        return 0x1102;
    }
    return 0x10ff;
}

// -- CScreenFormatValue
extern "C" void* const ScreenFormatValue_table[] XS_ORIGINAL(0007c910);
extern "C" char ScreenFormatValue_description[] XS_ORIGINAL(001b4fac);

class CScreenFormatValue : public CEnumValueItem {
public:
    CScreenFormatValue* Construct() XS_REPLACE(000231e3);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00023252);
    DWORD StateBody() XS_REPLACE(0002324f);
    bool SetBody(DWORD id) XS_REPLACE(00022633);
    DWORD GetBody() XS_REPLACE(000225f9);
};

CScreenFormatValue* CScreenFormatValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = ScreenFormatValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = ScreenFormatValue_table;
    Register(0x96, 0x110b, 0x3c96, 0x3ca0);
    return this;
}

void* CScreenFormatValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CScreenFormatValue::StateBody() { return 0; }

bool CScreenFormatValue::SetBody(DWORD id)
{
    const HRESULT hr = id == 0x1111   ? g_config.SetWidescreen(1)
                       : id == 0x1112 ? g_config.SetLetterbox(1)
                                      : g_config.SetLetterbox(0);
    if (hr < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CScreenFormatValue::GetBody()
{
    const DWORD flags = g_config.VideoFlags() & 0x110000;
    return flags == 0x10000 ? 0x1112 : flags == 0x100000 ? 0x1111 : 0x1110;
}

// -- CEnable480PValue
extern "C" void* const Enable480PValue_table[] XS_ORIGINAL(0007c950);
extern "C" char Enable480PValue_description[] XS_ORIGINAL(001b522c);

class CEnable480PValue : public CEnumValueItem {
public:
    CEnable480PValue* Construct() XS_REPLACE(0002327a);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000232e9);
    DWORD StateBody() XS_REPLACE(000232e6);
    bool SetBody(DWORD id) XS_REPLACE(0002269a);
    DWORD GetBody() XS_REPLACE(00022681);
};

CEnable480PValue* CEnable480PValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = Enable480PValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = Enable480PValue_table;
    Register(0x97, 0x110c, 0x3c97, 0x3ca1);
    return this;
}

void* CEnable480PValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnable480PValue::StateBody() { return 0; }

bool CEnable480PValue::SetBody(DWORD id)
{
    if (g_config.Set480p(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnable480PValue::GetBody() { return g_config.Has480p() ? 0x1114 : 0x1115; }

// -- CEnable720PValue
extern "C" void* const Enable720PValue_table[] XS_ORIGINAL(0007c990);
extern "C" char Enable720PValue_description[] XS_ORIGINAL(001b54ac);

class CEnable720PValue : public CEnumValueItem {
public:
    CEnable720PValue* Construct() XS_REPLACE(00023311);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00023380);
    DWORD StateBody() XS_REPLACE(0002337d);
    bool SetBody(DWORD id) XS_REPLACE(000226ef);
    DWORD GetBody() XS_REPLACE(000226d6);
};

CEnable720PValue* CEnable720PValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = Enable720PValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = Enable720PValue_table;
    Register(0x98, 0x110d, 0x3c98, 0x3ca2);
    return this;
}

void* CEnable720PValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnable720PValue::StateBody() { return 0; }

bool CEnable720PValue::SetBody(DWORD id)
{
    if (g_config.Set720p(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnable720PValue::GetBody() { return g_config.Has720p() ? 0x1114 : 0x1115; }

// -- CEnable1080IValue
extern "C" void* const Enable1080IValue_table[] XS_ORIGINAL(0007c9d0);
extern "C" char Enable1080IValue_description[] XS_ORIGINAL(001b572c);

class CEnable1080IValue : public CEnumValueItem {
public:
    CEnable1080IValue* Construct() XS_REPLACE(000233a8);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00023417);
    DWORD StateBody() XS_REPLACE(00023414);
    bool SetBody(DWORD id) XS_REPLACE(00022744);
    DWORD GetBody() XS_REPLACE(0002272b);
};

CEnable1080IValue* CEnable1080IValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = Enable1080IValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = Enable1080IValue_table;
    Register(0x99, 0x110e, 0x3c99, 0x3ca3);
    return this;
}

void* CEnable1080IValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnable1080IValue::StateBody() { return 0; }

bool CEnable1080IValue::SetBody(DWORD id)
{
    if (g_config.Set1080i(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnable1080IValue::GetBody() { return g_config.Has1080i() ? 0x1114 : 0x1115; }

// -- CEnablePAL60Value
extern "C" void* const EnablePAL60Value_table[] XS_ORIGINAL(0007ca10);
extern "C" char EnablePAL60Value_description[] XS_ORIGINAL(001b59ac);

class CEnablePAL60Value : public CEnumValueItem {
public:
    CEnablePAL60Value* Construct() XS_REPLACE(0002343f);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000234ae);
    DWORD StateBody() XS_REPLACE(000234ab);
    bool SetBody(DWORD id) XS_REPLACE(00022ae7);
    DWORD GetBody() XS_REPLACE(00022780);
};

CEnablePAL60Value* CEnablePAL60Value::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = EnablePAL60Value_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = EnablePAL60Value_table;
    Register(0x9a, 0x110f, 0x3c9a, 0x3ca4);
    return this;
}

void* CEnablePAL60Value::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnablePAL60Value::StateBody() { return 0; }

bool CEnablePAL60Value::SetBody(DWORD id)
{
    if (g_config.SetPal60(id == 0x1116) < 0)
        return false;
    if (g_config.AvRegion() == 0x800300 && ResetDisplay(640, 480, 0) < 0)
        Restart(2);
    NotifyChanged();
    return true;
}

DWORD CEnablePAL60Value::GetBody() { return g_config.HasPal60() ? 0x1116 : 0x1117; }

// -- CSpeakersValue
extern "C" void* const SpeakersValue_table[] XS_ORIGINAL(0007ca50);
extern "C" char SpeakersValue_description[] XS_ORIGINAL(001b5cf4);

class CSpeakersValue : public CEnumValueItem {
public:
    CSpeakersValue* Construct() XS_REPLACE(000234d6);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00023545);
    DWORD StateBody() XS_REPLACE(00023542);
    bool SetBody(DWORD id) XS_REPLACE(000227c7);
    DWORD GetBody() XS_REPLACE(00022799);
};

CSpeakersValue* CSpeakersValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = SpeakersValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = SpeakersValue_table;
    Register(0x8c, 0x111c, 0x3caa, 0x3cb4);
    return this;
}

void* CSpeakersValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CSpeakersValue::StateBody() { return 0; }

bool CSpeakersValue::SetBody(DWORD id)
{
    DWORD flags = g_config.AudioFlags() & ~3u;
    if (id == 0x111e)
        flags |= 1;
    else if (id == 0x1120)
        flags |= 2;
    if (g_config.SetAudioFlags(flags) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CSpeakersValue::GetBody()
{
    const DWORD mode = g_config.AudioFlags() & 3;
    return mode == 1 ? 0x111e : mode == 2 ? 0x1120 : 0x111f;
}

// -- CEnableDolbyDigitalValue
extern "C" void* const EnableDolbyDigitalValue_table[] XS_ORIGINAL(0007ca90);
extern "C" char EnableDolbyDigitalValue_description[] XS_ORIGINAL(001b5f74);

class CEnableDolbyDigitalValue : public CEnumValueItem {
public:
    CEnableDolbyDigitalValue* Construct() XS_REPLACE(0002356d);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000235d9);
    DWORD StateBody() XS_REPLACE(000235d6);
    bool SetBody(DWORD id) XS_REPLACE(0002283b);
    DWORD GetBody() XS_REPLACE(00022822);
};

CEnableDolbyDigitalValue* CEnableDolbyDigitalValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = EnableDolbyDigitalValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = EnableDolbyDigitalValue_table;
    Register(0x8d, 0x1121, 0x3cb5, 0x3cb5);
    return this;
}

void* CEnableDolbyDigitalValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnableDolbyDigitalValue::StateBody() { return 0; }

bool CEnableDolbyDigitalValue::SetBody(DWORD id)
{
    if (g_config.SetDolby(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnableDolbyDigitalValue::GetBody() { return g_config.HasDolby() ? 0x1114 : 0x1115; }

// -- CEnableDTSValue
extern "C" void* const EnableDTSValue_table[] XS_ORIGINAL(0007cad0);
extern "C" char EnableDTSValue_description[] XS_ORIGINAL(001b61f4);

class CEnableDTSValue : public CEnumValueItem {
public:
    CEnableDTSValue* Construct() XS_REPLACE(00023601);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(0002366d);
    DWORD StateBody() XS_REPLACE(0002366a);
    bool SetBody(DWORD id) XS_REPLACE(00022890);
    DWORD GetBody() XS_REPLACE(00022877);
};

CEnableDTSValue* CEnableDTSValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = EnableDTSValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = EnableDTSValue_table;
    Register(0x8e, 0x1122, 0x3cb6, 0x3cb6);
    return this;
}

void* CEnableDTSValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnableDTSValue::StateBody() { return 0; }

bool CEnableDTSValue::SetBody(DWORD id)
{
    if (g_config.SetDts(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnableDTSValue::GetBody() { return g_config.HasDts() ? 0x1114 : 0x1115; }

extern "C" char g_dateControlDescription[] XS_ORIGINAL(001af708);
extern "C" char g_yearFirstControlDescription[] XS_ORIGINAL(001af754);
extern "C" const wchar_t g_noMeridiem[] XS_ORIGINAL(001d3ce8);
extern "C" const wchar_t g_dateFormat[] XS_ORIGINAL(001d3df0);
extern "C" const wchar_t g_longDateFormat[] XS_ORIGINAL(001d412c);
extern "C" const wchar_t g_longYearFirstFormat[] XS_ORIGINAL(001d4170);
extern "C" void XS_STDCALL SetSystemClock(const SYSTEMTIME* time) XS_REPLACE(000a1462);

CDateTimeValue* CDateTimeValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DateTimeValue_table;
    m_hour24 = false;
    m_dayFirst = false;
    m_dateSeparator = nullptr;
    m_yearFirst = false;
    m_known = true;
    m_control = nullptr;
    Register(0x82, 0xbe, 0x3c8c, 0x36c9);
    m_hour24 = *LocalisedString(0xc80) == L'Y';
    m_dayFirst = *LocalisedString(0xc81) == L'Y';
    m_dateSeparator = LocalisedString(0xc82);
    m_yearFirst = *LocalisedString(0xc83) == L'Y';
    m_yearMark = LocalisedString(0xc84);
    m_dayMark = LocalisedString(0xc85);
    return this;
}

void CDateTimeValue::Destruct()
{
    *reinterpret_cast<void* const**>(this) = DateTimeValue_table;
    if (m_control)
        static_cast<CCommonControl*>(m_control)->Destroy(1);
    DestroyListeners(&m_allocator);
}

void* CDateTimeValue::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

bool CDateTimeValue::GetTime(SYSTEMTIME* time)
{
    GetLocalTime(time);
    return m_known;
}

bool CDateTimeValue::SetTime(const SYSTEMTIME* time)
{
    SetSystemClock(time);
    m_known = true;
    NotifyChanged();
    return true;
}

bool CDateTimeValue::FormatTime(const SYSTEMTIME* time, wchar_t* text, DWORD* count,
                                bool longForm)
{
    const DWORD size = *count - 1;
    text[size] = 0;
    int hour = time->wHour;
    const wchar_t* meridiem = g_noMeridiem;
    if (!m_hour24) {
        if (hour >= 12) {
            meridiem = LocalisedString(0xc26);
            hour -= 12;
        } else {
            meridiem = LocalisedString(0xc27);
        }
        if (hour == 0)
            hour = 12;
    }
    int written;
    if (longForm) {
        const wchar_t* month = LocalisedString(0xc4d + time->wMonth);
        const wchar_t* weekday = LocalisedString(0xc3a + time->wDayOfWeek);
        if (m_yearFirst)
            written = PrintWide(text, size, g_longYearFirstFormat, time->wYear, m_yearMark, month,
                      time->wDay, m_dayMark, weekday, hour, time->wMinute, meridiem);
        else
            written = PrintWide(text, size, g_longDateFormat, weekday, month, time->wDay, time->wYear,
                      hour, time->wMinute, meridiem);
    } else if (m_yearFirst) {
        written = PrintWide(text, size, g_dateFormat, time->wYear, m_dateSeparator, time->wMonth,
                  m_dateSeparator, time->wDay, hour, time->wMinute, meridiem);
    } else {
        const int first = m_dayFirst ? time->wDay : time->wMonth;
        const int second = m_dayFirst ? time->wMonth : time->wDay;
        written = PrintWide(text, size, g_dateFormat, first, m_dateSeparator, second, m_dateSeparator,
                  time->wYear, hour, time->wMinute, meridiem);
    }
    *count = written;
    return true;
}

bool CDateTimeValue::FormatBody(wchar_t* text, DWORD* count)
{
    SYSTEMTIME now;
    if (!GetTime(&now)) {
        *text = 0;
        return false;
    }
    return FormatTime(&now, text, count, false);
}

bool CDateTimeValue::SetTextBody(const wchar_t*) { return false; }
DWORD CDateTimeValue::StateBody() { return 0; }

bool CDateTimeValue::ResetBody()
{
    m_known = false;
    return true;
}

CPopupHandler* CDateTimeValue::HandlerBody()
{
    if (!m_control)
        MakeControl(m_yearFirst ? g_yearFirstControlDescription : g_dateControlDescription,
                    TypeDateControl, m_control);
    if (m_control)
        static_cast<CDateTimeControl*>(m_control)->Attach(this);
    return HandlerOf(m_control);
}

// Makes the system, video and audio settings.
extern "C" CValueItem* g_systemSettings[17] XS_ORIGINAL(001c543c);

static_assert(sizeof(CDateTimeValue) == 0x40);
static_assert(sizeof(CTimeZoneValue) == 0x2C);
static_assert(sizeof(CUseDaylightSavings) == 0x2C);
static_assert(sizeof(CAutoLogonValue) == 0x2C);
static_assert(sizeof(CLanguageValue) == 0x2C);
static_assert(sizeof(CLauncherLanguageValue) == 0x2C);
static_assert(sizeof(CLauncherViewValue) == 0x2C);
static_assert(sizeof(CGameRegionValue) == 0x2C);
static_assert(sizeof(CAvRegionValue) == 0x2C);
static_assert(sizeof(CScreenFormatValue) == 0x2C);
static_assert(sizeof(CEnable480PValue) == 0x2C);
static_assert(sizeof(CEnable720PValue) == 0x2C);
static_assert(sizeof(CEnable1080IValue) == 0x2C);
static_assert(sizeof(CEnablePAL60Value) == 0x2C);
static_assert(sizeof(CSpeakersValue) == 0x2C);
static_assert(sizeof(CEnableDolbyDigitalValue) == 0x2C);
static_assert(sizeof(CEnableDTSValue) == 0x2C);

namespace {

template <class Setting> Setting* MakeSetting()
{
    void* memory = xs_new(sizeof(Setting));
    return memory ? static_cast<Setting*>(memory)->Construct() : nullptr;
}

}  // namespace

extern "C" void RegisterSettings() XS_REPLACE(00023695);
extern "C" void RegisterSettings()
{
    g_systemSettings[0] = MakeSetting<CDateTimeValue>();
    g_systemSettings[1] = MakeSetting<CTimeZoneValue>();
    g_systemSettings[2] = MakeSetting<CUseDaylightSavings>();
    g_systemSettings[3] = MakeSetting<CAutoLogonValue>();
    g_systemSettings[4] = MakeSetting<CLanguageValue>();
    g_systemSettings[5] = MakeSetting<CLauncherLanguageValue>();
    g_systemSettings[6] = MakeSetting<CLauncherViewValue>();
    g_systemSettings[7] = MakeSetting<CGameRegionValue>();
    g_systemSettings[8] = MakeSetting<CAvRegionValue>();
    g_systemSettings[9] = MakeSetting<CScreenFormatValue>();
    g_systemSettings[10] = MakeSetting<CEnable480PValue>();
    g_systemSettings[11] = MakeSetting<CEnable720PValue>();
    g_systemSettings[12] = MakeSetting<CEnable1080IValue>();
    g_systemSettings[13] = MakeSetting<CEnablePAL60Value>();
    g_systemSettings[14] = MakeSetting<CSpeakersValue>();
    g_systemSettings[15] = MakeSetting<CEnableDolbyDigitalValue>();
    g_systemSettings[16] = MakeSetting<CEnableDTSValue>();
}

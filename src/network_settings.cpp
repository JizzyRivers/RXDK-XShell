// The network settings: the game configuration (the console's own) and the
// debug one. Each is a mode that A flips, or a value typed on the keyboard.
#include <string.h>
#include <wchar.h>

#include "config.h"
#include "keyboard.h"
#include "settings.h"



// What the console got from its automatic configuration.
extern "C" DWORD g_leasedIp XS_ORIGINAL(001c538c);
extern "C" DWORD g_leasedSubnet XS_ORIGINAL(001c5390);
extern "C" DWORD g_leasedGateway XS_ORIGINAL(001c5394);
extern "C" DWORD g_leasedDns1 XS_ORIGINAL(001c53a4);
extern "C" DWORD g_leasedDns2 XS_ORIGINAL(001c53a8);

// Start the network again with what has been saved.
extern "C" void ReloadNetwork() XS_REPLACE(0001e647);
extern "C" void ReloadDebugNetwork() XS_REPLACE(0001edba);

static CPopupHandler* Keyboard(CValueItem* setting, DWORD keys)
{
    CVirtualKeyboard* keyboard = g_keyboard;
    if (!keyboard)
        return nullptr;
    keyboard->SetKeys(keys);
    keyboard->SetSetting(setting);
    keyboard->m_fresh = true;
    return keyboard->Handler();
}

static bool Copy(const wchar_t* from, wchar_t* text, DWORD* count)
{
    wcsncpy(text, from, *count);
    *count = wcslen(from);
    return true;
}

static bool Empty(wchar_t* text, DWORD* count)
{
    *text = 0;
    *count = 0;
    return true;
}

// -- CDebugMachineName
extern "C" void* const DebugMachineName_table[] XS_ORIGINAL(0007c124);

class CDebugMachineName : public CValueItem {
public:
    CDebugMachineName* Construct() XS_REPLACE(0001f31c);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e6c0);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001ee96);
    DWORD StateBody() XS_REPLACE(0001f378);
    CPopupHandler* HandlerBody() XS_REPLACE(0001eebe);
    bool ResetBody() XS_REPLACE(0001e6cc);
};

CDebugMachineName* CDebugMachineName::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugMachineName_table;
    Register(0x65, 0xfa1, 0x3e81, 0x3a98);
    return this;
}

bool CDebugMachineName::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugName(text, count);
}

bool CDebugMachineName::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDebugName(text) < 0)
        return false;
    ReloadDebugNetwork();
    return true;
}

DWORD CDebugMachineName::StateBody() { return 0; }
CPopupHandler* CDebugMachineName::HandlerBody() { return Keyboard(this, 0xbf); }
bool CDebugMachineName::ResetBody() { return SetText(L""); }

// -- CDebugIpConfig
extern "C" void* const DebugIpConfig_table[] XS_ORIGINAL(0007c160);
extern "C" void* const DebugIpConfig_toggleTable[] XS_ORIGINAL(0007c154);

class CDebugIpConfig : public CValueItem {
public:
    CDebugIpConfig* Construct() XS_REPLACE(0001f37b);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e6d9);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001e727);
    DWORD StateBody() XS_REPLACE(0001f3e4);
    CPopupHandler* HandlerBody() XS_REPLACE(0001e72c);

    void* const* m_toggle;  // 24  its CToggleableValue base
};

// The toggle's slot, entered with the address of that base.
struct DebugIpConfigToggle {
    bool ToggleBody(int button) XS_REPLACE(0001ef02);
};

CDebugIpConfig* CDebugIpConfig::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_toggle = DebugIpConfig_toggleTable;
    *reinterpret_cast<void* const**>(this) = DebugIpConfig_table;
    Register(0x66, 0xfa2, 0x0, 0x3a99);
    return this;
}

bool CDebugIpConfig::FormatBody(wchar_t* text, DWORD* count)
{
    return Copy(LocalisedString(g_config.IsDebugIpAutomatic() ? 0xfda : 0xfdb), text, count);
}

bool CDebugIpConfig::SetTextBody(const wchar_t*) { return false; }
DWORD CDebugIpConfig::StateBody() { return 0; }
CPopupHandler* CDebugIpConfig::HandlerBody() { return nullptr; }

bool DebugIpConfigToggle::ToggleBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    g_config.SetDebugIpAutomatic(!g_config.IsDebugIpAutomatic());
    ReloadDebugNetwork();
    return true;
}

// -- CDebugIpAddress
extern "C" void* const DebugIpAddress_table[] XS_ORIGINAL(0007c190);

class CDebugIpAddress : public CValueItem {
public:
    CDebugIpAddress* Construct() XS_REPLACE(0001f3e7);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e736);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001ef48);
    DWORD StateBody() XS_REPLACE(0001f443);
    CPopupHandler* HandlerBody() XS_REPLACE(0001ef70);
};

CDebugIpAddress* CDebugIpAddress::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugIpAddress_table;
    Register(0x67, 0xfa3, 0x3e82, 0x3a9a);
    return this;
}

bool CDebugIpAddress::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugIp(text, count);
}

bool CDebugIpAddress::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDebugIp(text) < 0)
        return false;
    ReloadDebugNetwork();
    return true;
}

DWORD CDebugIpAddress::StateBody() { return g_config.IsDebugIpAutomatic(); }
CPopupHandler* CDebugIpAddress::HandlerBody() { return Keyboard(this, 6); }

// -- CDebugSubnetMask
extern "C" void* const DebugSubnetMask_table[] XS_ORIGINAL(0007c1c0);

class CDebugSubnetMask : public CValueItem {
public:
    CDebugSubnetMask* Construct() XS_REPLACE(0001f452);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e742);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001efb1);
    DWORD StateBody() XS_REPLACE(0001f4ae);
    CPopupHandler* HandlerBody() XS_REPLACE(0001efd9);
};

CDebugSubnetMask* CDebugSubnetMask::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugSubnetMask_table;
    Register(0x68, 0xfa4, 0x3e83, 0x3a9b);
    return this;
}

bool CDebugSubnetMask::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugSubnet(text, count);
}

bool CDebugSubnetMask::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDebugSubnet(text) < 0)
        return false;
    ReloadDebugNetwork();
    return true;
}

DWORD CDebugSubnetMask::StateBody() { return g_config.IsDebugIpAutomatic(); }
CPopupHandler* CDebugSubnetMask::HandlerBody() { return Keyboard(this, 6); }

// -- CDebugGateway
extern "C" void* const DebugGateway_table[] XS_ORIGINAL(0007c1f0);

class CDebugGateway : public CValueItem {
public:
    CDebugGateway* Construct() XS_REPLACE(0001f4bd);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e74e);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001f01a);
    DWORD StateBody() XS_REPLACE(0001f519);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f042);
};

CDebugGateway* CDebugGateway::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugGateway_table;
    Register(0x69, 0xfa5, 0x3e84, 0x3a9c);
    return this;
}

bool CDebugGateway::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugGateway(text, count);
}

bool CDebugGateway::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDebugGateway(text) < 0)
        return false;
    ReloadDebugNetwork();
    return true;
}

DWORD CDebugGateway::StateBody() { return g_config.IsDebugIpAutomatic(); }
CPopupHandler* CDebugGateway::HandlerBody() { return Keyboard(this, 6); }

// -- CDebugFactoryEA
extern "C" void* const DebugFactoryEA_table[] XS_ORIGINAL(0007c220);

class CDebugFactoryEA : public CValueItem {
public:
    CDebugFactoryEA* Construct() XS_REPLACE(0001f528);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e75a);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001f57f);
    DWORD StateBody() XS_REPLACE(0001f584);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f588);
};

CDebugFactoryEA* CDebugFactoryEA::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugFactoryEA_table;
    Register(0x6a, 0xfa6, 0x0, 0x3a9d);
    return this;
}

bool CDebugFactoryEA::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugMac(text, count);
}

bool CDebugFactoryEA::SetTextBody(const wchar_t*)
{
    return false;
}

DWORD CDebugFactoryEA::StateBody() { return 1; }
CPopupHandler* CDebugFactoryEA::HandlerBody() { return nullptr; }

// -- CTitleIpConfig
extern "C" void* const TitleIpConfig_table[] XS_ORIGINAL(0007c25c);
extern "C" void* const TitleIpConfig_toggleTable[] XS_ORIGINAL(0007c250);

class CTitleIpConfig : public CValueItem {
public:
    CTitleIpConfig* Construct() XS_REPLACE(0001f58b);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e766);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001e7b4);
    DWORD StateBody() XS_REPLACE(0001f5f4);
    CPopupHandler* HandlerBody() XS_REPLACE(0001e7b9);

    void* const* m_toggle;  // 24  its CToggleableValue base
};

// The toggle's slot, entered with the address of that base.
struct TitleIpConfigToggle {
    bool ToggleBody(int button) XS_REPLACE(0001e7bc);
};

CTitleIpConfig* CTitleIpConfig::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_toggle = TitleIpConfig_toggleTable;
    *reinterpret_cast<void* const**>(this) = TitleIpConfig_table;
    Register(0x6c, 0xfd2, 0x0, 0x3aa2);
    return this;
}

bool CTitleIpConfig::FormatBody(wchar_t* text, DWORD* count)
{
    return Copy(LocalisedString(g_config.IsIpAutomatic() ? 0xfda : 0xfdb), text, count);
}

bool CTitleIpConfig::SetTextBody(const wchar_t*) { return false; }
DWORD CTitleIpConfig::StateBody() { return 0; }
CPopupHandler* CTitleIpConfig::HandlerBody() { return nullptr; }

bool TitleIpConfigToggle::ToggleBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    g_config.SetIpAutomatic(!g_config.IsIpAutomatic());
    ReloadNetwork();
    return true;
}

// -- CTitleIpAddress
extern "C" void* const TitleIpAddress_table[] XS_ORIGINAL(0007c28c);

class CTitleIpAddress : public CValueItem {
public:
    CTitleIpAddress* Construct() XS_REPLACE(0001f5f7);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e802);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001e841);
    DWORD StateBody() XS_REPLACE(0001f653);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f083);
};

CTitleIpAddress* CTitleIpAddress::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleIpAddress_table;
    Register(0x6d, 0xfd3, 0x3e85, 0x3aa3);
    return this;
}

bool CTitleIpAddress::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsIpAutomatic()) {
        g_config.FormatAddress(g_leasedIp, text, count);
        return true;
    }
    return g_config.GetIp(text, count);
}

bool CTitleIpAddress::SetTextBody(const wchar_t* text)
{
    if (g_config.SetIp(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleIpAddress::StateBody() { return g_config.IsIpAutomatic(); }
CPopupHandler* CTitleIpAddress::HandlerBody() { return Keyboard(this, 6); }

// -- CTitleSubnetMask
extern "C" void* const TitleSubnetMask_table[] XS_ORIGINAL(0007c2bc);

class CTitleSubnetMask : public CValueItem {
public:
    CTitleSubnetMask* Construct() XS_REPLACE(0001f662);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e869);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001e8a8);
    DWORD StateBody() XS_REPLACE(0001f6be);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f0c4);
};

CTitleSubnetMask* CTitleSubnetMask::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleSubnetMask_table;
    Register(0x6e, 0xfd4, 0x3e86, 0x3aa4);
    return this;
}

bool CTitleSubnetMask::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsIpAutomatic()) {
        g_config.FormatAddress(g_leasedSubnet, text, count);
        return true;
    }
    return g_config.GetSubnet(text, count);
}

bool CTitleSubnetMask::SetTextBody(const wchar_t* text)
{
    if (g_config.SetSubnet(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleSubnetMask::StateBody() { return g_config.IsIpAutomatic(); }
CPopupHandler* CTitleSubnetMask::HandlerBody() { return Keyboard(this, 6); }

// -- CTitleGateway
extern "C" void* const TitleGateway_table[] XS_ORIGINAL(0007c2ec);

class CTitleGateway : public CValueItem {
public:
    CTitleGateway* Construct() XS_REPLACE(0001f6cd);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e8d0);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001e90f);
    DWORD StateBody() XS_REPLACE(0001f729);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f105);
};

CTitleGateway* CTitleGateway::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleGateway_table;
    Register(0x6f, 0xfd5, 0x3e87, 0x3aa5);
    return this;
}

bool CTitleGateway::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsIpAutomatic()) {
        g_config.FormatAddress(g_leasedGateway, text, count);
        return true;
    }
    return g_config.GetGateway(text, count);
}

bool CTitleGateway::SetTextBody(const wchar_t* text)
{
    if (g_config.SetGateway(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleGateway::StateBody() { return g_config.IsIpAutomatic(); }
CPopupHandler* CTitleGateway::HandlerBody() { return Keyboard(this, 6); }

// -- CTitleDNSConfig
extern "C" void* const TitleDNSConfig_table[] XS_ORIGINAL(0007c328);
extern "C" void* const TitleDNSConfig_toggleTable[] XS_ORIGINAL(0007c31c);

class CTitleDNSConfig : public CValueItem {
public:
    CTitleDNSConfig* Construct() XS_REPLACE(0001f738);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e937);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001e985);
    DWORD StateBody() XS_REPLACE(0001f7a1);
    CPopupHandler* HandlerBody() XS_REPLACE(0001e98a);

    void* const* m_toggle;  // 24  its CToggleableValue base
};

// The toggle's slot, entered with the address of that base.
struct TitleDNSConfigToggle {
    bool ToggleBody(int button) XS_REPLACE(0001e98d);
};

CTitleDNSConfig* CTitleDNSConfig::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_toggle = TitleDNSConfig_toggleTable;
    *reinterpret_cast<void* const**>(this) = TitleDNSConfig_table;
    Register(0x70, 0xfdc, 0x0, 0x3aac);
    return this;
}

bool CTitleDNSConfig::FormatBody(wchar_t* text, DWORD* count)
{
    return Copy(LocalisedString(g_config.IsDnsAutomatic() ? 0xfda : 0xfdb), text, count);
}

bool CTitleDNSConfig::SetTextBody(const wchar_t*) { return false; }
DWORD CTitleDNSConfig::StateBody() { return 0; }
CPopupHandler* CTitleDNSConfig::HandlerBody() { return nullptr; }

bool TitleDNSConfigToggle::ToggleBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    g_config.SetDnsAutomatic(!g_config.IsDnsAutomatic());
    ReloadNetwork();
    return true;
}

// -- CTitlePrimaryDNS
extern "C" void* const TitlePrimaryDNS_table[] XS_ORIGINAL(0007c358);

class CTitlePrimaryDNS : public CValueItem {
public:
    CTitlePrimaryDNS* Construct() XS_REPLACE(0001f7a4);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001e9d3);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001ea12);
    DWORD StateBody() XS_REPLACE(0001ea3a);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f146);
};

CTitlePrimaryDNS* CTitlePrimaryDNS::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitlePrimaryDNS_table;
    Register(0x71, 0xfdd, 0x3e88, 0x3aad);
    return this;
}

bool CTitlePrimaryDNS::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsDnsAutomatic()) {
        g_config.FormatAddress(g_leasedDns1, text, count);
        return true;
    }
    return g_config.GetDns1(text, count);
}

bool CTitlePrimaryDNS::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDns1(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitlePrimaryDNS::StateBody() { return g_config.IsDnsAutomatic(); }
CPopupHandler* CTitlePrimaryDNS::HandlerBody() { return Keyboard(this, 6); }

// -- CTitleSecondaryDNS
extern "C" void* const TitleSecondaryDNS_table[] XS_ORIGINAL(0007c388);

class CTitleSecondaryDNS : public CValueItem {
public:
    CTitleSecondaryDNS* Construct() XS_REPLACE(0001f800);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001ea4f);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001ea8e);
    DWORD StateBody() XS_REPLACE(0001eab6);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f187);
};

CTitleSecondaryDNS* CTitleSecondaryDNS::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleSecondaryDNS_table;
    Register(0x72, 0xfde, 0x3e89, 0x3aae);
    return this;
}

bool CTitleSecondaryDNS::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsDnsAutomatic()) {
        g_config.FormatAddress(g_leasedDns2, text, count);
        return true;
    }
    return g_config.GetDns2(text, count);
}

bool CTitleSecondaryDNS::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDns2(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleSecondaryDNS::StateBody() { return g_config.IsDnsAutomatic(); }
CPopupHandler* CTitleSecondaryDNS::HandlerBody() { return Keyboard(this, 6); }

// -- CTitlePPPOEConfig
extern "C" void* const TitlePPPOEConfig_table[] XS_ORIGINAL(0007c3c4);
extern "C" void* const TitlePPPOEConfig_toggleTable[] XS_ORIGINAL(0007c3b8);

class CTitlePPPOEConfig : public CValueItem {
public:
    CTitlePPPOEConfig* Construct() XS_REPLACE(0001f85c);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001eacb);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001eb19);
    DWORD StateBody() XS_REPLACE(0001f8c5);
    CPopupHandler* HandlerBody() XS_REPLACE(0001eb1e);

    void* const* m_toggle;  // 24  its CToggleableValue base
};

// The toggle's slot, entered with the address of that base.
struct TitlePPPOEConfigToggle {
    bool ToggleBody(int button) XS_REPLACE(0001eb21);
};

CTitlePPPOEConfig* CTitlePPPOEConfig::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_toggle = TitlePPPOEConfig_toggleTable;
    *reinterpret_cast<void* const**>(this) = TitlePPPOEConfig_table;
    Register(0x73, 0xfe6, 0x0, 0x3ab6);
    return this;
}

bool CTitlePPPOEConfig::FormatBody(wchar_t* text, DWORD* count)
{
    return Copy(LocalisedString(g_config.IsPppoeEnabled() ? 0xfee : 0xfef), text, count);
}

bool CTitlePPPOEConfig::SetTextBody(const wchar_t*) { return true; }
DWORD CTitlePPPOEConfig::StateBody() { return 0; }
CPopupHandler* CTitlePPPOEConfig::HandlerBody() { return nullptr; }

bool TitlePPPOEConfigToggle::ToggleBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    g_config.SetPppoeEnabled(!g_config.IsPppoeEnabled());
    ReloadNetwork();
    return true;
}

// -- CTitlePPPOEUserName
extern "C" void* const TitlePPPOEUserName_table[] XS_ORIGINAL(0007c3f4);

class CTitlePPPOEUserName : public CValueItem {
public:
    CTitlePPPOEUserName* Construct() XS_REPLACE(0001f8c8);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001eb67);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001ebab);
    DWORD StateBody() XS_REPLACE(0001ebd3);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f1c8);
};

CTitlePPPOEUserName* CTitlePPPOEUserName::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitlePPPOEUserName_table;
    Register(0x74, 0xfe7, 0x3e8a, 0x3ab7);
    return this;
}

bool CTitlePPPOEUserName::FormatBody(wchar_t* text, DWORD* count)
{
    if (!g_config.IsPppoeEnabled())
        return Empty(text, count);
    return g_config.GetPppoeUser(text, count);
}

bool CTitlePPPOEUserName::SetTextBody(const wchar_t* text)
{
    if (g_config.SetPppoeUser(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitlePPPOEUserName::StateBody() { return !g_config.IsPppoeEnabled(); }
CPopupHandler* CTitlePPPOEUserName::HandlerBody() { return Keyboard(this, 0xbf); }

// -- CTitlePPPOEPassword
extern "C" void* const TitlePPPOEPassword_table[] XS_ORIGINAL(0007c424);

class CTitlePPPOEPassword : public CValueItem {
public:
    CTitlePPPOEPassword* Construct() XS_REPLACE(0001f924);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001ebe7);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001ec51);
    DWORD StateBody() XS_REPLACE(0001ec79);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f20c);
};

CTitlePPPOEPassword* CTitlePPPOEPassword::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitlePPPOEPassword_table;
    Register(0x75, 0xfe8, 0x3e8b, 0x3ab8);
    return this;
}

bool CTitlePPPOEPassword::FormatBody(wchar_t* text, DWORD* count)
{
    if (!g_config.IsPppoeEnabled() || !g_config.HasPppoePassword())
        return Empty(text, count);
    // A stand-in, so that the password itself is never shown.
    const wchar_t* hidden = LocalisedString(0x4f);
    wcscpy(text, hidden);
    *count = wcslen(hidden);
    return true;
}

bool CTitlePPPOEPassword::SetTextBody(const wchar_t* text)
{
    if (g_config.SetPppoePassword(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitlePPPOEPassword::StateBody() { return !g_config.IsPppoeEnabled(); }
CPopupHandler* CTitlePPPOEPassword::HandlerBody() { return Keyboard(this, 0xbf); }

// -- CTitlePPPOEServiceName
extern "C" void* const TitlePPPOEServiceName_table[] XS_ORIGINAL(0007c454);

class CTitlePPPOEServiceName : public CValueItem {
public:
    CTitlePPPOEServiceName* Construct() XS_REPLACE(0001f980);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001ec8d);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001ecd1);
    DWORD StateBody() XS_REPLACE(0001ecf9);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f250);
};

CTitlePPPOEServiceName* CTitlePPPOEServiceName::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitlePPPOEServiceName_table;
    Register(0x76, 0xfe9, 0x3e8c, 0x3ab9);
    return this;
}

bool CTitlePPPOEServiceName::FormatBody(wchar_t* text, DWORD* count)
{
    if (!g_config.IsPppoeEnabled())
        return Empty(text, count);
    return g_config.GetPppoeService(text, count);
}

bool CTitlePPPOEServiceName::SetTextBody(const wchar_t* text)
{
    if (g_config.SetPppoeService(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitlePPPOEServiceName::StateBody() { return !g_config.IsPppoeEnabled(); }
CPopupHandler* CTitlePPPOEServiceName::HandlerBody() { return Keyboard(this, 0xbf); }

// -- CTitleHostName
extern "C" void* const TitleHostName_table[] XS_ORIGINAL(0007c484);

class CTitleHostName : public CValueItem {
public:
    CTitleHostName* Construct() XS_REPLACE(0001f9dc);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001ed0d);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001ed19);
    DWORD StateBody() XS_REPLACE(0001fa38);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f294);
};

CTitleHostName* CTitleHostName::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleHostName_table;
    Register(0x77, 0xff0, 0x3e8d, 0x3ac0);
    return this;
}

bool CTitleHostName::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetHostName(text, count);
}

bool CTitleHostName::SetTextBody(const wchar_t* text)
{
    if (g_config.SetHostName(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleHostName::StateBody() { return 0; }
CPopupHandler* CTitleHostName::HandlerBody() { return Keyboard(this, 0xbf); }

// -- CTitleMACAddress
extern "C" void* const TitleMACAddress_table[] XS_ORIGINAL(0007c4b4);

class CTitleMACAddress : public CValueItem {
public:
    CTitleMACAddress* Construct() XS_REPLACE(0001fa3b);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001ed41);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001ed4d);
    DWORD StateBody() XS_REPLACE(0001fa97);
    CPopupHandler* HandlerBody() XS_REPLACE(0001f2d8);
};

CTitleMACAddress* CTitleMACAddress::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleMACAddress_table;
    Register(0x78, 0xff1, 0x3e8e, 0x3ac1);
    return this;
}

bool CTitleMACAddress::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetMac(text, count);
}

bool CTitleMACAddress::SetTextBody(const wchar_t* text)
{
    if (g_config.SetMac(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleMACAddress::StateBody() { return 0; }
CPopupHandler* CTitleMACAddress::HandlerBody() { return Keyboard(this, 0x80000083); }

// -- CTitleFactoryEA
extern "C" void* const TitleFactoryEA_table[] XS_ORIGINAL(0007c4e4);

class CTitleFactoryEA : public CValueItem {
public:
    CTitleFactoryEA* Construct() XS_REPLACE(0001fa9a);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(0001ed75);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(0001faf1);
    DWORD StateBody() XS_REPLACE(0001faf6);
    CPopupHandler* HandlerBody() XS_REPLACE(0001fafa);
};

CTitleFactoryEA* CTitleFactoryEA::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleFactoryEA_table;
    Register(0x79, 0xfd6, 0x0, 0x3aa6);
    return this;
}

bool CTitleFactoryEA::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetFactoryMac(text, count);
}

bool CTitleFactoryEA::SetTextBody(const wchar_t*)
{
    return false;
}

DWORD CTitleFactoryEA::StateBody() { return 1; }
CPopupHandler* CTitleFactoryEA::HandlerBody() { return nullptr; }

// Makes the debug and game network settings, in the order of their places.
extern "C" CValueItem* g_networkSettings[20] XS_ORIGINAL(001c5338);

static_assert(sizeof(CDebugMachineName) == 0x24);
static_assert(sizeof(CDebugIpConfig) == 0x28);
static_assert(sizeof(CDebugIpAddress) == 0x24);
static_assert(sizeof(CDebugSubnetMask) == 0x24);
static_assert(sizeof(CDebugGateway) == 0x24);
static_assert(sizeof(CDebugFactoryEA) == 0x24);
static_assert(sizeof(CTitleIpConfig) == 0x28);
static_assert(sizeof(CTitleIpAddress) == 0x24);
static_assert(sizeof(CTitleSubnetMask) == 0x24);
static_assert(sizeof(CTitleGateway) == 0x24);
static_assert(sizeof(CTitleFactoryEA) == 0x24);
static_assert(sizeof(CTitleDNSConfig) == 0x28);
static_assert(sizeof(CTitlePrimaryDNS) == 0x24);
static_assert(sizeof(CTitleSecondaryDNS) == 0x24);
static_assert(sizeof(CTitlePPPOEConfig) == 0x28);
static_assert(sizeof(CTitlePPPOEUserName) == 0x24);
static_assert(sizeof(CTitlePPPOEPassword) == 0x24);
static_assert(sizeof(CTitlePPPOEServiceName) == 0x24);
static_assert(sizeof(CTitleHostName) == 0x24);
static_assert(sizeof(CTitleMACAddress) == 0x24);

namespace {

template <class Setting> Setting* MakeSetting()
{
    void* memory = xs_new(sizeof(Setting));
    return memory ? static_cast<Setting*>(memory)->Construct() : nullptr;
}

}  // namespace

extern "C" void RegisterStrings() XS_REPLACE(0001fafd);
extern "C" void RegisterStrings()
{
    g_networkSettings[0] = MakeSetting<CDebugMachineName>();
    g_networkSettings[1] = MakeSetting<CDebugIpConfig>();
    g_networkSettings[2] = MakeSetting<CDebugIpAddress>();
    g_networkSettings[3] = MakeSetting<CDebugSubnetMask>();
    g_networkSettings[4] = MakeSetting<CDebugGateway>();
    g_networkSettings[5] = MakeSetting<CDebugFactoryEA>();
    g_networkSettings[6] = MakeSetting<CTitleIpConfig>();
    g_networkSettings[7] = MakeSetting<CTitleIpAddress>();
    g_networkSettings[8] = MakeSetting<CTitleSubnetMask>();
    g_networkSettings[9] = MakeSetting<CTitleGateway>();
    g_networkSettings[10] = MakeSetting<CTitleFactoryEA>();
    g_networkSettings[11] = MakeSetting<CTitleDNSConfig>();
    g_networkSettings[12] = MakeSetting<CTitlePrimaryDNS>();
    g_networkSettings[13] = MakeSetting<CTitleSecondaryDNS>();
    g_networkSettings[14] = MakeSetting<CTitlePPPOEConfig>();
    g_networkSettings[15] = MakeSetting<CTitlePPPOEUserName>();
    g_networkSettings[16] = MakeSetting<CTitlePPPOEPassword>();
    g_networkSettings[17] = MakeSetting<CTitlePPPOEServiceName>();
    g_networkSettings[18] = MakeSetting<CTitleHostName>();
    g_networkSettings[19] = MakeSetting<CTitleMACAddress>();
}

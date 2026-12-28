// The console's configuration: the EEPROM (video, audio, language, region and
// clock settings) and the network settings, both the game's and the debug
// kernel's. There is one, built by the original's start-up code.
#pragma once

#include <xtl.h>

#include "xshell_original.h"

// One time zone in the original's table.
struct TimeZoneEntry {
    DWORD id;
    WORD unknown4;
    SHORT bias;
    SHORT standardBias;
    SHORT daylightBias;
    const wchar_t* standardName;
    BYTE standardDate[4];  // month, day, day of week, hour
    const wchar_t* daylightName;
    BYTE daylightDate[4];
};
static_assert(sizeof(TimeZoneEntry) == 0x1c, "time zone entry");

// XNetConfigParams, as far as this uses it.
struct NetworkParams {
    BYTE unknown00[0x40];
    WORD flags;      // 40: 1 MAC set, 2 PPPoE, 4 static IP, 8 static DNS, 10 host name
    BYTE mac[6];     // 42
    DWORD ip;        // 48
    DWORD subnet;    // 4c
    DWORD gateway;   // 50
    DWORD dns1;      // 54
    DWORD dns2;      // 58
    char hostName[0x28];      // 5c
    char pppoeUser[0x40];     // 84
    char pppoePassword[0x40]; // c4
    BYTE unknown104[0x28];
    char pppoeService[0x28];  // 12c
    BYTE unknown154[0x98];
};
static_assert(sizeof(NetworkParams) == 0x1ec, "network parameters");

class CXboxConfig {
public:
    CXboxConfig* Construct() XS_REPLACE(000a0b38);
    void Destroy() XS_REPLACE(0009f0e1);
    // Writes a default key if the kernel has none, then reads everything.
    HRESULT CheckKeyAndReload() XS_REPLACE(000a0391);

    DWORD EepromSum() XS_REPLACE(000a0b02);
    DWORD FactorySum() XS_REPLACE(000a0b0e);
    DWORD UserSum() XS_REPLACE(000a0b1c);
    DWORD EncryptedSum() XS_REPLACE(000a0b2a);

    DWORD GameRegion() XS_REPLACE(0009fbdf);
    HRESULT SetGameRegion(DWORD region) XS_REPLACE(0009fb38);
    DWORD AvRegion() XS_REPLACE(0009fc22);
    HRESULT SetAvRegion(DWORD region) XS_REPLACE(0009fbe9);
    DWORD Language() XS_REPLACE(0009fc62);
    HRESULT SetLanguage(DWORD language) XS_REPLACE(0009fc2c);
    DWORD MiscFlags() XS_REPLACE(000a02ef);
    HRESULT SetMiscFlags(DWORD flags) XS_REPLACE(0009fda0);

    DWORD VideoFlags() XS_REPLACE(000a0295);
    bool Has1080i() XS_REPLACE(0009fcb2);
    bool Has720p() XS_REPLACE(0009fcc9);
    bool Has480p() XS_REPLACE(0009fce0);
    bool HasPal60() XS_REPLACE(0009fcf7);
    bool IsLetterbox() XS_REPLACE(0009fd0e);
    HRESULT Set1080i(int on) XS_REPLACE(0009f486);
    HRESULT Set720p(int on) XS_REPLACE(0009f4db);
    HRESULT Set480p(int on) XS_REPLACE(0009f530);
    HRESULT SetPal60(int on) XS_REPLACE(0009f585);
    HRESULT SetLetterbox(int on) XS_REPLACE(0009f5da);
    HRESULT SetWidescreen(int on) XS_REPLACE(0009f632);

    DWORD AudioFlags() XS_REPLACE(000a029f);
    bool HasDts() XS_REPLACE(0009fd3c);
    bool HasDolby() XS_REPLACE(0009fd53);
    HRESULT SetDts(int on) XS_REPLACE(0009f68a);
    HRESULT SetDolby(int on) XS_REPLACE(0009f6df);
    HRESULT SetAudioFlags(DWORD flags) XS_REPLACE(0009f734);

    const TimeZoneEntry* TimeZone() XS_REPLACE(000a0af4);
    HRESULT SetTimeZone(DWORD id) XS_REPLACE(000a0e57);

    HRESULT FactoryReset() XS_REPLACE(0009fe39);

    // The debug kernel's name and addresses.
    bool IsDebugIpAutomatic() XS_REPLACE(0009f17f);
    HRESULT SetDebugIpAutomatic(int on) XS_REPLACE(0009f76a);
    bool GetDebugName(wchar_t* text, DWORD* count) XS_REPLACE(0009f3cf);
    bool GetDebugIp(wchar_t* text, DWORD* count) XS_REPLACE(000a0438);
    bool GetDebugSubnet(wchar_t* text, DWORD* count) XS_REPLACE(000a047a);
    bool GetDebugGateway(wchar_t* text, DWORD* count) XS_REPLACE(000a04bc);
    bool GetDebugMac(wchar_t* text, DWORD* count) XS_REPLACE(0009f37d);
    HRESULT SetDebugName(const wchar_t* text) XS_REPLACE(000a0e0e);
    // Fails if another console on the network already answers to the name.
    HRESULT SetDebugNameNarrow(const char* name) XS_REPLACE(000a097c);
    HRESULT SetDebugIp(const wchar_t* text) XS_REPLACE(000a0bd6);
    HRESULT SetDebugSubnet(const wchar_t* text) XS_REPLACE(000a0d80);
    HRESULT SetDebugGateway(const wchar_t* text) XS_REPLACE(000a0dc7);

    // The game network settings.
    bool IsIpAutomatic() XS_REPLACE(0009f1a0);
    bool IsDnsAutomatic() XS_REPLACE(0009f1b1);
    bool IsPppoeEnabled() XS_REPLACE(0009f1c2);
    bool HasPppoePassword() XS_REPLACE(0009f1d0);
    HRESULT SetIpAutomatic(int on) XS_REPLACE(0009f7a5);
    HRESULT SetDnsAutomatic(int on) XS_REPLACE(0009f81f);
    HRESULT SetPppoeEnabled(int on) XS_REPLACE(0009f893);

    bool FormatAddress(DWORD address, wchar_t* text, DWORD* count) XS_REPLACE(0009ff21);
    bool GetIp(wchar_t* text, DWORD* count) XS_REPLACE(000a03ca);
    bool GetSubnet(wchar_t* text, DWORD* count) XS_REPLACE(000a03e0);
    bool GetGateway(wchar_t* text, DWORD* count) XS_REPLACE(000a03f6);
    bool GetDns1(wchar_t* text, DWORD* count) XS_REPLACE(000a040c);
    bool GetDns2(wchar_t* text, DWORD* count) XS_REPLACE(000a0422);
    bool GetPppoeUser(wchar_t* text, DWORD* count) XS_REPLACE(0009f216);
    bool GetPppoeService(wchar_t* text, DWORD* count) XS_REPLACE(0009f252);
    bool GetHostName(wchar_t* text, DWORD* count) XS_REPLACE(0009f270);
    bool GetMac(wchar_t* text, DWORD* count) XS_REPLACE(0009f2a2);
    bool GetFactoryMac(wchar_t* text, DWORD* count) XS_REPLACE(0009f32e);

    HRESULT SetIp(const wchar_t* text) XS_REPLACE(000a0c1d);
    HRESULT SetSubnet(const wchar_t* text) XS_REPLACE(000a0c64);
    HRESULT SetGateway(const wchar_t* text) XS_REPLACE(000a0cab);
    HRESULT SetDns1(const wchar_t* text) XS_REPLACE(000a0cf2);
    HRESULT SetDns2(const wchar_t* text) XS_REPLACE(000a0d39);
    HRESULT SetPppoeUser(const wchar_t* text) XS_REPLACE(000a075b);
    HRESULT SetPppoePassword(const wchar_t* text) XS_REPLACE(000a07a4);
    HRESULT SetPppoeService(const wchar_t* text) XS_REPLACE(000a07ed);
    HRESULT SetHostName(const wchar_t* text) XS_REPLACE(000a0836);
    HRESULT SetMac(const wchar_t* text) XS_REPLACE(000a087f);

private:
    HRESULT Reload();
    DWORD Flags(const BYTE* section, DWORD offset) const
    {
        return *reinterpret_cast<const DWORD*>(section + offset);
    }
    HRESULT SetVideoFlag(DWORD flag, int on);
    HRESULT SetAudioFlag(DWORD flag, int on);
    HRESULT SetAddress(const char* text, DWORD* field, DWORD index);
    HRESULT SetDns2Narrow(const char* text);
    HRESULT SetMacNarrow(char* text);
    HRESULT SetNetworkString(char* field, size_t size, const char* text);

    // The whole EEPROM, its security section decrypted, and the copy from
    // before the last reload.
    BYTE m_eeprom[0x100];
    BYTE m_previous[0x100];
    NetworkParams m_network;  // 200
    BYTE* m_user;             // 3ec: m_eeprom + 60
    BYTE* m_factory;          // 3f0: m_eeprom + 30
    BYTE* m_encrypted;        // 3f4: m_eeprom
    void* m_allocations[7];   // 3f8
    DWORD m_unused;           // 414
};
static_assert(sizeof(CXboxConfig) == 0x418, "configuration");

extern "C" CXboxConfig g_config XS_ORIGINAL(001c5908);

// Value types for ConfigSaveValue.
const DWORD kValueBinary = 3;
const DWORD kValueDword = 4;

// A Win32 error, as the HRESULT the setters return.
static inline HRESULT ConfigResult(DWORD error)
{
    if (static_cast<int>(error) > 0)
        return static_cast<HRESULT>((error & 0xffff) | 0x80070000);
    return static_cast<HRESULT>(error);
}

extern "C" DWORD XS_STDCALL ConfigSaveValue(DWORD index, DWORD type, const void* value,
                                            DWORD size) XS_REPLACE(000a14f4);

// The settings shown in the menus. Each is named by a number, shows its value
// as text and makes the pop-up that changes it. Written from the console's
// binary; method names are descriptions.
//
// As in menu.h, virtual methods are declared only to make calls through the
// original tables; their bodies are the non-virtual ...Body methods.
#pragma once

#include "menu.h"

class CValueItem {
public:
    virtual const wchar_t* Title();                         // 0
    virtual void ShowHelp();                                // 1
    virtual const wchar_t* Caption();                       // 2
    virtual bool Format(wchar_t* text, DWORD* count);       // 3
    virtual bool SetText(const wchar_t* text);              // 4
    virtual DWORD State();                                  // 5  bit 0: locked
    virtual bool CheckText(const wchar_t* text, int flag);  // 6
    virtual bool Reset();                                   // 7  to the factory value
    virtual CPopupHandler* Handler();                       // 8

    CValueItem* Construct() XS_REPLACE(00014777);
    void Register(DWORD id, DWORD title, DWORD caption, DWORD help) XS_REPLACE(00025820);
    const wchar_t* TitleBody() XS_REPLACE(00023dc0);
    void ShowHelpBody() XS_REPLACE(00024507);
    const wchar_t* CaptionBody() XS_REPLACE(00023dcb);
    bool CheckTextBody(const wchar_t* text, int flag) XS_REPLACE(00014790);
    bool ResetBody() XS_REPLACE(00014795);

    // Listeners are told when the value changes.
    bool AddListener(void* listener) XS_REPLACE(00025510);
    bool RemoveListener(void* listener) XS_REPLACE(00024de5);
    void SetTitle(DWORD title) XS_REPLACE(00024e23);
    void NotifyChanged() XS_REPLACE(00024e50);
    void NotifyState() XS_REPLACE(00024e73);

    DWORD m_allocator;  // 04  the listeners are a std::vector
    void** m_begin;     // 08
    void** m_end;       // 0c
    void** m_capacity;  // 10
    DWORD m_id;         // 14
    DWORD m_titleId;    // 18
    DWORD m_captionId;  // 1c
    DWORD m_helpId;     // 20
};

static_assert(sizeof(CValueItem) == 0x24);

// A setting that A changes in place instead of through a pop-up.
class CToggleableValue {
public:
    virtual void Toggle(int button);  // 0
};

extern "C" char TypeValueItem[] XS_ORIGINAL(001a7794);

extern "C" CValueItem* XS_STDCALL FindSetting(void* id) XS_REPLACE(00024e96);

// Asked before a value is taken. `final` is false while it is being typed.
typedef bool(XS_STDCALL* NumberCheck)(DWORD value, int final);

// A number typed on the keyboard.
class CIntegerValue : public CValueItem {
public:
    virtual DWORD Value();           // 9
    virtual bool Set(DWORD value);   // 10

    CIntegerValue* Construct(DWORD value, int isSigned, int isHex, DWORD title, DWORD caption)
        XS_REPLACE(00014798);
    void Destruct() XS_REPLACE(00013f05);

    const wchar_t* CaptionBody() XS_REPLACE(00024b78);
    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(000240f8);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(00024f07);
    DWORD StateBody() XS_REPLACE(0001483f);
    bool CheckTextBody(const wchar_t* text, int flag) XS_REPLACE(00024f3a);
    bool ResetBody() XS_REPLACE(00014842);
    CPopupHandler* HandlerBody() XS_REPLACE(000247fa);
    DWORD ValueBody() XS_REPLACE(00024155);
    bool SetBody(DWORD value) XS_REPLACE(00024159);

    bool Parse(const wchar_t* text, DWORD* value, bool final) XS_REPLACE(00024b9c);
    // Why a number was refused, in the help line.
    void SayTooLarge() XS_REPLACE(0002470e);
    void SayTooSmall() XS_REPLACE(00024784);

    bool m_ownCaption;      // 24
    XsString m_caption;     // 28
    NumberCheck m_check;    // 44
    DWORD m_value;          // 48
    bool m_signed;          // 4c
    bool m_hex;             // 4d
    DWORD m_minimum;        // 50
    DWORD m_maximum;        // 54
};

static_assert(sizeof(CIntegerValue) == 0x58);

// Asked before a line of text is taken. `final` is false while it is being typed.
typedef bool(XS_STDCALL* TextCheck)(const wchar_t* text, int final);

// A line of text typed on the keyboard.
class CStringValue : public CValueItem {
public:
    CStringValue* Construct(const wchar_t* text, DWORD title, DWORD caption, TextCheck check,
                            int shortKeys) XS_REPLACE(0001a81e);

    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(00024b2a);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(000251d2);
    DWORD StateBody() XS_REPLACE(0001a897);
    bool CheckTextBody(const wchar_t* text, int flag) XS_REPLACE(000240dd);
    bool ResetBody() XS_REPLACE(0001a89a);
    CPopupHandler* HandlerBody() XS_REPLACE(000246a4);

    TextCheck m_check;  // 24
    XsString m_text;    // 28
    bool m_shortKeys;   // 44
};

static_assert(sizeof(CStringValue) == 0x48);

// The date and time. How they are written comes from the string table.
class CDateTimeValue : public CValueItem {
public:
    CDateTimeValue* Construct() XS_REPLACE(00022c21);
    void Destruct() XS_REPLACE(00022b87);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00022bd6);

    bool FormatBody(wchar_t* text, DWORD* count) XS_REPLACE(000228ed);
    bool SetTextBody(const wchar_t* text) XS_REPLACE(00021f44);
    DWORD StateBody() XS_REPLACE(00022bd3);
    bool ResetBody() XS_REPLACE(000221bb);
    CPopupHandler* HandlerBody() XS_REPLACE(00021f49);

    bool GetTime(SYSTEMTIME* time) XS_REPLACE(00022180);
    bool SetTime(const SYSTEMTIME* time) XS_REPLACE(00022197);
    bool FormatTime(const SYSTEMTIME* time, wchar_t* text, DWORD* count, bool longForm)
        XS_REPLACE(00021fce);

    bool m_hour24;                  // 24
    bool m_dayFirst;                // 25
    const wchar_t* m_dateSeparator; // 28
    bool m_yearFirst;               // 2c
    const wchar_t* m_yearMark;      // 30
    const wchar_t* m_dayMark;       // 34
    bool m_known;                   // 38  cleared by resetting to the factory state
    void* m_control;                // 3c
};

static_assert(sizeof(CDateTimeValue) == 0x40);

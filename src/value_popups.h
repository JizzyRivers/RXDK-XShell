// The pop-ups that change one setting: a list to pick from, the date and time,
// and the passcode pad. Written from the console's binary.
#pragma once

#include "popups.h"
#include "settings.h"

// A setting picked from a list, as the list pop-up uses it.
class CChoiceValue : public CValueItem {
public:
    virtual void* Destroy(unsigned flags);  // 9
    virtual bool Set(DWORD id);             // 10
    virtual DWORD Get();                    // 11
};

// A list of the choices a setting has. As a pop-up it is seen through the
// handler 64 bytes into it, and as the setting's listener 68 bytes into it.
class CEnumEditControl : public CCompositeControl {
public:
    CEnumEditControl* Construct() XS_REPLACE(0001610b);
    void Destruct() XS_REPLACE(000164ec);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000164c9);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CEnumEditControl** created) XS_REPLACE(0001622c);
    HRESULT Finish(void* context) XS_REPLACE(00015f89);
    // Shows the setting's choices; null lets go of it.
    bool Attach(CChoiceValue* setting) XS_REPLACE(00016022);
    void HandleInputBody(void* a, void* b) XS_REPLACE(0001642e);

    void* const* m_handlerTable;   // 64
    void* const* m_listenerTable;  // 68
    LONG m_changed;                // 6c  the setting changed since the last frame
    CChoiceValue* m_setting;       // 70
    CCompositeControl* m_list;     // 74
    CTextControl* m_heading;       // 78
};

static_assert(sizeof(CEnumEditControl) == 0x7C);

// `this` is 68 bytes into the control.
class CEnumListener {
public:
    void ChangedBody(void* setting) XS_REPLACE(0001619d);
    void OtherChangedBody(void* setting) XS_REPLACE(000161a9);
    void IgnoredBody(void* setting) XS_REPLACE(000161b5);

    void* const* m_table;  // 00
    LONG m_changed;        // 04
};

// `this` is 64 bytes into the control.
class CEnumEditHandler {
public:
    bool HandleButtonBody(int button, int* result) XS_REPLACE(000162db);
    int GetButtonHintBody(int kind) XS_REPLACE(00016001);
    bool Slot3Body() XS_REPLACE(00016156);
    bool Slot4Body() XS_REPLACE(00016187);
    void RefreshBody() XS_REPLACE(00016403);

    CEnumEditControl* Control()
    {
        return reinterpret_cast<CEnumEditControl*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

// The date and time, one box for each part, with the result written above.
class CDateTimeControl : public CCompositeControl {
public:
    CDateTimeControl* Construct() XS_REPLACE(000158e4);
    void Destruct() XS_REPLACE(00015b44);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00015b21);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CDateTimeControl** created) XS_REPLACE(00015b5f);
    HRESULT Finish(void* context) XS_REPLACE(00015953);
    bool Attach(CDateTimeValue* setting) XS_REPLACE(0001586c);
    // The text of one of the boxes in the grid.
    CTextControl* Box(DWORD id) XS_REPLACE(00015596);
    // Writes the time into the boxes.
    bool Update() XS_REPLACE(0001564c);
    // Steps the part whose box is current; false if nothing changed.
    bool Change(int delta) XS_REPLACE(00015c11);
    static WORD XS_THISCALL DaysInMonth(void* self, const SYSTEMTIME* time)
        XS_REPLACE(00015aa9);

    void* const* m_handlerTable;  // 64
    CDateTimeValue* m_setting;    // 68
    CTextControl* m_hour;         // 6c
    CTextControl* m_minute;       // 70
    CTextControl* m_meridiem;     // 74
    CTextControl* m_first;        // 78  month and day, in the order of the grid
    CTextControl* m_second;       // 7c
    CTextControl* m_year;         // 80
    CTextControl* m_preview;      // 84
    CCompositeControl* m_grid;    // 88
    bool m_swapped;               // 8c  day and month change places
    bool m_dayFirst;              // 8d
    SYSTEMTIME m_time;            // 8e
    bool m_known;                 // 9e  the setting has a time, so B may leave
};

static_assert(sizeof(CDateTimeControl) == 0xA0);

class CDateTimeHandler {
public:
    bool HandleButtonBody(int button, int* result) XS_REPLACE(00015e38);
    int GetButtonHintBody(int kind) XS_REPLACE(00015842);
    void RefreshBody() XS_REPLACE(00015af6);

    CDateTimeControl* Control()
    {
        return reinterpret_cast<CDateTimeControl*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

// Four buttons of the controller, pressed in turn.
class CPasscodeCtrl : public CCompositeControl {
public:
    CPasscodeCtrl* Construct() XS_REPLACE(00020140);
    void Destruct() XS_REPLACE(000201a4);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00020181);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CPasscodeCtrl** created) XS_REPLACE(000201c3);
    HRESULT Finish() XS_REPLACE(0001ff08);
    // Empties the four boxes.
    bool Reset() XS_REPLACE(00020082);
    // Puts one button into the next box; false once all four are full.
    bool Press(BYTE value, const wchar_t* text, DWORD colour) XS_REPLACE(0001ffad);

    void* const* m_handlerTable;  // 64
    DWORD m_count;                // 68
    CTextControl* m_prompt;       // 6c
    CCompositeControl* m_grid;    // 70
    CValueItem* m_setting;        // 74  its passcode is at 28
    BYTE m_entered[4];            // 78

private:
    CTextControl* Digit(DWORD index);
};

static_assert(sizeof(CPasscodeCtrl) == 0x7C);

class CPasscodeHandler {
public:
    bool HandleButtonBody(int button, int* result) XS_REPLACE(0002026e);
    int GetButtonHintBody(int kind) XS_REPLACE(0001ff7d);
    void RefreshBody() XS_REPLACE(000203d6);

    CPasscodeCtrl* Control()
    {
        return reinterpret_cast<CPasscodeCtrl*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

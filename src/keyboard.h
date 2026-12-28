// The on-screen keyboard. It edits one setting at a time.
#pragma once
#include <wctype.h>

#include "dialogs.h"
#include "grid.h"

const int kTextSize = 256;

class CVirtualKeyboard : public CCompositeControl {
public:
    CVirtualKeyboard* Construct() XS_REPLACE(00025d7e);
    void Destruct() XS_REPLACE(00026528);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00026505);
    static HRESULT XS_STDCALL New(void* context, const ControlDescription* description,
                                  CVirtualKeyboard** created) XS_REPLACE(00025ddd);
    static HRESULT XS_STDCALL Create(void* context,
                                     const ControlDescription* description) XS_REPLACE(000266e7);
    static HRESULT Register() XS_REPLACE(00026543);

    HRESULT FindParts(void* context) XS_REPLACE(00025a8f);

    CPopupHandler* Handler() { return reinterpret_cast<CPopupHandler*>(&m_handlerTable); }

    // Editing. Each answers a key; `result` closes the pop-up when not 0.
    bool Activate(int* result) XS_REPLACE(00026760);
    bool Type(DWORD key, int* result) XS_REPLACE(00025e8f);
    bool Backspace(int* result) XS_REPLACE(00025b34);
    bool Clear(int* result) XS_REPLACE(00025bb1);
    bool Accept(int* result) XS_REPLACE(00026234);
    bool Cancel(int* result) XS_REPLACE(000262e0);
    bool Shift(int* result) XS_REPLACE(00026580);
    bool ToggleHex(int* result) XS_REPLACE(000265ba);

    bool SetSetting(CValueItem* setting) XS_REPLACE(00025c2f);
    void SetKeys(DWORD keys) XS_REPLACE(000266a0);
    void Relabel(DWORD key, CCommonControl* button) XS_REPLACE(00025cf0);
    void UpdateKeys() XS_REPLACE(000263b6);

    wchar_t Cased(wint_t key) { return m_capitals ? towupper(key) : towlower(key); }
    void ShowText()
    {
        if (m_textControl)
            m_textControl->SetText(m_text, 0);
    }

    void* const* m_handlerTable;    // 064
    CCompositeControl* m_grid;      // 068
    CTextControl* m_textControl;    // 06c
    CTextControl* m_caption;        // 070
    CValueItem* m_setting;          // 074
    DWORD m_keys;                   // 078
    bool m_hex;                     // 07c
    bool m_capitals;                // 07d
    bool m_hexOnly;                 // 07e
    WORD m_unknown80;               // 080
    BYTE m_unused82[0x1E];          // 082
    wchar_t m_text[kTextSize];      // 0a0
    int m_length;                   // 2a0
    bool m_fresh;                   // 2a4  the next character replaces the text
};

#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(offsetof(CVirtualKeyboard, m_grid) == 0x68);
static_assert(offsetof(CVirtualKeyboard, m_setting) == 0x74);
static_assert(offsetof(CVirtualKeyboard, m_text) == 0xA0);
static_assert(offsetof(CVirtualKeyboard, m_length) == 0x2A0);
static_assert(sizeof(CVirtualKeyboard) == 0x2A8);

// The one keyboard, once the screens have made it.
extern "C" CVirtualKeyboard* g_keyboard XS_ORIGINAL(001c54b0);

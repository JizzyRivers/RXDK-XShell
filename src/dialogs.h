// Calls shared by the screens that put up pop-ups and start programs.
#pragma once

#include "menu.h"
#include "settings.h"

// The saved settings.
extern "C" char g_settings[] XS_ORIGINAL(001c5050);

// What CreateControl needs to build a control after start-up.
extern "C" void* g_controlContext XS_ORIGINAL(001bdd84);

// RXDK's _snwprintf, as the original code uses (delink.py's RXDK_CRT). Unlike the
// console's, it empties the buffer and returns -1 when the text does not fit.
extern "C" int PrintWide(wchar_t* out, size_t count, const wchar_t* format,
                          ...) __asm__("__snwprintf");
extern "C" void XS_STDCALL LaunchTitle(const char* directory, const char* file,
                                       int flag) XS_REPLACE(000177ff);

// False if the box could not be made or the work could not be started.
extern "C" bool XS_THISCALL ShowProgress(CMenuSystem* system, const void* description,
                                        const wchar_t* title, const wchar_t* a, const wchar_t* b,
                                        int flag, void* work, void* workContext,
                                        void* doneContext,
                                        PopupCallback done) XS_REPLACE(0001c8d4);
extern "C" bool XS_THISCALL AskConfirm(CMenuSystem* system, const void* description,
                                      const wchar_t* text, void* context, int okResult,
                                      PopupCallback callback) XS_REPLACE(0001bdec);
// The string is formatted with whatever follows. False if nothing was shown.
extern "C" bool ShowMessage(CMenuSystem* system, const void* description, DWORD stringId,
                            int context, int okResult, int callback,
                            ...) XS_REPLACE(0001c123);

extern "C" char g_progressDescription[] XS_ORIGINAL(001ae8a8);
extern "C" char g_confirmDescription[] XS_ORIGINAL(001ab168);
extern "C" char g_messageDescription[] XS_ORIGINAL(001ab0cc);

// How a piece of text is written. Part of its control's description.
struct FontDescription {
    DWORD nameId;          // 00  the font file, in the string table
    DWORD trueType;        // 04  a byte
    DWORD sizeId;          // 08
    DWORD colour;          // 0c
    DWORD background;      // 10
    DWORD backgroundMode;  // 14
    DWORD style;           // 18
    DWORD alignment;       // 1c  as XFONT_SetTextAlignment takes
    DWORD antialias;       // 20
};

static_assert(sizeof(FontDescription) == 0x24);

class CTextControl : public CCommonControl {
public:
    // With `fit`, one line, shortened if it is a path too wide for the control.
    virtual void SetText(const wchar_t* text, DWORD fit);        // 14
    virtual HRESULT CopyText(wchar_t* text, DWORD count);        // 15
    virtual void SetColour(DWORD colour);                        // 16

    CTextControl* Construct() XS_REPLACE(000a8240);
    void Destruct() XS_REPLACE(000a30e0);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000a3160);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CTextControl** created) XS_REPLACE(000a8140);
    HRESULT CreateChildrenBody(void* context, void* data, void* size) XS_REPLACE(000a3190);
    void UpdateScreenRectBody() XS_REPLACE(000a3300);
    void DrawBody(void* context) XS_REPLACE(000a3410);
    void SetTextBody(const wchar_t* text, DWORD fit) XS_REPLACE(000a39e0);
    HRESULT CopyTextBody(wchar_t* text, DWORD count) XS_REPLACE(000a3a10);
    void SetColourBody(DWORD colour) XS_REPLACE(000a33f0);
    void Align();

    BYTE m_unused[0x10];     // 48  never touched
    bool m_fit;              // 58
    XsString m_string;       // 5c
    void* m_fontHandle;      // 78  an XFONT, shared through the font cache
    FontDescription m_font;  // 7c
    LONG m_textX, m_textY;   // a0
};

static_assert(sizeof(CTextControl) == 0xA8);

template <class T> inline T* ControlAs(void* control, char* type)
{
    return static_cast<T*>(DynamicCast(control, 0, TypeCommonControl, type, FALSE));
}

// Makes a control from its description, as the control type table does.
template <class T>
HRESULT CreateControl(void* context, const ControlDescription* description, T** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(T));
    T* control = memory ? static_cast<T*>(memory)->Construct() : nullptr;
    if (!control)
        return E_OUTOFMEMORY;
    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        *created = control;
    else
        control->Destroy(1);
    return hr;
}

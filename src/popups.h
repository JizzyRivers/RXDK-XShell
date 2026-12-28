// The message box that pop-ups are built on, and the progress bar. Written from
// the console's binary.
#pragma once

#include "dialogs.h"
#include "grid.h"

// A box with a heading and either a list or a grid of entries to choose from.
// As a pop-up it is seen through the handler 64 bytes into it.
class CModalMessageControl : public CCompositeControl {
public:
    // Told when the current entry changes; only the classes built on this one
    // that care have it.
    virtual void SelectionChanged();  // 22

    CModalMessageControl* Construct() XS_REPLACE(000131df);
    void Destruct() XS_REPLACE(00012bdd);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(0001321e);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CModalMessageControl** created) XS_REPLACE(0001be8a);
    // Finds the list or grid and the heading among the children just made.
    HRESULT Finish(void* context) XS_REPLACE(0001ae3c);
    bool SetHeading(const wchar_t* text) XS_REPLACE(0001afd9);
    void SelectEntry(DWORD id) XS_REPLACE(0001b004);
    CCommonControl* Current() XS_REPLACE(0001b02a);
    DWORD CurrentEntry() XS_REPLACE(0001bcbc);
    bool Move(int button) XS_REPLACE(0001aeeb);
    void SelectionChangedBody() XS_REPLACE(00013214);

    CPopupHandler* Handler()
    {
        return reinterpret_cast<CPopupHandler*>(reinterpret_cast<BYTE*>(this) + 0x64);
    }
    void SetTables(void* const* control, void* const* handler)
    {
        *reinterpret_cast<void* const**>(this) = control;
        m_handlerTable = handler;
    }

    void* const* m_handlerTable;  // 64
    CCompositeControl* m_grid;    // 68
    CCompositeControl* m_list;    // 6c
    CTextControl* m_heading;      // 70
};

static_assert(sizeof(CModalMessageControl) == 0x74);

// The message box seen as a pop-up: `this` is 64 bytes into it.
class CModalMessageHandler {
public:
    bool HandleButtonBody(int button, int* result) XS_REPLACE(0001bba6);
    int GetButtonHintBody(int kind) XS_REPLACE(0001bc41);
    bool Slot3Body() XS_REPLACE(0001bc94);
    bool Slot4Body() XS_REPLACE(0001bca6);

    CModalMessageControl* Dialog()
    {
        return reinterpret_cast<CModalMessageControl*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

// A progress bar with three lines of text, and the thread that does the work.
class CProgressControl : public CCompositeControl {
public:
    typedef int(XS_STDCALL* Work)(void* progress, void* context);

    CProgressControl* Construct() XS_REPLACE(0001c212);
    void Destruct() XS_REPLACE(0001c2cd);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(0001c439);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CProgressControl** created) XS_REPLACE(0001c354);
    void Finish() XS_REPLACE(0001b062);
    bool Start(Work work, void* context, bool cancellable) XS_REPLACE(0001bcd0);
    void HandleInputBody(void* a, void* b) XS_REPLACE(0001bf39);

    // The thread calls these; the text is put on screen at the next frame.
    void SetTitle(const wchar_t* text) XS_REPLACE(0001c59e);
    void SetText(const wchar_t* text) XS_REPLACE(0001c5dd);
    void SetStatus(const wchar_t* text) XS_REPLACE(0001c61c);

    bool Cancelled() const { return m_cancelled != 0; }
    CPopupHandler* Handler()
    {
        return reinterpret_cast<CPopupHandler*>(reinterpret_cast<BYTE*>(this) + 0x64);
    }

    void* const* m_handlerTable;    // 64
    int m_result;                   // 68  what the work returned
    int m_done;                     // 6c
    int m_cancellable;              // 70
    int m_cancelled;                // 74
    int m_titleStale;               // 78
    int m_textStale;                // 7c
    int m_statusStale;              // 80
    XsString m_title;               // 84
    XsString m_text;                // a0
    XsString m_status;              // bc
    CTextControl* m_titleControl;   // d8
    CTextControl* m_textControl;    // dc
    CTextControl* m_statusControl;  // e0
    HANDLE m_thread;                // e4
    void* m_context;                // e8
    Work m_work;                    // ec
    CRITICAL_SECTION m_lock;        // f0
};

static_assert(sizeof(CProgressControl) == 0x10C);

// The progress bar seen as a pop-up.
class CProgressHandler {
public:
    bool HandleButtonBody(int button, int* result) XS_REPLACE(0001b0fb);
    int GetButtonHintBody(int kind) XS_REPLACE(0001b12b);
    void InputBody(void* a, void* b) XS_REPLACE(0001c2c3);

    CProgressControl* Progress()
    {
        return reinterpret_cast<CProgressControl*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

extern "C" bool XS_STDCALL RegisterControlType(const void* type) XS_REPLACE(000a2510);

// Tells the menu system how to make a kind of control named in a description.
template <class Create> HRESULT RegisterControl(DWORD id, Create create)
{
    struct {
        DWORD unknown;
        DWORD type;
        Create create;
    } const type = {0, id, create};
    return RegisterControlType(&type) ? S_OK : E_FAIL;
}

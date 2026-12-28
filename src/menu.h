// XShell's menu system, its standard menu screen and sub-menu entries, written
// from the console's binary. Names are descriptions, not Microsoft's.
//
// Virtual methods are declared only to make calls through the original tables;
// their bodies are the non-virtual methods tagged with addresses.
#pragma once
#include <stdlib.h>
#include <wchar.h>

#include "controls.h"

class CMenuScreen;

// The list that describes one control to CreateControl.
struct ControlDescription {
    ControlParams params;
    void* childrenA;   // 20  passed to CreateChildren
    void* childrenB;   // 24
    void* data;        // 28  depends on the kind of control
    DWORD dataSize;    // 2c
};

// What a pop-up put on top of a screen answers to. Its class is not yet known.
class CPopupHandler {
public:
    virtual void* Destroy(unsigned flags);                 // 0
    virtual bool HandleButton(int button, int* result);    // 1
    virtual int GetButtonHint(int kind);                   // 2
    virtual bool Slot3();
    virtual bool Slot4();
    virtual int Slot5();
    virtual void Refresh();                                // 6
};

typedef void(XS_STDCALL* PopupCallback)(int result, void* context);

struct Popup {
    PopupCallback callback;
    void* context;
    CPopupHandler* handler;
    CCommonControl* control;  // the handler again, as the control it draws
    Popup* next;              // the pop-up underneath
    bool ownsHandler;
};

struct PadState {
    DWORD unknown00;
    WORD buttons;
    BYTE analog[8];
    SHORT leftX, leftY, rightX, rightY;
};

// Held state of 28 inputs: 0-7 analog buttons, 8-11 digital, 12-19 left stick
// or D-pad directions, 20-27 right stick directions.
enum { kInputs = 28, kNoInput = 28 };

// The standard library's wstring, handled by the original code.
struct XsString {
    DWORD allocator;
    union {
        wchar_t buffer[8];
        wchar_t* pointer;
    };
    DWORD length;
    DWORD capacity;

    const wchar_t* Text() const { return capacity >= 8 ? pointer : buffer; }
};

class CMenuSystem {
public:
    virtual bool HandlePads(const PadState* const* pads);   // 0
    virtual int GetButtonHint(int kind);                    // 1
    virtual bool HandleButton(int button);                  // 2
    virtual void Draw(void* context);                       // 3
    virtual void HandleInput(void* a, DWORD b);             // 4
    virtual bool Back();                                    // 5
    virtual bool SetScreen(CMenuScreen* screen);            // 6

    CMenuSystem* Construct(LONG width, LONG height) XS_REPLACE(0001b2d9);
    bool HandlePadsBody(const PadState* const* pads) XS_REPLACE(0001b36f);
    int GetButtonHintBody(int kind) XS_REPLACE(0001abc1);
    bool HandleButtonBody(int button) XS_REPLACE(0001b68b);
    void DrawBody(void* context) XS_REPLACE(0001b6ed);
    void HandleInputBody(void* a, DWORD b) XS_REPLACE(0001b717);
    bool BackBody() XS_REPLACE(0001ab97);
    bool SetScreenBody(CMenuScreen* screen) XS_REPLACE(0001b755);

    bool ShowPopup(CPopupHandler* handler, void* context, PopupCallback callback,
                   bool owns) XS_REPLACE(0001b79c);
    void DismissPopup(int result) XS_REPLACE(0001aabd);
    void DismissAllPopups() XS_REPLACE(0001ab7c);
    bool Query3() XS_REPLACE(0001abee);
    bool Query4() XS_REPLACE(0001ac18);
    int Query5() XS_REPLACE(0001ac42);
    const wchar_t* Title() XS_REPLACE(0001ac6c);
    void SetHelpText(const wchar_t* text, BYTE flag, DWORD colour) XS_REPLACE(0001ac87);
    void SetHelpTextNarrow(const char* text, BYTE flag, DWORD colour) XS_REPLACE(0001ace7);
    static int XS_STDCALL NextRepeat(int now, unsigned count) XS_REPLACE(0001aa21);

    DWORD m_unknown04;        // 004
    CMenuScreen* m_screen;    // 008
    LONG m_width, m_height;   // 00c
    Popup* m_popup;           // 014  the top one
    bool m_held[kInputs];     // 018
    int m_repeatInput;        // 034
    unsigned m_repeatCount;   // 038
    int m_nextRepeat;         // 03c  tick count
    BYTE m_analogThreshold;   // 040
    WORD m_stickThreshold;    // 042
    bool m_idle;              // 044  nothing held
    bool m_titleStale;        // 045
    wchar_t m_help[0x105];    // 046
    BYTE m_helpFlag;          // 250
    bool m_helpStale;         // 251
    DWORD m_helpColour;       // 254
};

// An entry in a menu; a second base of the control that shows it.
class CMenuItem {
public:
    virtual void SetScreen(CMenuScreen* screen);   // 0
    virtual bool HandleButton(int button);         // 1
    virtual int GetButtonHint(int kind);           // 2
    virtual void Highlighted();                    // 3
    void HighlightedBody() XS_REPLACE(000206ff);
};

class CMenuScreen {
public:
    virtual bool HandleButton(int button);                              // 0
    virtual int GetButtonHint(int kind);                                // 1
    virtual void Draw(void* context);                                   // 2
    virtual void HandleInput(void* a, DWORD b);                         // 3
    virtual HRESULT SetTitle(const wchar_t* title);                     // 4
    virtual const wchar_t* Title();                                     // 5
    virtual CMenuScreen* Parent();                                      // 6
    virtual void SetParent(CMenuScreen* parent);                        // 7
    virtual void OnEnter();                                             // 8
    virtual void OnLeave();                                             // 9
    virtual void Refresh();                                             // 10
    virtual void Slot11(void* a);                                       // 11
    virtual void OnPopupResult(int result, void* context);              // 12
    virtual bool Slot13();                                              // 13
    virtual bool Slot14();                                              // 14
    virtual int Slot15();                                               // 15

    // Shared by the screen classes.
    HRESULT SetTitleBody(const wchar_t* title) XS_REPLACE(0001b857);
    const wchar_t* TitleBody() XS_REPLACE(00012ae8);
    CMenuScreen* ParentBody() XS_REPLACE(00012aec);
    void SetParentBody(CMenuScreen* parent) XS_REPLACE(00012af0);
    void OnEnterBody() XS_REPLACE(00012afc);
    void OnLeaveBody() XS_REPLACE(00012afd);
    void Slot11Body(void* a) XS_REPLACE(00012b18);
    void OnPopupResultBody(int result, void* context) XS_REPLACE(00012b1b);
    int Slot15Body() XS_REPLACE(00012b24);

    wchar_t* m_title;       // 04
    CMenuScreen* m_parent;  // 08
};

// A screen whose content is one list of menu items.
class CStdMenuScreen : public CMenuScreen {
public:
    virtual void UpdateHighlight();                                     // 16
    virtual void* Destroy(unsigned flags);                              // 17
    virtual HRESULT Init(void* context, const ControlDescription* d);   // 18

    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CStdMenuScreen** created) XS_REPLACE(0001b8d1);
    void Destruct() XS_REPLACE(00012b41);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00012b5a);
    HRESULT InitBody(void* context, const ControlDescription* description) XS_REPLACE(0001b94e);
    bool HandleButtonBody(int button) XS_REPLACE(0001ba90);
    int GetButtonHintBody(int kind) XS_REPLACE(0001ad96);
    void DrawBody(void* context) XS_REPLACE(0001ad82);
    void HandleInputBody(void* a, DWORD b) XS_REPLACE(0001ad8c);
    void RefreshBody() XS_REPLACE(0001ad4d);
    bool Slot13Body() XS_REPLACE(0001bb7e);
    bool Slot14Body() XS_REPLACE(0001bb90);
    void UpdateHighlightBody() XS_REPLACE(0001adfb);

    CCompositeControl* m_menu;  // 0c  the list
    CCompositeControl* m_root;  // 10  what is drawn; may be the list itself
};

// An entry that opens another screen.
class CSubMenuItemEntry : public CMenuItem {
public:
    void SetScreenBody(CMenuScreen* screen) XS_REPLACE(00021ce5);
    bool HandleButtonBody(int button) XS_REPLACE(00021df6);
    int GetButtonHintBody(int kind) XS_REPLACE(00021cd0);
    void HighlightedBody() XS_REPLACE(00021e41);

    CMenuScreen* m_target;
    DWORD m_helpId;
};

class CSubMenuItem : public CCompositeControl {
public:
    CSubMenuItem* Construct() XS_REPLACE(00021cfa);
    void Destruct() XS_REPLACE(00021eab);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00021e88);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CSubMenuItem** created) XS_REPLACE(00021d27);

    CSubMenuItemEntry m_item;  // 64
};

static_assert(sizeof(ControlDescription) == 0x30);
static_assert(sizeof(Popup) == 0x18);
static_assert(offsetof(CMenuSystem, m_held) == 0x18);
static_assert(offsetof(CMenuSystem, m_help) == 0x46);
static_assert(offsetof(CMenuSystem, m_helpColour) == 0x254);
static_assert(sizeof(CStdMenuScreen) == 0x14);
static_assert(sizeof(CSubMenuItem) == 0x70);

// Still original code and data.
extern "C" CMenuSystem* g_menuSystem XS_ORIGINAL(001c5038);
extern "C" char g_sounds[] XS_ORIGINAL(001c5d20);

extern "C" void XS_THISCALL PlaySelectSound(void* sounds) XS_REPLACE(00021c8c);
extern "C" void XS_THISCALL PlayBackSound(void* sounds) XS_REPLACE(00021c93);
extern "C" void XS_THISCALL PlayMoveSound(void* sounds) XS_REPLACE(00021c9f);
extern "C" void XS_THISCALL PlayErrorSound(void* sounds) XS_REPLACE(00021cbb);

// In list.cpp.
void* ListCurrent(CCompositeControl* list);
bool ListMoveUp(CCompositeControl* list);
bool ListMoveDown(CCompositeControl* list);
bool ListQuery(CCompositeControl* list);
bool ListSelect(CCompositeControl* list, DWORD id);

extern "C" HRESULT XS_STDCALL CreateControl(void* context, const void* description,
                                            CCommonControl** created) XS_REPLACE(000a25b0);
extern "C" HRESULT XS_STDCALL CreateScreen(void* context, void* a, void* b,
                                           CMenuScreen** created) XS_REPLACE(0001c0c3);
extern "C" const wchar_t* XS_STDCALL LookupString(void* table, DWORD id) XS_REPLACE(000a12cd);
extern "C" const wchar_t* XS_STDCALL LocalisedString(DWORD id) XS_REPLACE(0002ac9e);

// The original casts with Microsoft's run-time type information.
extern "C" void* DynamicCast(void* object, LONG offset, void* from, void* to,
                             BOOL reference) XS_ORIGINAL(00092a40);
extern "C" char TypeCommonControl[] XS_ORIGINAL(001a7580);
extern "C" char TypeCompositeControl[] XS_ORIGINAL(001a75a4);
extern "C" char TypePopupHandler[] XS_ORIGINAL(001a7610);
extern "C" char TypeMenuItem[] XS_ORIGINAL(001a76c4);
extern "C" char TypeList[] XS_ORIGINAL(001bc45c);

extern "C" void* xs_new(size_t size) __asm__("??2@YAPAXI@Z");
extern "C" void xs_delete(void* memory) __asm__("??3@YAXPAX@Z");
extern "C" void* xs_new_array(size_t size) __asm__("??_U@YAPAXI@Z");
extern "C" void xs_delete_array(void* memory) __asm__("??_V@YAXPAX@Z");

// CValueMenuItem and CToggleValueMenuItem: menu entries that show a setting's
// value. The first opens a screen to change it, the second changes it in place.
// Child control 0x64 is the name and 0x65 the value.
#include <string.h>

#include "dialogs.h"

// The description's data for either entry.
struct ValueItemData {
    DWORD helpId;       // 00
    DWORD titleId;      // 04  title of the screen that changes the value
    DWORD colour[4];    // 08  in the order 0, 2, 1, 3 of the setting's state
    void* screenA;      // 18  what CreateScreen is given
    void* screenB;      // 1c
};

// The setting has these bits in its state.
enum { kSettingLocked = 1, kSettingColour = 3 };

// The base that a setting calls when it changes.
struct CValueItemListener {
    void* const* vtable;
};
struct CToggleItemListener {
    void* const* vtable;
};

extern "C" char TypeToggleableValue[] XS_ORIGINAL(001bc7dc);
extern "C" char TypeValueText[] XS_ORIGINAL(001a76e0);

extern "C" void* const ValueItem_entryTable[] XS_ORIGINAL(0007ccc8);
extern "C" void* const ValueItem_controlTable[] XS_ORIGINAL(0007cce4);
extern "C" void* const ValueItem_listenerTable[] XS_ORIGINAL(0007ccb4);
extern "C" void* const ToggleItem_entryTable[] XS_ORIGINAL(0007cc28);
extern "C" void* const ToggleItem_controlTable[] XS_ORIGINAL(0007cc44);
extern "C" void* const ToggleItem_listenerTable[] XS_ORIGINAL(0007cc14);

static CTextControl* ChildText(CCompositeControl& control, DWORD id)
{
    return static_cast<CTextControl*>(
        DynamicCast(control.FindChild(id, 1), 0, TypeCommonControl, TypeValueText, FALSE));
}

// Reads the setting again and shows it. `state` picks one of the four colours.
static void ShowValue(CValueItem* setting, wchar_t* text, DWORD& state, CTextControl* shown,
                      const DWORD* colour)
{
    DWORD count = 0x104;
    setting->Format(text, &count);
    state = setting->State();
    if (!shown)
        return;
    shown->SetText(text, 0);
    static const BYTE order[4] = {0, 2, 1, 3};
    shown->SetColour(colour[order[state & kSettingColour]]);
}

class CValueMenuItem : public CMenuItem {
public:
    CValueMenuItem* Construct() XS_REPLACE(00024a1b);
    void Destruct() XS_REPLACE(00024ac0);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00024a9d);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CCompositeControl** created) XS_REPLACE(0002585c);
    HRESULT Load(void* context, const ValueItemData* data) XS_REPLACE(0002554a);

    void SetScreenBody(CMenuScreen* screen) XS_REPLACE(00023f0c);
    bool HandleButtonBody(int button) XS_REPLACE(0002464d);
    int GetButtonHintBody(int kind) XS_REPLACE(00023f19);
    void HighlightedBody() XS_REPLACE(00023f42);

    CCompositeControl m_control;    // 004
    CValueItemListener m_listener;  // 068
    wchar_t m_text[0x104];          // 06c
    DWORD m_state;                  // 274
    DWORD m_helpId;                 // 278
    DWORD m_titleId;                // 27c
    CTextControl* m_name;           // 280
    CTextControl* m_value;          // 284
    CMenuScreen* m_screen;          // 288
    CValueItem* m_setting;            // 28c
    bool m_changed;                 // 290
    DWORD m_colour[4];              // 294
};

class CToggleValueMenuItem : public CMenuItem {
public:
    CToggleValueMenuItem* Construct() XS_REPLACE(0002448a);
    void Destruct() XS_REPLACE(00024af4);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00024ad1);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CCompositeControl** created) XS_REPLACE(0002592b);
    HRESULT Load(void* context, const ValueItemData* data) XS_REPLACE(000256b5);

    void SetScreenBody(CMenuScreen* screen) XS_REPLACE(00024027);
    bool HandleButtonBody(int button) XS_REPLACE(0002402a);
    int GetButtonHintBody(int kind) XS_REPLACE(000240a7);
    void HighlightedBody() XS_REPLACE(000240d0);

    CCompositeControl m_control;     // 004
    CToggleItemListener m_listener;  // 068
    wchar_t m_text[0x104];           // 06c
    DWORD m_state;                   // 274
    DWORD m_helpId;                  // 278
    CTextControl* m_name;            // 27c
    CTextControl* m_value;           // 280
    CValueItem* m_setting;             // 284
    bool m_changed;                  // 288
    DWORD m_colour[4];               // 28c
};

#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(sizeof(ValueItemData) == 0x20);
static_assert(offsetof(CValueMenuItem, m_listener) == 0x68);
static_assert(offsetof(CValueMenuItem, m_colour) == 0x294);
static_assert(sizeof(CValueMenuItem) == 0x2a4);
static_assert(offsetof(CToggleValueMenuItem, m_colour) == 0x28c);
static_assert(sizeof(CToggleValueMenuItem) == 0x29c);

// The controls' Draw, entered with the address of the control inside the entry.
class CValueMenuItemControl : public CCompositeControl {
public:
    void DrawValueBody(void* context) XS_REPLACE(00023e34);
    void DrawToggleBody(void* context) XS_REPLACE(00023f4f);
};

// The listeners' slots, entered with the address of the base inside the entry.
struct CValueItemChanges : CValueItemListener {
    void Slot0Body(void* setting) XS_REPLACE(00024a82);
    void Slot1Body(void* setting) XS_REPLACE(00024a85);
    void Slot2Body(void* setting) XS_REPLACE(00024a91);
};
struct CToggleItemChanges : CToggleItemListener {
    void Slot0Body(void* setting) XS_REPLACE(000244e2);
    void Slot1Body(void* setting) XS_REPLACE(000244e5);
    void Slot2Body(void* setting) XS_REPLACE(000244f1);
};

template <class T> static T* EntryOf(void* member, size_t offset)
{
    return reinterpret_cast<T*>(static_cast<char*>(member) - offset);
}

void CValueMenuItemControl::DrawValueBody(void* context)
{
    CValueMenuItem* item = EntryOf<CValueMenuItem>(this, offsetof(CValueMenuItem, m_control));
    if (item->m_changed) {
        item->m_changed = false;
        ShowValue(item->m_setting, item->m_text, item->m_state, item->m_value, item->m_colour);
    }
    CCompositeControl::DrawBody(context);
}

void CValueMenuItemControl::DrawToggleBody(void* context)
{
    CToggleValueMenuItem* item =
        EntryOf<CToggleValueMenuItem>(this, offsetof(CToggleValueMenuItem, m_control));
    if (item->m_changed) {
        item->m_changed = false;
        ShowValue(item->m_setting, item->m_text, item->m_state, item->m_value, item->m_colour);
    }
    CCompositeControl::DrawBody(context);
}

void CValueItemChanges::Slot0Body(void*) {}
void CValueItemChanges::Slot1Body(void*)
{
    EntryOf<CValueMenuItem>(this, offsetof(CValueMenuItem, m_listener))->m_changed = true;
}
void CValueItemChanges::Slot2Body(void* setting) { Slot1Body(setting); }

void CToggleItemChanges::Slot0Body(void*) {}
void CToggleItemChanges::Slot1Body(void*)
{
    EntryOf<CToggleValueMenuItem>(this, offsetof(CToggleValueMenuItem, m_listener))->m_changed =
        true;
}
void CToggleItemChanges::Slot2Body(void* setting) { Slot1Body(setting); }

CValueMenuItem* CValueMenuItem::Construct()
{
    m_control.Construct();
    *reinterpret_cast<void* const**>(this) = ValueItem_entryTable;
    *reinterpret_cast<void* const**>(&m_control) = ValueItem_controlTable;
    m_listener.vtable = ValueItem_listenerTable;
    m_helpId = 0;
    m_titleId = 0;
    m_name = nullptr;
    m_value = nullptr;
    m_screen = nullptr;
    m_changed = false;
    return this;
}

void CValueMenuItem::Destruct() { m_control.Destruct(); }

void* CValueMenuItem::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT XS_STDCALL CValueMenuItem::Create(void* context, const ControlDescription* description,
                                          CCompositeControl** created)
{
    *created = nullptr;
    if (description->dataSize != sizeof(ValueItemData))
        return E_INVALIDARG;
    const ValueItemData* data = static_cast<const ValueItemData*>(description->data);
    void* memory = xs_new(sizeof(CValueMenuItem));
    if (!memory)
        return E_OUTOFMEMORY;
    CValueMenuItem* item = static_cast<CValueMenuItem*>(memory)->Construct();
    CCompositeControl* control = &item->m_control;

    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = item->Load(context, data);
    if (FAILED(hr))
        control->Destroy(1);
    else
        *created = control;
    return hr;
}

HRESULT CValueMenuItem::Load(void* context, const ValueItemData* data)
{
    m_helpId = data->helpId;
    memcpy(m_colour, data->colour, sizeof(m_colour));
    m_setting = FindSetting(reinterpret_cast<void*>(m_helpId));
    if (!m_setting)
        return E_INVALIDARG;
    if (CreateScreen(context, data->screenA, data->screenB, &m_screen) >= 0) {
        if (const wchar_t* title = LookupString(context, data->titleId))
            m_screen->SetTitle(title);
        m_titleId = data->titleId;
        m_name = ChildText(m_control, 0x64);
        m_value = ChildText(m_control, 0x65);
        if (m_name)
            m_name->SetText(m_setting->Title(), 0);
        m_changed = true;
        m_setting->AddListener(&m_listener);
    }
    return S_OK;
}

void CValueMenuItem::SetScreenBody(CMenuScreen* screen) { m_screen->SetParent(screen); }

bool CValueMenuItem::HandleButtonBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    if (m_state & kSettingLocked) {
        PlayErrorSound(g_sounds);
    } else {
        PlaySelectSound(g_sounds);
        g_menuSystem->SetScreen(m_screen);
    }
    return true;
}

int CValueMenuItem::GetButtonHintBody(int kind)
{
    return (kind == 0 || kind == 10) && !(m_state & kSettingLocked) ? 0x46 : 0;
}

void CValueMenuItem::HighlightedBody() { m_setting->ShowHelp(); }

CToggleValueMenuItem* CToggleValueMenuItem::Construct()
{
    m_control.Construct();
    *reinterpret_cast<void* const**>(this) = ToggleItem_entryTable;
    *reinterpret_cast<void* const**>(&m_control) = ToggleItem_controlTable;
    m_listener.vtable = ToggleItem_listenerTable;
    m_helpId = 0;
    m_name = nullptr;
    m_value = nullptr;
    m_changed = false;
    return this;
}

void CToggleValueMenuItem::Destruct() { m_control.Destruct(); }

void* CToggleValueMenuItem::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT XS_STDCALL CToggleValueMenuItem::Create(void* context,
                                                const ControlDescription* description,
                                                CCompositeControl** created)
{
    *created = nullptr;
    if (description->dataSize != sizeof(ValueItemData))
        return E_INVALIDARG;
    const ValueItemData* data = static_cast<const ValueItemData*>(description->data);
    void* memory = xs_new(sizeof(CToggleValueMenuItem));
    if (!memory)
        return E_OUTOFMEMORY;
    CToggleValueMenuItem* item = static_cast<CToggleValueMenuItem*>(memory)->Construct();
    CCompositeControl* control = &item->m_control;

    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = item->Load(context, data);
    if (FAILED(hr))
        control->Destroy(1);
    else
        *created = control;
    return hr;
}

HRESULT CToggleValueMenuItem::Load(void*, const ValueItemData* data)
{
    m_helpId = data->helpId;
    memcpy(m_colour, data->colour, sizeof(m_colour));
    m_setting = FindSetting(reinterpret_cast<void*>(m_helpId));
    if (!m_setting)
        return E_INVALIDARG;
    m_name = ChildText(m_control, 0x64);
    m_value = ChildText(m_control, 0x65);
    if (m_name)
        m_name->SetText(m_setting->Title(), 0);
    m_changed = true;
    m_setting->AddListener(&m_listener);
    return S_OK;
}

void CToggleValueMenuItem::SetScreenBody(CMenuScreen*) {}

bool CToggleValueMenuItem::HandleButtonBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    if (m_state & kSettingLocked) {
        PlayErrorSound(g_sounds);
    } else {
        PlaySelectSound(g_sounds);
        CToggleableValue* value = static_cast<CToggleableValue*>(
            DynamicCast(m_setting, 0, TypeValueItem, TypeToggleableValue, FALSE));
        if (value) {
            value->Toggle(button);
            m_changed = true;
        }
    }
    return true;
}

int CToggleValueMenuItem::GetButtonHintBody(int kind)
{
    return (kind == 0 || kind == 10) && !(m_state & kSettingLocked) ? 0x45 : 0;
}

void CToggleValueMenuItem::HighlightedBody() { m_setting->ShowHelp(); }

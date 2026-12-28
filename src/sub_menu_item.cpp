// CSubMenuItem, the menu entry that opens another screen, and the default
// behaviour every menu item inherits.
#include "menu.h"

extern "C" void* const CSubMenuItem_vtable[] XS_ORIGINAL(0007c66c);
extern "C" void* const CSubMenuItem_item_vtable[] XS_ORIGINAL(0007c654);

void CMenuItem::HighlightedBody()
{
    g_menuSystem->SetHelpText(nullptr, 0, 0xFFCCCCB0);
}

CSubMenuItem* CSubMenuItem::Construct()
{
    CCompositeControl::Construct();
    m_item.m_target = nullptr;
    *reinterpret_cast<void* const**>(this) = CSubMenuItem_vtable;
    *reinterpret_cast<void* const**>(&m_item) = CSubMenuItem_item_vtable;
    return this;
}

void CSubMenuItem::Destruct()
{
    CCompositeControl::Destruct();
}

void* CSubMenuItem::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

// What a sub-menu description carries in its data.
struct SubMenuData {
    void* screenA;
    void* screenB;
    DWORD titleId;
    DWORD helpId;
};

HRESULT XS_STDCALL CSubMenuItem::Create(void* context, const ControlDescription* description,
                                        CSubMenuItem** created)
{
    *created = nullptr;
    if (description->dataSize != sizeof(SubMenuData))
        return E_INVALIDARG;
    const SubMenuData* data = static_cast<const SubMenuData*>(description->data);

    CSubMenuItem* item = static_cast<CSubMenuItem*>(xs_new(sizeof(CSubMenuItem)));
    if (!item)
        return E_OUTOFMEMORY;
    item->Construct();

    HRESULT hr = item->Init(&description->params);
    if (FAILED(hr))
        return hr;
    hr = item->CreateChildren(context, description->childrenA, description->childrenB);
    if (FAILED(hr))
        return hr;

    // A screen that cannot be created leaves an entry that only beeps.
    if (SUCCEEDED(CreateScreen(context, data->screenA, data->screenB, &item->m_item.m_target)))
        item->m_item.m_target->SetTitle(LookupString(context, data->titleId));
    item->m_item.m_helpId = data->helpId;
    *created = item;
    return hr;
}

void CSubMenuItemEntry::SetScreenBody(CMenuScreen* screen)
{
    if (m_target)
        m_target->SetParent(screen);
}

bool CSubMenuItemEntry::HandleButtonBody(int button)
{
    if (button == 0 || button == 10) {  // A or Start
        if (m_target) {
            PlaySelectSound(g_sounds);
            g_menuSystem->SetScreen(m_target);
        } else {
            PlayErrorSound(g_sounds);
        }
    }
    return false;
}

int CSubMenuItemEntry::GetButtonHintBody(int kind)
{
    return kind == 0 ? 0x44 : 0;
}

void CSubMenuItemEntry::HighlightedBody()
{
    if (m_helpId)
        g_menuSystem->SetHelpText(LocalisedString(m_helpId), 0, 0xFFCCCCB0);
}

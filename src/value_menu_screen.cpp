// CValueMenuScreen: a screen that shows the pop-up for changing one setting,
// in place of a list. It has no destructor.
#include "dialogs.h"

class CValueItemPopup : public CPopupHandler {
public:
    virtual void HandleInput(void* a, DWORD b);  // 7
};

extern "C" void* const CValueMenuScreen_vtable[] XS_ORIGINAL(0007cbbc);

class CValueMenuScreen : public CMenuScreen {
public:
    CValueMenuScreen* Construct() XS_REPLACE(00024442);
    static HRESULT XS_STDCALL Create(void* context, void* id,
                                     CValueMenuScreen** created) XS_REPLACE(0002452f);
    HRESULT InitBody(void* context, void* id) XS_REPLACE(00024ec6);  // slot 16
    bool HandleButtonBody(int button) XS_REPLACE(00024602);
    int GetButtonHintBody(int kind) XS_REPLACE(00023e08);
    void DrawBody(void* context) XS_REPLACE(00023e1f);
    void HandleInputBody(void* a, DWORD b) XS_REPLACE(00023de8);
    void OnEnterBody() XS_REPLACE(000245b1);
    void OnLeaveBody() XS_REPLACE(00023dfd);
    void RefreshBody() XS_REPLACE(00023dd6);
    bool Slot13Body() XS_REPLACE(00024462);
    bool Slot14Body() XS_REPLACE(00024476);

    void* m_id;              // 0c
    CValueItem* m_setting;     // 10
    CCommonControl* m_view;  // 14  the pop-up, as something to draw
    CValueItemPopup* m_popup;  // 18
};

static_assert(sizeof(CValueMenuScreen) == 0x1c);

CValueMenuScreen* CValueMenuScreen::Construct()
{
    m_title = nullptr;
    m_parent = nullptr;
    *reinterpret_cast<void* const**>(this) = CValueMenuScreen_vtable;
    m_id = nullptr;
    m_setting = nullptr;
    m_view = nullptr;
    m_popup = nullptr;
    return this;
}

HRESULT XS_STDCALL CValueMenuScreen::Create(void* context, void* id, CValueMenuScreen** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CValueMenuScreen));
    if (!memory)
        return E_OUTOFMEMORY;
    CValueMenuScreen* screen = static_cast<CValueMenuScreen*>(memory)->Construct();

    const HRESULT hr = screen->InitBody(context, id);
    if (FAILED(hr))
        xs_delete(screen);
    else
        *created = screen;
    return hr;
}

HRESULT CValueMenuScreen::InitBody(void*, void* id)
{
    m_id = id;
    m_setting = FindSetting(id);
    if (!m_setting)
        return E_INVALIDARG;
    SetTitle(m_setting->Title());
    return S_OK;
}

bool CValueMenuScreen::HandleButtonBody(int button)
{
    if (!m_popup)
        return false;
    int result = 0;
    const bool handled = m_popup->HandleButton(button, &result);
    if (result)
        g_menuSystem->Back();
    return handled;
}

int CValueMenuScreen::GetButtonHintBody(int kind)
{
    return m_popup ? m_popup->GetButtonHint(kind) : 0;
}

void CValueMenuScreen::DrawBody(void* context)
{
    if (m_view)
        m_view->Draw(context);
}

void CValueMenuScreen::HandleInputBody(void* a, DWORD b)
{
    if (m_popup)
        m_popup->HandleInput(a, b);
}

void CValueMenuScreen::OnEnterBody()
{
    m_popup = static_cast<CValueItemPopup*>(m_setting->Handler());
    m_view = static_cast<CCommonControl*>(
        DynamicCast(m_popup, 0, TypePopupHandler, TypeCommonControl, FALSE));
    if (m_view)
        m_view->SetOrigin(g_menuSystem->m_width, g_menuSystem->m_height);
}

void CValueMenuScreen::OnLeaveBody()
{
    m_popup = nullptr;
    m_view = nullptr;
}

void CValueMenuScreen::RefreshBody()
{
    if (m_popup)
        m_popup->Refresh();
}

bool CValueMenuScreen::Slot13Body() { return m_popup ? m_popup->Slot3() : false; }

bool CValueMenuScreen::Slot14Body() { return m_popup ? m_popup->Slot4() : false; }

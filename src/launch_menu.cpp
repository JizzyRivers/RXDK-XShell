// CLaunchMenu: the program list, the first screen XShell shows.
#include "program_list.h"
#include "saved_settings.h"

// Messages: "delete <name>?" is string 0x122A, progress is 0x122B, and failure
// is 0x122C, or 0x122D for result 1.
enum { kConfirmResult = 0xBBA, kDeleteResult = 0xBB9 };

CLaunchMenu* CLaunchMenu::Construct()
{
    m_title = nullptr;
    m_menu = nullptr;
    m_root = nullptr;
    *reinterpret_cast<void* const**>(this) = CLaunchMenu_vtable;
    m_scanner = nullptr;
    m_sortOrder = false;
    m_tools = nullptr;
    m_stopped = false;
    return this;
}

void CLaunchMenu::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CLaunchMenu_vtable;
    CStdMenuScreen::Destruct();
}

void* CLaunchMenu::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT CLaunchMenu::InitBody(void* context, const ControlDescription* description)
{
    const HRESULT hr = CStdMenuScreen::InitBody(context, description);
    if (FAILED(hr))
        return hr;

    m_sortOrder = SavedBlock()->expandedView != 0;
    void* memory = xs_new(sizeof(CTitleScanner));
    m_scanner = memory ? static_cast<CTitleScanner*>(memory)->Construct() : nullptr;
    m_scanner->Start(1000);

    CCommonControl* tools;
    if (CreateControl(context, g_toolsDescription, &tools) >= 0) {
        m_tools = ControlAs<CMenuItem>(tools, TypeMenuItem);
        m_tools->SetScreen(this);
    }
    ShowSortTitle();
    return S_OK;
}

void CLaunchMenu::ShowSortTitle() { SetTitle(LocalisedString(m_sortOrder ? 0x16 : 0x15)); }

void CLaunchMenu::StopScanning()
{
    m_stopped = true;
    m_scanner->Stop();
}

// Entries the scanner has found are added to the list a few at a time.
void CLaunchMenu::HandleInputBody(void*, DWORD b)
{
    if (m_stopped || !m_scanner->Fill(m_menu, m_sortOrder) || (b & 0x80000000))
        return;
    if (CMenuItem* item = ControlAs<CMenuItem>(ListCurrent(m_menu), TypeMenuItem))
        item->Highlighted();
}

int CLaunchMenu::GetButtonHintBody(int kind)
{
    if (kind == 2)
        return 0x3F;
    if (kind == 3)
        return m_sortOrder ? 0x41 : 0x40;
    return CStdMenuScreen::GetButtonHintBody(kind);
}

bool CLaunchMenu::HandleButtonBody(int button)
{
    if (CStdMenuScreen::HandleButtonBody(button))
        return true;
    switch (button) {
    case 2:  // X: tools
        return m_tools ? m_tools->HandleButton(0) : false;
    case 3:  // Y: change the order
        m_sortOrder = !m_sortOrder;
        AsSavedSettings(g_settings)->SetExpandedView(m_sortOrder);
        PlaySortSound(g_sounds);
        ShowSortTitle();
        ApplySortOrder();
        Refresh();
        return true;
    case 5:
        if (DeleteCurrent())
            PlaySelectSound(g_sounds);
        else
            PlayErrorSound(g_sounds);
        return false;
    default:
        return false;
    }
}

void CLaunchMenu::ApplySortOrder()
{
    for (CCommonControl* child = m_menu->FirstChild(); child; child = m_menu->NextChild(child)) {
        if (CProgramItem* item = ControlAs<CProgramItem>(child, TypeProgramItem))
            item->SetVisibleUnlessTitle(m_sortOrder);
    }
    // Control 0x450 is shown only when something follows it.
    if (CCommonControl* divider = m_menu->FindChild(0x450, 0))
        divider->SetVisible(m_menu->NextChild(divider) != nullptr);
}

void CLaunchMenu::LayoutList()
{
    const bool large = !SavedBlock()->noIconView;
    for (CCommonControl* child = m_menu->FirstChild(); child; child = m_menu->NextChild(child)) {
        if (CProgramItem* item = ControlAs<CProgramItem>(child, TypeProgramItem))
            item->Layout(large);
    }

    if (CCompositeControl* divider =
            ControlAs<CCompositeControl>(m_menu->FindChild(0x450, 0), TypeCompositeControl)) {
        if (CCommonControl* first = divider->FirstChild())
            first->Move((large ? 0x45 : 0) + 6, first->m_y, true);
        divider->SetHeight(large ? 0x38 : 0x1B);
    }

    // The list's own class, not yet written, keeps its scroll bar at 64.
    void* member = reinterpret_cast<void**>(m_menu)[0x64 / 4];
    if (void* bar = ControlAs<CCommonControl>(member, TypeScrollBar))
        SetScrollPosition(bar, (large ? 0x45 : 0) + 3, 0, 0, 0);
    ListRefresh(m_menu);
}

void CLaunchMenu::OnEnterBody() { LayoutList(); }

int CLaunchMenu::Slot15Body() { return SavedBlock()->noIconView ? 2 : 1; }

// Holds the scanner off until the question has been answered or the files are
// gone.
bool CLaunchMenu::DeleteCurrent()
{
    m_scanner->Lock();
    CProgramItem* item = ControlAs<CProgramItem>(ListCurrent(m_menu), TypeProgramItem);
    if (!item || !item->CanDelete()) {
        m_scanner->Unlock();
        return false;
    }

    wchar_t question[0x400];
    PrintWide(question, 0x400, LocalisedString(0x122A), item->m_item.m_title->name);
    question[0x3FF] = 0;
    AskConfirm(g_menuSystem, g_confirmDescription, question, this, kConfirmResult,
               ConfirmedCallback);
    return true;
}

void CLaunchMenu::Confirmed(int result)
{
    if (result != kDeleteResult) {
        m_scanner->Unlock();
        return;
    }
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(0x122B), L"", L"", 1,
                 reinterpret_cast<void*>(DeleteWorkCallback), this, this, DeletedCallback);
}

int CLaunchMenu::DeleteWork(void* progress)
{
    CProgramItem* item = ControlAs<CProgramItem>(ListCurrent(m_menu), TypeProgramItem);
    return item ? item->DeleteFiles(progress) : 0;
}

void CLaunchMenu::Deleted(int result)
{
    if (result == 0) {
        if (CProgramItem* item = ControlAs<CProgramItem>(ListCurrent(m_menu), TypeProgramItem))
            item->Hide();
    } else {
        ShowMessage(g_menuSystem, g_messageDescription, result != 2 ? 0x122D : 0x122C, 0, 0, 0);
    }
    // Look again whether or not the disk says it has changed.
    m_scanner->m_accessCount = 0xFFFFFFFF;
    m_scanner->Unlock();
}

void XS_STDCALL CLaunchMenu::ConfirmedCallback(int result, void* menu)
{
    static_cast<CLaunchMenu*>(menu)->Confirmed(result);
}

int XS_STDCALL CLaunchMenu::DeleteWorkCallback(void* progress, void* menu)
{
    return static_cast<CLaunchMenu*>(menu)->DeleteWork(progress);
}

void XS_STDCALL CLaunchMenu::DeletedCallback(int result, void* menu)
{
    static_cast<CLaunchMenu*>(menu)->Deleted(result);
}

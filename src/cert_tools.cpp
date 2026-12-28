// CCertToolsMenuScreen: the certification tools, written from the console's
// binary. The menu entries are told apart by their control ids.
#include <stdio.h>
#include <string.h>

#include "cert_work.h"
#include "dialogs.h"
#include "storage.h"
#include "strings.h"
#include "saved_settings.h"

extern "C" void XS_THISCALL SetNumberCaption(CIntegerValue*,
                                             const wchar_t*) XS_REPLACE(0001474a);
// The caption a number is asked for with, kept after the value's own fields.
extern "C" void XS_THISCALL SetNumberCaption(CIntegerValue* value, const wchar_t* text)
{
    BYTE* object = reinterpret_cast<BYTE*>(value);
    StringAssign(reinterpret_cast<XsString*>(object + 0x28), text);
    object[0x24] = 1;
}
extern "C" char g_certSettingA XS_ORIGINAL(001c52a8);
extern "C" char g_certSettingB XS_ORIGINAL(001c52a9);
extern "C" char g_emptyDescription[] XS_ORIGINAL(001acdcc);
extern "C" char g_driveListDescription[] XS_ORIGINAL(001ae694);
extern "C" char g_titleListDescription[] XS_ORIGINAL(001ae7bc);
extern "C" char TypeDriveList[] XS_ORIGINAL(001a7664);
extern "C" char TypeTitleList[] XS_ORIGINAL(001a7694);
extern "C" void* const CCertToolsMenuScreen_vtable[] XS_ORIGINAL(0007b594);

class CCertToolsMenuScreen : public CStdMenuScreen {
public:
    CCertToolsMenuScreen* Construct() XS_REPLACE(00012d42);
    void Destruct() XS_REPLACE(00014468);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00014727);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CCertToolsMenuScreen** created) XS_REPLACE(00012d5e);
    HRESULT InitBody(void* context, const ControlDescription* description) XS_REPLACE(0001286d);
    bool HandleButtonBody(int button) XS_REPLACE(00014bb2);
    int GetButtonHintBody(int kind) XS_REPLACE(00012888);
    void RefreshBody() XS_REPLACE(00013241);
    void UpdateHighlightBody() XS_REPLACE(00013472);
    void OnPopupResultBody(int result, void* context) XS_REPLACE(00014535);

    void ShowHelp() XS_REPLACE(00012f97);
    void Start(int command, int cancellable) XS_REPLACE(000144c7);
    int Run(void* progress, int command) XS_REPLACE(0001405d);
    static int XS_STDCALL RunCallback(void* progress, void* work) XS_REPLACE(0001449a);
    void AskNumber(DWORD value, int flag, DWORD helpId, const wchar_t* title, int command,
                   DWORD minimum, DWORD maximum) XS_REPLACE(00014845);
    void PickDriveToClear() XS_REPLACE(00012dcf);
    void PickTitle() XS_REPLACE(00012eb3);

    void PickList(const void* description, char* type, int command, DWORD emptyMessage);

    CIntegerValue* m_value;  // 14
    int m_choice;           // 18
    int m_passed;           // 1c
    BYTE m_text[0x108];     // 20
    BYTE m_report[0x0c];    // 128
    BYTE m_reportText[0x64];  // 134
};

static_assert(offsetof(CCertToolsMenuScreen, m_text) == 0x20);
static_assert(offsetof(CCertToolsMenuScreen, m_reportText) == 0x134);
static_assert(sizeof(CCertToolsMenuScreen) == 0x198);

struct CertWork {
    CCertToolsMenuScreen* screen;
    int command;
};

CCertToolsMenuScreen* CCertToolsMenuScreen::Construct()
{
    m_title = nullptr;
    m_parent = nullptr;
    m_menu = nullptr;
    m_root = nullptr;
    *reinterpret_cast<void* const**>(this) = CCertToolsMenuScreen_vtable;
    m_value = nullptr;
    return this;
}

void CCertToolsMenuScreen::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CCertToolsMenuScreen_vtable;
    if (m_value) {
        m_value->Destruct();
        xs_delete(m_value);
    }
    CStdMenuScreen::Destruct();
}

void* CCertToolsMenuScreen::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT XS_STDCALL CCertToolsMenuScreen::Create(void* context,
                                                const ControlDescription* description,
                                                CCertToolsMenuScreen** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CCertToolsMenuScreen));
    if (!memory)
        return E_OUTOFMEMORY;
    CCertToolsMenuScreen* screen = static_cast<CCertToolsMenuScreen*>(memory)->Construct();

    const HRESULT hr = screen->Init(context, description);
    if (FAILED(hr))
        screen->Destroy(1);
    else
        *created = screen;
    return hr;
}

HRESULT CCertToolsMenuScreen::InitBody(void* context, const ControlDescription* description)
{
    const HRESULT hr = CStdMenuScreen::InitBody(context, description);
    return FAILED(hr) ? hr : S_OK;
}

int CCertToolsMenuScreen::GetButtonHintBody(int kind)
{
    if (kind == 0)
        return 0x44;
    return kind == 1 ? 0x3C : 0;
}

// An entry's help string follows its id by two.
void CCertToolsMenuScreen::ShowHelp()
{
    const DWORD colour = 0xFFCCCCB0;
    CCommonControl* current = static_cast<CCommonControl*>(ListCurrent(m_menu));
    if (!current) {
        g_menuSystem->SetHelpText(nullptr, 0, colour);
        return;
    }
    if (CMenuItem* item = ControlAs<CMenuItem>(current, TypeMenuItem))
        item->Highlighted();
    else
        g_menuSystem->SetHelpText(LocalisedString(current->m_id + 2), 0, colour);
}

void CCertToolsMenuScreen::RefreshBody() { ShowHelp(); }

void CCertToolsMenuScreen::UpdateHighlightBody()
{
    ShowHelp();
    PlayMoveSound(g_sounds);
}

bool CCertToolsMenuScreen::HandleButtonBody(int button)
{
    if (button != 0 && button != 10)
        return CStdMenuScreen::HandleButtonBody(button);

    CCommonControl* current = static_cast<CCommonControl*>(ListCurrent(m_menu));
    if (!current)
        return true;
    PlaySelectSound(g_sounds);

    wchar_t title[0x400];
    const DWORD command = current->m_id;
    switch (command) {
    case 0xFA:
    case 0xFD:
    case 0x115:
    case 0x118:
    case 0x11B:
    case 0x12A:
    case 0x13C:
        Start(command, 0);
        break;
    case 0x106:
        Start(command, 1);
        break;
    case 0x103: {
        const DWORD value = HardDisk()->FreeBlocks();
        PrintWide(title, 0x400, LocalisedString(0x1770), value);
        title[0x3FF] = 0;
        AskNumber(value, 0, 0x177F, title, 1, 0, value);
        break;
    }
    case 0x109:
        PickDriveToClear();
        break;
    case 0x10C:
        AskConfirm(g_menuSystem, g_emptyDescription, nullptr, reinterpret_cast<void*>(4), 0,
                   nullptr);
        break;
    case 0x10F:
        AsSavedSettings(g_settings)->SetSafeArea(!g_certSettingA);
        break;
    case 0x112:
        AsSavedSettings(g_settings)->SetHdtvSafeArea(!g_certSettingB);
        break;
    case 0x11E:
    case 0x130:
    case 0x133: {
        const DWORD titleId = command == 0x11E ? 0x1776 : command == 0x130 ? 0x1784 : 0x1785;
        const int popup = command == 0x11E ? 2 : command == 0x130 ? 5 : 6;
        PrintWide(title, 0x400, LocalisedString(titleId));
        title[0x3FF] = 0;
        AskNumber(0, 1, 0x1780, title, popup, 0, 0xFFFFFFFF);
        break;
    }
    case 0x121:
        PickTitle();
        break;
    case 0x12D:
        ShowMessage(g_menuSystem, g_messageDescription, 0x1772, 0x12D, 0, 0);
        break;
    case 0x136:
        LaunchTitle("c:\\devkit\\cert\\friend", "certfriend.xbc", 0);
        break;
    case 0x139:
        LaunchTitle("c:\\devkit\\cert\\invite", "certinvite.xbc", 0);
        break;
    default:
        return CStdMenuScreen::HandleButtonBody(button);
    }
    return true;
}

void CCertToolsMenuScreen::Start(int command, int cancellable)
{
    const wchar_t* title = LocalisedString(0x1771);
    CertWork* work = static_cast<CertWork*>(xs_new(sizeof(CertWork)));
    work->screen = this;
    work->command = command;
    ShowProgress(g_menuSystem, g_progressDescription, title, LocalisedString(0x1781),
                 LocalisedString(command), cancellable,
                 reinterpret_cast<void*>(RunCallback), work, reinterpret_cast<void*>(command),
                 nullptr);
}

int XS_STDCALL CCertToolsMenuScreen::RunCallback(void* progress, void* context)
{
    CertWork* work = static_cast<CertWork*>(context);
    const int result = work->screen->Run(progress, work->command);
    xs_delete(work);
    return result;
}

// Runs on the pop-up's thread. A number asked for first is read and the pop-up
// that asked is destroyed.
int CCertToolsMenuScreen::Run(void* progress, int command)
{
    char name[9] = {};
    DWORD number = 0;
    if (m_value) {
        number = m_value->Value();
        sprintf(name, "%08X", static_cast<unsigned>(number));
        m_value->Destruct();
        xs_delete(m_value);
        m_value = nullptr;
    }

    switch (command) {
    case 0xFA:
        return CCertTools::Get()->RemoveSoundtracksAndNicknames();
    case 0xFD:
        return CCertTools::Get()->RemoveSoundtracks();
    case 0x103:
        return CCertTools::Get()->FillBlocks(number);
    case 0x106:
        return CCertTools::Get()->FragmentFolders(progress);
    case 0x109:
        return CCertTools::Get()->ClearUtilityDrive(m_choice);
    case 0x115:
        return CCertTools::Get()->CreateSoundtrack();
    case 0x118:
        return CCertTools::Get()->SetNickname();
    case 0x11B:
        return CCertTools::Get()->NameMemoryUnits();
    case 0x11E:
        return CCertTools::Get()->CreateSavedGame(name);
    case 0x121:
        memset(name, 0, sizeof(name));
        sprintf(name, "%08X", m_choice);
        return CCertTools::Get()->ConsumeSaveSlots(name);
    case 0x12A:
        return CCertTools::Get()->ListAllFiles();
    case 0x130:
        m_passed = 0;
        m_text[0] = 0;
        return CCertTools::Get()->FindReservedFolder(name, &m_passed,
                                                    reinterpret_cast<char*>(m_text));
    case 0x133:
        m_passed = 0;
        m_text[0] = 0;
        return CCertTools::Get()->FindUserSignature(name, &m_passed, m_report,
                                                     reinterpret_cast<char*>(m_text));
    case 0x13C:
        return CCertTools::Get()->DeleteCertFiles(nullptr);
    default:
        return 0;
    }
}

// `context` is a small number naming the pop-up that closed, or the command
// whose work finished, when `result` is its HRESULT.
void CCertToolsMenuScreen::OnPopupResultBody(int result, void* context)
{
    if (result == 0xBBA)
        return;
    const DWORD command = reinterpret_cast<DWORD>(context);
    switch (command) {
    case 1:
        Start(0x103, 0);
        return;
    case 2:
        Start(0x11E, 0);
        return;
    case 3:
        m_choice = result;
        Start(0x109, 0);
        return;
    case 4:
        return;
    case 5:
        Start(0x130, 0);
        return;
    case 6:
        Start(0x133, 0);
        return;
    case 7:
        m_choice = result;
        Start(0x121, 0);
        return;
    case 0x12D:
    case 0x1773:
    case 0x1774:
        return;
    }

    if (result < 0) {
        ShowMessage(g_menuSystem, g_messageDescription, 0x1774, 0x1774, 0, 0, result);
        return;
    }
    DWORD message = 0x1773;
    const void* first = L"";
    const void* second = L"";
    if (command == 0x12A) {
        message = 0x1775;
    } else if (command == 0x130) {
        message = m_passed ? 0x1786 : 0x1787;
        first = m_text;
    } else if (command == 0x133) {
        message = m_passed ? 0x1788 : 0x1789;
        first = m_reportText;
        second = m_text;
    }
    ShowMessage(g_menuSystem, g_messageDescription, message, 0x1773, 0, 0, first, second);
}

void CCertToolsMenuScreen::AskNumber(DWORD value, int flag, DWORD helpId, const wchar_t* title,
                                     int command, DWORD minimum, DWORD maximum)
{
    if (m_value) {
        m_value->Destruct();
        xs_delete(m_value);
        m_value = nullptr;
    }
    void* memory = xs_new(sizeof(CIntegerValue));
    m_value = memory ? static_cast<CIntegerValue*>(memory)->Construct(10, 0, flag, helpId, 0) : nullptr;
    if (!m_value)
        return;
    if (title)
        SetNumberCaption(m_value, title);
    m_value->m_minimum = minimum;
    m_value->m_maximum = maximum;
    m_value->Set(value);
    g_menuSystem->ShowPopup(m_value->Handler(), reinterpret_cast<void*>(command), nullptr, false);
}

// The list is a control that is also a pop-up, its handler at 64 and the number
// of entries at 74.
void CCertToolsMenuScreen::PickList(const void* description, char* type, int command,
                                    DWORD emptyMessage)
{
    CCommonControl* control = nullptr;
    const HRESULT hr = CreateControl(g_controlContext, description, &control);
    if (hr >= 0) {
        if (char* list = ControlAs<char>(control, type)) {
            if (*reinterpret_cast<DWORD*>(list + 0x74)) {
                g_menuSystem->ShowPopup(reinterpret_cast<CPopupHandler*>(list + 0x64),
                                        reinterpret_cast<void*>(command), nullptr, true);
            } else {
                if (control)
                    control->Destroy(1);
                ShowMessage(g_menuSystem, g_messageDescription, emptyMessage, 0x1773, 0, 0);
            }
            return;
        }
        if (control)
            control->Destroy(1);
    }
    ShowMessage(g_menuSystem, g_messageDescription, 0x1774, 0x1774, 0, 0, hr);
}

void CCertToolsMenuScreen::PickDriveToClear()
{
    PickList(g_driveListDescription, TypeDriveList, 3, 0x1783);
}

void CCertToolsMenuScreen::PickTitle() { PickList(g_titleListDescription, TypeTitleList, 7, 0x178B); }

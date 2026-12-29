// Where assets are opened from, and "Theme" in the system settings, picked from
// a list of the folders in XShell. The console's XShell has no themes.
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include <xtl.h>

#include "controls.h"
#include "descriptions.h"
#include "dialogs.h"
#include "launch.h"
#include "list.h"
#include "saved_settings.h"
#include "settings.h"
#include "theme.h"
#include "value_popups.h"
#include "vtables.h"
#include "theme_colours.h"

extern "C" const char ThemeValue_tableDataType[];

namespace {

const DWORD kThemeId = 0xf3;  // no setting of the console's has it
const size_t kNameSize = 43;  // the longest name FATX has, with the end
const DWORD kMostThemes = 32;
const wchar_t kDefault[] = L"Default";

wchar_t s_theme[kNameSize];  // empty for Default

// The folders in XShell, Default first. A theme's number in the list is one
// more than its place here.
wchar_t s_names[kMostThemes][kNameSize];
DWORD s_count;

void FindThemes()
{
    wcscpy(s_names[0], kDefault);
    s_count = 1;
    WIN32_FIND_DATAA found;
    const HANDLE search = FindFirstFileA("b:\\*", &found);
    if (search == INVALID_HANDLE_VALUE)
        return;
    do {
        if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
            !_stricmp(found.cFileName, "Default"))
            continue;
        _snwprintf(s_names[s_count], kNameSize - 1, L"%S", found.cFileName);
        s_names[s_count][kNameSize - 1] = 0;
        ++s_count;
    } while (s_count < kMostThemes && FindNextFileA(search, &found));
    FindClose(search);
}

// The pop-up is the launcher language's, with one row for each folder.
ControlDescription s_popup, s_title, s_list;
ControlDescription s_items[kMostThemes];
const void* s_popupParts[3];
const void* s_rows[kMostThemes];
ControlList s_popupList;
ListData s_listData;

void DescribePopup()
{
    FindThemes();
    s_popup = LauncherLanguageValue_description[0];
    const ControlList* parts = static_cast<const ControlList*>(s_popup.childrenA);
    // Its title, the current choice and the list.
    s_title = *static_cast<const ControlDescription*>(parts->items[0]);
    s_list = *static_cast<const ControlDescription*>(parts->items[2]);
    const ListData* languages = static_cast<const ListData*>(s_list.childrenA);
    const ControlDescription* row =
        static_cast<const ControlDescription*>(languages->children.items[0]);
    for (DWORD i = 0; i < s_count; ++i) {
        s_items[i] = *row;
        s_items[i].params.id = i + 1;
        s_rows[i] = &s_items[i];
    }
    s_listData = {{s_count, s_rows}, languages->highlight};
    s_list.childrenA = &s_listData;
    s_popupParts[0] = &s_title;
    s_popupParts[1] = parts->items[1];
    s_popupParts[2] = &s_list;
    s_popupList = {3, s_popupParts};
    s_popup.childrenA = &s_popupList;
}

void SetRowText(CCompositeControl* at, DWORD id, const wchar_t* text)
{
    CCommonControl* child = at->FindChild(id, 0xFFFFFFFF);
    if (CTextControl* control = ControlAs<CTextControl>(child, CTextControl_type))
        control->SetText(text, FALSE);
}

CEnumEditControl* s_control;

CEnumEditControl* MakePopup()
{
    DescribePopup();
    CCommonControl* made;
    if (CreateControl(g_controlContext, &s_popup, &made) < 0)
        return nullptr;
    CEnumEditControl* control = static_cast<CEnumEditControl*>(
        DynamicCast(made, 0, CCommonControl_type, CEnumEditControl_type, FALSE));
    if (!control)
        return nullptr;
    // The copied descriptions say "Language" and name a language; say ours.
    SetRowText(control, s_title.params.id, L"Theme");
    for (DWORD i = 0; i < s_count; ++i) {
        CCommonControl* row = control->m_list->FindChild(i + 1, 0xFFFFFFFF);
        CCompositeControl* parts =
            static_cast<CCompositeControl*>(DynamicCast(row, 0, CCommonControl_type,
                                                        CCompositeControl_type, FALSE));
        if (parts)
            SetRowText(parts, 1, s_names[i]);
    }
    return control;
}

class CThemeValue : public CValueItem {
public:
    const wchar_t* TitleText() { return L"Theme:"; }  // in the list
    const wchar_t* CaptionText() { return L"Theme"; }
    void Help()
    {
        g_menuSystem->SetHelpText(L"Choose how XShell looks and sounds", 0, colour::kText);
    }
    bool FormatBody(wchar_t* text, DWORD* count)
    {
        const DWORD size = *count;
        wcsncpy(text, s_theme[0] ? s_theme : kDefault, size - 1);
        text[size - 1] = 0;
        *count = static_cast<DWORD>(wcslen(text));
        return true;
    }
    bool SetTextBody(const wchar_t*) { return false; }
    DWORD StateBody() { return 0; }
    bool ResetBody() { return Choose(L""); }
    CPopupHandler* HandlerBody()
    {
        if (!s_control)
            s_control = MakePopup();
        if (!s_control)
            return nullptr;
        s_control->Attach(reinterpret_cast<CChoiceValue*>(this));
        return reinterpret_cast<CPopupHandler*>(reinterpret_cast<BYTE*>(s_control) + 0x64);
    }
    void* Destroy(unsigned) { return this; }
    bool SetBody(DWORD id)
    {
        if (!id || id > s_count)
            return false;
        return Choose(id == 1 ? L"" : s_names[id - 1]);
    }
    DWORD GetBody()
    {
        for (DWORD i = 1; i < s_count; ++i) {
            if (!_wcsicmp(s_theme, s_names[i]))
                return i + 1;
        }
        return 1;
    }

private:
    // As with the language, a new theme is loaded by starting again.
    bool Choose(const wchar_t* name)
    {
        if (wcscmp(s_theme, name)) {
            wcsncpy(s_theme, name, kNameSize - 1);
            AsSavedSettings(g_settings)->Save();
            NotifyChanged();
            if (SavedBlock()->restartOnLanguage)
                RestartConsole();
        }
        return true;
    }
};

static_assert(sizeof(CThemeValue) == 0x24);

}  // namespace

void AssetPath(const char* path, char (&found)[MAX_PATH])
{
    if (_strnicmp(path, "b:\\", 3)) {
        _snprintf(found, MAX_PATH - 1, "%s", path);
        found[MAX_PATH - 1] = 0;
        return;
    }
    if (s_theme[0]) {
        _snprintf(found, MAX_PATH - 1, "b:\\%ls\\%s", s_theme, path + 3);
        found[MAX_PATH - 1] = 0;
        if (GetFileAttributesA(found) != 0xFFFFFFFF)
            return;
    }
    _snprintf(found, MAX_PATH - 1, "b:\\Default\\%s", path + 3);
    found[MAX_PATH - 1] = 0;
}

void AssetPath(const wchar_t* path, wchar_t (&found)[MAX_PATH])
{
    char narrow[MAX_PATH], resolved[MAX_PATH];
    _snprintf(narrow, MAX_PATH - 1, "%ls", path);
    narrow[MAX_PATH - 1] = 0;
    AssetPath(narrow, resolved);
    _snwprintf(found, MAX_PATH - 1, L"%S", resolved);
    found[MAX_PATH - 1] = 0;
}

const wchar_t* ThemeName() { return s_theme; }

void ThemeReset() { s_theme[0] = 0; }

bool ThemeRead(const wchar_t* name, const wchar_t* value)
{
    if (_wcsicmp(name, L"Theme"))
        return false;
    if (value) {
        wcsncpy(s_theme, value, kNameSize - 1);
        s_theme[kNameSize - 1] = 0;
        if (!_wcsicmp(s_theme, kDefault))
            s_theme[0] = 0;
    }
    return true;
}

// The compiler needs these pointed at before SLOT, being only declared here.
SEEN(&CValueItem::CheckTextBody);

extern "C" void RegisterThemeSetting();
extern "C" void RegisterThemeSetting()
{
    void* memory = xs_new(sizeof(CThemeValue));
    if (!memory)
        return;
    extern const VTable<12> ThemeValue_tableData;
    CThemeValue* setting = static_cast<CThemeValue*>(memory);
    setting->CValueItem::Construct();
    *reinterpret_cast<void* const**>(setting) = ThemeValue_tableData.slot;
    setting->Register(kThemeId, 0, 0, 0);
}

extern const VTable<12> ThemeValue_tableData = {
    ThemeValue_tableDataType,
    {
        SLOT(CThemeValue::TitleText),     // 00
        SLOT(CThemeValue::Help),          // 01
        SLOT(CThemeValue::CaptionText),   // 02
        SLOT(CThemeValue::FormatBody),    // 03
        SLOT(CThemeValue::SetTextBody),   // 04
        SLOT(CThemeValue::StateBody),     // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CThemeValue::ResetBody),     // 07
        SLOT(CThemeValue::HandlerBody),   // 08
        SLOT(CThemeValue::Destroy),       // 09
        SLOT(CThemeValue::SetBody),       // 10
        SLOT(CThemeValue::GetBody),       // 11
    },
};

// The message box, the pop-ups that are only a message box, the progress bar and
// the calls that put them up. Written from the console's binary.
#include "strings.h"
#include "popups.h"
#include "cache_partitions.h"

#include <string.h>

extern "C" char g_partitionEntryDescription[] XS_ORIGINAL(001ae5e0);
extern "C" char g_titleEntryDescription[] XS_ORIGINAL(001ae708);
// The drive the saved games are on.
extern "C" char g_savedGameDrive XS_ORIGINAL(001c5d30);
extern "C" HRESULT XS_STDCALL CreateControl(void* context, const void* description,
                                            CCommonControl** created) XS_REPLACE(000a25b0);

extern "C" void* const CPopupHandler_vtable[] XS_ORIGINAL(0007b564);
extern "C" void* const CModalMessageControl_vtable[] XS_ORIGINAL(0007b624);
extern "C" void* const CModalMessageHandler_vtable[] XS_ORIGINAL(0007b5f4);
extern "C" void* const CProgressControl_vtable[] XS_ORIGINAL(0007bef4);
extern "C" void* const CProgressHandler_vtable[] XS_ORIGINAL(0007bec4);
extern "C" void* const CChooseUtilityPartition_vtable[] XS_ORIGINAL(0007b6cc);
extern "C" void* const CChooseUtilityPartitionHandler_vtable[] XS_ORIGINAL(0007b698);
extern "C" void* const CChooseSavedGameTitleDir_vtable[] XS_ORIGINAL(0007b774);
extern "C" void* const CChooseSavedGameTitleDirHandler_vtable[] XS_ORIGINAL(0007b740);
extern "C" void* const CSetUserAccountCtrl_vtable[] XS_ORIGINAL(0007bd1c);
extern "C" void* const CSetUserAccountHandler_vtable[] XS_ORIGINAL(0007bce8);
extern "C" void* const CChooseManageAccountCtrl_vtable[] XS_ORIGINAL(0007bdc4);
extern "C" void* const CChooseManageAccountHandler_vtable[] XS_ORIGINAL(0007bd90);

extern "C" char TypeModalMessage[] XS_ORIGINAL(001a7700);
extern "C" char TypeProgressControl[] XS_ORIGINAL(001bc728);
extern "C" char TypeGridControl[] XS_ORIGINAL(001bc43c);
extern "C" char TypeTextControl[] XS_ORIGINAL(001a76e0);



// RXDK's _vsnwprintf, as delink.py's RXDK_CRT gives the original code.
extern "C" int FormatWide(wchar_t* out, size_t count, const wchar_t* format,
                          va_list args) __asm__("__vsnwprintf");

namespace {

const int kCancelled = 0xBBA;

// A new message box of a class built on it, which has `size` bytes.
CModalMessageControl* NewMessage(size_t size)
{
    void* memory = xs_new(size);
    return memory ? static_cast<CModalMessageControl*>(memory)->Construct() : nullptr;
}

void SetIfStale(int& stale, CTextControl* control, const XsString& text)
{
    if (stale) {
        stale = 0;
        if (control)
            control->SetText(text.Text(), 0);
    }
}

}  // namespace

// -- the message box

CModalMessageControl* CModalMessageControl::Construct()
{
    CCompositeControl::Construct();
    m_grid = nullptr;
    m_list = nullptr;
    m_heading = nullptr;
    SetTables(CModalMessageControl_vtable, CModalMessageHandler_vtable);
    return this;
}

void CModalMessageControl::Destruct()
{
    m_handlerTable = CPopupHandler_vtable;
    CCompositeControl::Destruct();
}

void* CModalMessageControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT XS_STDCALL CModalMessageControl::Create(void* context,
                                                const ControlDescription* description,
                                                CModalMessageControl** created)
{
    *created = nullptr;
    if (description->dataSize)
        return E_INVALIDARG;
    CModalMessageControl* box = NewMessage(sizeof(CModalMessageControl));
    if (!box)
        return E_OUTOFMEMORY;

    HRESULT hr = box->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = box->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = box->Finish(context);
    if (SUCCEEDED(hr))
        *created = box;
    else
        box->Destroy(1);
    return hr;
}

HRESULT CModalMessageControl::Finish(void* context)
{
    m_list = ControlAs<CCompositeControl>(FindChild(0x3E9, 2), TypeList);
    if (!m_list)
        m_grid = ControlAs<CCompositeControl>(FindChild(0x3E9, 7), TypeGridControl);
    if (!m_list && !m_grid)
        return E_INVALIDARG;
    m_heading = ControlAs<CTextControl>(FindChild(0x3E8, 0xFFFFFFFF), TypeTextControl);
    return S_OK;
}

bool CModalMessageControl::SetHeading(const wchar_t* text)
{
    if (!m_heading || !text)
        return false;
    m_heading->SetText(text, 0);
    return true;
}

void CModalMessageControl::SelectEntry(DWORD id)
{
    if (m_grid)
        GridSelect(m_grid, id);
    else if (m_list)
        ListSelect(m_list, id);
}

CCommonControl* CModalMessageControl::Current()
{
    if (m_grid) {
        int column, row;
        return GridCurrent(m_grid, &column, &row);
    }
    return m_list ? static_cast<CCommonControl*>(ListCurrent(m_list)) : nullptr;
}

DWORD CModalMessageControl::CurrentEntry()
{
    CCommonControl* current = Current();
    return current ? current->m_id : 0;
}

// Buttons 12 to 19 are the directions: up, down, right, left, then the corners.
bool CModalMessageControl::Move(int button)
{
    bool moved;
    if (m_list) {
        if (button == 12 || button == 16 || button == 17)
            moved = ListMoveUp(m_list);
        else if (button == 13 || button == 18 || button == 19)
            moved = ListMoveDown(m_list);
        else
            return false;
    } else if (m_grid && button >= 12 && button <= 19) {
        static const signed char steps[8][2] = {{0, -1}, {0, 1},   {1, 0},  {-1, 0},
                                                {-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
        moved = GridStep(m_grid, steps[button - 12][0], steps[button - 12][1]);
    } else {
        return false;
    }
    if (moved) {
        PlayMoveSound(g_sounds);
        SelectionChanged();
    }
    return true;
}

// -- the message box as a pop-up

bool CModalMessageHandler::HandleButtonBody(int button, int* result)
{
    *result = 0;
    if (button == 0 || button == 10) {
        CCommonControl* current = Dialog()->Current();
        if (current && !(current->m_flags & (kHidden | kFlag2))) {
            PlaySelectSound(g_sounds);
            *result = current->m_id;
        } else {
            PlayErrorSound(g_sounds);
        }
        return true;
    }
    if (button == 1 || button == 11) {
        *result = kCancelled;
        PlayBackSound(g_sounds);
        return true;
    }
    if (button >= 12 && button <= 19)
        return Dialog()->Move(button);
    return false;
}

// The help string for A, according to what A would do, and for B.
int CModalMessageHandler::GetButtonHintBody(int kind)
{
    if (kind == 1)
        return 0x3C;
    if (kind == 0) {
        CCommonControl* current = Dialog()->Current();
        if (current && !(current->m_flags & (kHidden | kFlag2))) {
            if (current->m_id == 0xBB9)
                return 0x43;
            return current->m_id == kCancelled ? 0x42 : 0x44;
        }
    }
    return 0;
}

bool CModalMessageHandler::Slot3Body()
{
    CCompositeControl* list = Dialog()->m_list;
    return list && ListQuery(list);
}

bool CModalMessageHandler::Slot4Body()
{
    CCompositeControl* list = Dialog()->m_list;
    return list && *reinterpret_cast<const DWORD*>(reinterpret_cast<const BYTE*>(list) + 0x70);
}

// -- what a pop-up does when its class says nothing else

class CDefaultPopupHandler {
public:
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00012bae);
    bool Slot3Body() XS_REPLACE(00012b84);
    bool Slot4Body() XS_REPLACE(00012b87);
    int Slot5Body() XS_REPLACE(00012b8a);
    void RefreshBody() XS_REPLACE(00012b8e);
    void Slot7Body(void* a, void* b) XS_REPLACE(00012ba8);
    void Slot8Body(void* a, void* b) XS_REPLACE(00012bab);

    void* const* m_table;
};

void* CDefaultPopupHandler::DeletingDestructor(unsigned flags)
{
    m_table = CPopupHandler_vtable;
    if (flags & 1)
        xs_delete(this);
    return this;
}

bool CDefaultPopupHandler::Slot3Body() { return false; }
bool CDefaultPopupHandler::Slot4Body() { return false; }
int CDefaultPopupHandler::Slot5Body() { return 2; }

void CDefaultPopupHandler::RefreshBody()
{
    g_menuSystem->SetHelpText(nullptr, 0, 0xFFCCCCB0);
}

void CDefaultPopupHandler::Slot7Body(void*, void*) {}
void CDefaultPopupHandler::Slot8Body(void*, void*) {}

void CModalMessageControl::SelectionChangedBody() { Handler()->Refresh(); }

void CProgressHandler::InputBody(void* a, void* b) { Progress()->HandleInputBody(a, b); }

// -- pop-ups that add nothing to the message box but their tables and fields

class CChooseUtilityPartition : public CModalMessageControl {
public:
    CChooseUtilityPartition* Construct() XS_REPLACE(00013246);
    void Destruct() XS_REPLACE(00013292);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(0001326f);
    // Adds the entry for one title's partition after `after`.
    CCommonControl* AddEntry(DWORD index, CCommonControl* after) XS_REPLACE(0001300c);
    void Fill() XS_REPLACE(00013484);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CChooseUtilityPartition** created) XS_REPLACE(000139a4);

    DWORD m_count;                // 74
    CachePartition* m_partitions;  // 78  freed with the pop-up
};

CChooseUtilityPartition* CChooseUtilityPartition::Construct()
{
    CModalMessageControl::Construct();
    m_count = 0;
    m_partitions = nullptr;
    SetTables(CChooseUtilityPartition_vtable, CChooseUtilityPartitionHandler_vtable);
    return this;
}

void CChooseUtilityPartition::Destruct()
{
    SetTables(CChooseUtilityPartition_vtable, CChooseUtilityPartitionHandler_vtable);
    xs_delete(m_partitions);
    CModalMessageControl::Destruct();
}

void* CChooseUtilityPartition::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

class CChooseSavedGameTitleDir : public CModalMessageControl {
public:
    CChooseSavedGameTitleDir* Construct() XS_REPLACE(000132bb);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000132df);
    CCommonControl* AddEntry(DWORD titleId, CCommonControl* after) XS_REPLACE(000130e5);
    void Fill() XS_REPLACE(00013543);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CChooseSavedGameTitleDir** created) XS_REPLACE(00013a5b);

    DWORD m_count;  // 74
};

CChooseSavedGameTitleDir* CChooseSavedGameTitleDir::Construct()
{
    CModalMessageControl::Construct();
    m_count = 0;
    SetTables(CChooseSavedGameTitleDir_vtable, CChooseSavedGameTitleDirHandler_vtable);
    return this;
}

void* CChooseSavedGameTitleDir::DeletingDestructor(unsigned flags)
{
    CModalMessageControl::Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

// The saved games of one title, or its partition: the entry's number is the
// title's, and its text shows it.
static CCommonControl* AddTitleEntry(CModalMessageControl* box, const void* description,
                                     DWORD titleId, CCommonControl* after)
{
    CCommonControl* made = nullptr;
    if (FAILED(CreateControl(g_controlContext, description, &made)))
        return made;
    CCompositeControl* entry =
        ControlAs<CCompositeControl>(made, TypeCompositeControl);
    entry->m_id = titleId;
    CTextControl* text = ControlAs<CTextControl>(entry->FindChild(1, 1), TypeTextControl);
    wchar_t number[10];
    PrintWide(number, 10, L"%0.8X", titleId);
    text->SetText(number, 0);
    box->m_list->InsertChild(made, after);
    return made;
}

CCommonControl* CChooseUtilityPartition::AddEntry(DWORD index, CCommonControl* after)
{
    return AddTitleEntry(this, g_partitionEntryDescription, m_partitions[index].titleId, after);
}

void CChooseUtilityPartition::Fill()
{
    ReadCachePartitions(nullptr, 0, &m_count);
    if (m_count) {
        const DWORD size = m_count * sizeof(CachePartition);
        m_partitions = static_cast<CachePartition*>(xs_new(size));
        if (m_partitions) {
            memset(m_partitions, 0, size);
            ReadCachePartitions(m_partitions, size, &m_count);
        } else {
            m_count = 0;
        }
    }
    DWORD added = 0;
    CCommonControl* after = nullptr;
    for (DWORD i = 0; i < m_count; ++i) {
        if (!m_partitions[i].inUse)
            continue;
        after = AddEntry(i, after);
        if (after)
            ++added;
    }
    m_count = added;
}

CCommonControl* CChooseSavedGameTitleDir::AddEntry(DWORD titleId, CCommonControl* after)
{
    CCommonControl* made = AddTitleEntry(this, g_titleEntryDescription, titleId, after);
    if (made)
        ++m_count;
    return made;
}

void CChooseSavedGameTitleDir::Fill()
{
    char pattern[] = "x:\\*";
    pattern[0] = g_savedGameDrive;
    WIN32_FIND_DATAA found;
    HANDLE search = FindFirstFileA(pattern, &found);
    if (search == INVALID_HANDLE_VALUE)
        return;
    CCommonControl* after = nullptr;
    do {
        if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
            continue;
        char* end;
        DWORD titleId = strtoul(found.cFileName, &end, 16);
        if (!*end && end - found.cFileName == 8)
            after = AddEntry(titleId, after);
    } while (FindNextFileA(search, &found));
    FindClose(search);
}

// The two choosers are made like the message box, then fill themselves.
template <class Chooser>
static HRESULT CreateChooser(void* context, const ControlDescription* description,
                             Chooser** created)
{
    *created = nullptr;
    if (description->dataSize)
        return E_INVALIDARG;
    void* memory = xs_new(sizeof(Chooser));
    Chooser* box = memory ? static_cast<Chooser*>(memory)->Construct() : nullptr;
    if (!box)
        return E_OUTOFMEMORY;

    HRESULT hr = box->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = box->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = box->Finish(context);
    if (SUCCEEDED(hr)) {
        box->Fill();
        *created = box;
    } else {
        box->Destroy(1);
    }
    return hr;
}

HRESULT XS_STDCALL CChooseUtilityPartition::Create(void* context,
                                                   const ControlDescription* description,
                                                   CChooseUtilityPartition** created)
{
    return CreateChooser(context, description, created);
}

HRESULT XS_STDCALL CChooseSavedGameTitleDir::Create(void* context,
                                                    const ControlDescription* description,
                                                    CChooseSavedGameTitleDir** created)
{
    return CreateChooser(context, description, created);
}

// The saved-title chooser says what it is for.
class CSavedTitleHandler {
public:
    void RefreshBody() XS_REPLACE(000131a4);
};

void CSavedTitleHandler::RefreshBody()
{
    g_menuSystem->SetHelpText(LocalisedString(0x13F), 0, 0xFFCCCCB0);
}

class CSetUserAccountCtrl : public CModalMessageControl {
public:
    CSetUserAccountCtrl* Construct() XS_REPLACE(00019b57);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00019b76);
};

CSetUserAccountCtrl* CSetUserAccountCtrl::Construct()
{
    CModalMessageControl::Construct();
    SetTables(CSetUserAccountCtrl_vtable, CSetUserAccountHandler_vtable);
    return this;
}

void* CSetUserAccountCtrl::DeletingDestructor(unsigned flags)
{
    CModalMessageControl::Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

class CChooseManageAccountOptionCtrl : public CModalMessageControl {
public:
    CChooseManageAccountOptionCtrl* Construct() XS_REPLACE(00019b9e);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00019bbd);
};

CChooseManageAccountOptionCtrl* CChooseManageAccountOptionCtrl::Construct()
{
    CModalMessageControl::Construct();
    SetTables(CChooseManageAccountCtrl_vtable, CChooseManageAccountHandler_vtable);
    return this;
}

void* CChooseManageAccountOptionCtrl::DeletingDestructor(unsigned flags)
{
    CModalMessageControl::Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

// -- the progress bar

CProgressControl* CProgressControl::Construct()
{
    CCompositeControl::Construct();
    *reinterpret_cast<void* const**>(this) = CProgressControl_vtable;
    m_handlerTable = CProgressHandler_vtable;
    m_result = m_done = m_cancellable = m_cancelled = 0;
    m_titleStale = m_textStale = m_statusStale = 0;
    StringConstruct(&m_title);
    StringConstruct(&m_text);
    StringConstruct(&m_status);
    m_titleControl = m_textControl = m_statusControl = nullptr;
    m_thread = nullptr;
    m_context = nullptr;
    m_work = nullptr;
    InitializeCriticalSection(&m_lock);
    return this;
}

void CProgressControl::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CProgressControl_vtable;
    m_handlerTable = CProgressHandler_vtable;
    if (m_thread) {
        WaitForSingleObject(m_thread, INFINITE);
        CloseHandle(m_thread);
        m_thread = nullptr;
    }
    StringTidy(&m_status, 1, 0);
    StringTidy(&m_text, 1, 0);
    StringTidy(&m_title, 1, 0);
    m_handlerTable = CPopupHandler_vtable;
    CCompositeControl::Destruct();
}

void* CProgressControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT XS_STDCALL CProgressControl::Create(void* context, const ControlDescription* description,
                                            CProgressControl** created)
{
    *created = nullptr;
    if (description->dataSize)
        return E_INVALIDARG;
    void* memory = xs_new(sizeof(CProgressControl));
    if (!memory)
        return E_OUTOFMEMORY;
    CProgressControl* progress = static_cast<CProgressControl*>(memory)->Construct();

    HRESULT hr = progress->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = progress->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr)) {
        progress->Finish();
        *created = progress;
    } else {
        progress->Destroy(1);
    }
    return hr;
}

void CProgressControl::Finish()
{
    m_titleControl = ControlAs<CTextControl>(FindChild(0x64, 1), TypeTextControl);
    m_textControl = ControlAs<CTextControl>(FindChild(0x65, 1), TypeTextControl);
    m_statusControl = ControlAs<CTextControl>(FindChild(0x66, 1), TypeTextControl);
    if (m_statusControl)
        m_statusControl->SetVisible(false);
}

static DWORD WINAPI ProgressThread(void* parameter)
{
    CProgressControl* progress = static_cast<CProgressControl*>(parameter);
    progress->m_result = progress->m_work(progress, progress->m_context);
    EnterCriticalSection(&progress->m_lock);
    progress->m_done = 1;
    LeaveCriticalSection(&progress->m_lock);
    return 0;
}

bool CProgressControl::Start(Work work, void* context, bool cancellable)
{
    m_context = context;
    m_work = work;
    m_cancellable = cancellable;
    DWORD id;
    m_thread = CreateThread(nullptr, 0, ProgressThread, this, 0, &id);
    return m_thread != nullptr;
}

// Each frame: what the thread has changed is shown, and once it has finished the
// pop-up goes, passing on what the work returned.
void CProgressControl::HandleInputBody(void* a, void* b)
{
    EnterCriticalSection(&m_lock);
    SetIfStale(m_textStale, m_textControl, m_text);
    SetIfStale(m_statusStale, m_statusControl, m_status);
    SetIfStale(m_titleStale, m_titleControl, m_title);
    if (m_cancelled && m_statusControl)
        m_statusControl->SetVisible(true);
    const int done = m_done;
    if (done) {
        m_done = 0;
        CloseHandle(m_thread);
        m_thread = nullptr;
    }
    LeaveCriticalSection(&m_lock);
    if (done)
        g_menuSystem->DismissPopup(m_result);
}

void CProgressControl::SetTitle(const wchar_t* text)
{
    EnterCriticalSection(&m_lock);
    StringAssign(&m_title, text);
    m_titleStale = 1;
    LeaveCriticalSection(&m_lock);
}

void CProgressControl::SetText(const wchar_t* text)
{
    EnterCriticalSection(&m_lock);
    StringAssign(&m_text, text);
    m_textStale = 1;
    LeaveCriticalSection(&m_lock);
}

void CProgressControl::SetStatus(const wchar_t* text)
{
    EnterCriticalSection(&m_lock);
    StringAssign(&m_status, text);
    m_statusStale = 1;
    LeaveCriticalSection(&m_lock);
}

bool CProgressHandler::HandleButtonBody(int button, int* result)
{
    *result = 0;
    if (!Progress()->m_cancellable || (button != 1 && button != 11))
        return false;
    Progress()->m_cancelled = 1;
    return true;
}

int CProgressHandler::GetButtonHintBody(int kind)
{
    return kind == 1 && Progress()->m_cancellable && !Progress()->m_cancelled ? 0x42 : 0;
}

// -- putting them up

namespace {

}  // namespace

extern "C" HRESULT XS_STDCALL RegisterMessageControl() XS_REPLACE(0001c187);
extern "C" HRESULT XS_STDCALL RegisterProgressControl() XS_REPLACE(0001c45c);

extern "C" HRESULT XS_STDCALL RegisterMessageControl()
{
    return RegisterControl(0x6C, &CModalMessageControl::Create);
}

extern "C" HRESULT XS_STDCALL RegisterProgressControl()
{
    return RegisterControl(0x6D, &CProgressControl::Create);
}

bool XS_THISCALL AskConfirm(CMenuSystem* system, const void* description, const wchar_t* text,
                            void* context, int okResult, PopupCallback callback)
{
    CCommonControl* created = nullptr;
    if (FAILED(CreateControl(g_controlContext, description, &created)))
        return false;
    CModalMessageControl* box = ControlAs<CModalMessageControl>(created, TypeModalMessage);
    if (!box) {
        if (created)
            created->Destroy(1);
        return false;
    }
    box->SetHeading(text);
    box->SelectEntry(okResult);
    return system->ShowPopup(box->Handler(), context, callback, true);
}

bool ShowMessage(CMenuSystem* system, const void* description, DWORD stringId, int context,
                 int okResult, int callback, ...)
{
    wchar_t text[0x830];
    va_list args;
    va_start(args, callback);
    FormatWide(text, 0x830, LocalisedString(stringId), args);
    va_end(args);
    text[0x82F] = 0;
    return AskConfirm(system, description, text, reinterpret_cast<void*>(context), okResult,
                      reinterpret_cast<PopupCallback>(callback));
}

bool XS_THISCALL ShowProgress(CMenuSystem* system, const void* description, const wchar_t* title,
                              const wchar_t* a, const wchar_t* b, int flag, void* work,
                              void* workContext, void* doneContext, PopupCallback done)
{
    CCommonControl* created = nullptr;
    if (FAILED(CreateControl(g_controlContext, description, &created)))
        return false;
    CProgressControl* progress = ControlAs<CProgressControl>(created, TypeProgressControl);
    if (!progress) {
        if (created)
            created->Destroy(1);
        return false;
    }
    if (b)
        progress->SetText(b);
    if (a)
        progress->SetStatus(a);
    if (title)
        progress->SetTitle(title);
    system->ShowPopup(progress->Handler(), doneContext, done, true);
    return progress->Start(reinterpret_cast<CProgressControl::Work>(work), workContext, flag != 0);
}

// CValueItem, the base of every setting, and the list of them all.
#include "strings.h"
#include "settings.h"

// Every setting that has registered itself.
extern "C" struct {
    CValueItem** begin;
    CValueItem** end;
} g_allSettings XS_ORIGINAL(001c54a0);
extern "C" char g_allSettingsVector[] XS_ORIGINAL(001c549c);
extern "C" void* const ValueItem_baseTable[] XS_ORIGINAL(0007b808);

// What a listener answers to.
class CValueListenerSlots {
public:
    virtual void TitleChanged(CValueItem* item);  // 0
    virtual void ValueChanged(CValueItem* item);  // 1
    virtual void StateChanged(CValueItem* item);  // 2
};

static CValueListenerSlots* Listener(void* listener)
{
    return static_cast<CValueListenerSlots*>(listener);
}

CValueItem* CValueItem::Construct()
{
    *reinterpret_cast<void* const**>(this) = ValueItem_baseTable;
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    return this;
}

void CValueItem::Register(DWORD id, DWORD title, DWORD caption, DWORD help)
{
    m_id = id;
    m_titleId = title;
    m_captionId = caption;
    m_helpId = help;
    CValueItem* self = this;
    AppendSetting(g_allSettingsVector, reinterpret_cast<void**>(&self));
}

CValueItem* XS_STDCALL FindSetting(void* id)
{
    for (CValueItem** item = g_allSettings.begin; item != g_allSettings.end; item++) {
        if (reinterpret_cast<void*>((*item)->m_id) == id)
            return *item;
    }
    return nullptr;
}

const wchar_t* CValueItem::TitleBody() { return LocalisedString(m_titleId); }
const wchar_t* CValueItem::CaptionBody() { return LocalisedString(m_captionId); }

void CValueItem::ShowHelpBody()
{
    CMenuSystem* system = g_menuSystem;
    system->SetHelpText(LocalisedString(m_helpId), 0, 0xffccccb0);
}

bool CValueItem::CheckTextBody(const wchar_t*, int) { return true; }
bool CValueItem::ResetBody() { return true; }

bool CValueItem::AddListener(void* listener)
{
    for (void** entry = m_begin; entry != m_end; entry++) {
        if (*entry == listener)
            return false;
    }
    AppendListener(&m_allocator, &listener);
    return true;
}

bool CValueItem::RemoveListener(void* listener)
{
    for (void** entry = m_begin; entry != m_end; entry++) {
        if (*entry == listener) {
            void** result;
            EraseListener(&m_allocator, &result, entry);
            return true;
        }
    }
    return false;
}

void CValueItem::SetTitle(DWORD title)
{
    m_titleId = title;
    for (void** entry = m_begin; entry != m_end; entry++)
        Listener(*entry)->TitleChanged(this);
}

void CValueItem::NotifyChanged()
{
    for (void** entry = m_begin; entry != m_end; entry++)
        Listener(*entry)->ValueChanged(this);
}

void CValueItem::NotifyState()
{
    for (void** entry = m_begin; entry != m_end; entry++)
        Listener(*entry)->StateChanged(this);
}

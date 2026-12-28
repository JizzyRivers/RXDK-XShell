// CProgramItem: one entry of the program list. It shows child controls
// identified by number: 0x3E9 name, 0x3EA date, 0x3EB title icon, 0x3EC save
// icon, 0x3ED and 0x3EE for the special entry.
#include <stdio.h>
#include <string.h>

#include <xtl.h>
#include <d3dx8.h>

#include "popups.h"
#include "program_list.h"

static CProgramItem* Owner(CProgramItemEntry* entry)
{
    return reinterpret_cast<CProgramItem*>(reinterpret_cast<char*>(entry) -
                                           offsetof(CProgramItem, m_item));
}

CProgramItem* CProgramItem::Construct()
{
    CCompositeControl::Construct();
    m_item.m_other = nullptr;
    m_item.m_title = nullptr;
    m_item.m_isTitle = false;
    m_item.m_special1 = false;
    m_item.m_special2 = false;
    *reinterpret_cast<void* const**>(this) = CProgramItem_vtable;
    *reinterpret_cast<void* const**>(&m_item) = CProgramItemEntry_vtable;
    return this;
}

void* CProgramItem::DeletingDestructor(unsigned flags)
{
    CCompositeControl::Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT XS_STDCALL CProgramItem::Create(void* context, const ControlDescription* description,
                                        CProgramItem** created)
{
    *created = nullptr;
    if (reinterpret_cast<DWORD>(description->childrenB) != 8 || description->params.subId != 0)
        return E_INVALIDARG;

    void* memory = xs_new(sizeof(CProgramItem));
    if (!memory)
        return E_OUTOFMEMORY;
    CProgramItem* item = static_cast<CProgramItem*>(memory)->Construct();

    HRESULT hr = item->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = item->CreateChildren(context, description->childrenA, description->childrenB);
    if (FAILED(hr))
        item->Destroy(1);
    else
        *created = item;
    return hr;
}

void CProgramItem::SetVisibleUnlessTitle(bool visible)
{
    if (!m_item.m_isTitle)
        SetVisible(visible);
}

bool CProgramItem::CanDelete() const
{
    if (!m_item.m_isTitle)
        return false;
    if (m_item.m_title)
        return !m_item.m_title->cannotDelete;
    if (m_item.m_other)
        return !m_item.m_other->cannotDelete;
    return false;
}

void CProgramItem::Hide()
{
    if (!CanDelete())
        return;
    SetVisible(false);
    m_item.m_title->written[1] = 0;
    m_item.m_title->written[0] = 0;
}

void CProgramItem::SetSize(DWORD low, DWORD high)
{
    if (CTextControl* text = ControlAs<CTextControl>(FindChild(0x3EA, 1), TypeText)) {
        wchar_t size[0x28];
        FormatSize(low, high, size, 0x28);
        text->SetText(size, 0);
    }
}

void CProgramItem::SetSelectedIcon(bool selected)
{
    if (m_item.m_isTitle)
        return;
    void* image = ControlAs<CCommonControl>(FindChild(0x3EC, 5), TypeImage);
    if (!image)
        return;
    if (selected) {
        if (g_saveIconSelected)
            SetImage(image, g_saveIconSelected, g_saveIconSelectedWidth,
                     g_saveIconSelectedHeight, 0, 0, 0);
    } else if (g_saveIcon) {
        SetImage(image, g_saveIcon, g_saveIconWidth, g_saveIconHeight, 0, 0, 0);
    }
}

// Large entries have an icon and a date; small ones only a name.
void CProgramItem::Layout(bool large)
{
    const LONG indent = large ? 0x45 : 0;
    LONG width = large ? 0x15E : 0x1A9;

    if (m_item.m_special1) {
        if (CTextControl* text = ControlAs<CTextControl>(FindChild(0x3ED, 1), TypeText)) {
            text->Move(indent + 6, text->m_y, true);
            text->SetWidth(width);
        }
        if (CCommonControl* extra = ControlAs<CCommonControl>(FindChild(0x3EE, 3), TypeExtra))
            extra->SetVisible(large);
        SetHeight(large ? 0x38 : 0x1B);
        return;
    }

    LONG x;
    if (m_item.m_title) {
        x = indent + 6;
        if (CCommonControl* date = ControlAs<CCommonControl>(FindChild(0x3EA, 1), TypeText))
            date->SetVisible(large);
        if (CCommonControl* icon = ControlAs<CCommonControl>(FindChild(0x3EB, 5), TypeImage))
            icon->SetVisible(large);
        SetHeight(large ? 0x38 : 0x1B);
    } else {
        x = indent + 0x27;
        width -= 0x21;
        if (CCommonControl* icon = ControlAs<CCommonControl>(FindChild(0x3EC, 5), TypeImage))
            icon->Move(indent + 6, icon->m_y, true);
    }

    if (CTextControl* name = ControlAs<CTextControl>(FindChild(0x3E9, 1), TypeText)) {
        name->Move(x, name->m_y, true);
        name->SetWidth(width);
    }
}

HRESULT CProgramItem::SetOther(OtherInfo* other)
{
    m_item.m_other = other;
    if (CTextControl* text = ControlAs<CTextControl>(FindChild(0x3E9, 1), TypeText))
        text->SetText(other->name, 0);
    if (g_saveIcon) {
        if (void* image = ControlAs<CCommonControl>(FindChild(0x3EC, 5), TypeImage))
            SetImage(image, g_saveIcon, g_saveIconWidth, g_saveIconHeight, 0, 0, 0);
    }
    Layout(!g_compactList);
    return S_OK;
}

HRESULT CProgramItem::SetTitle(TitleInfo* title)
{
    m_item.m_title = title;
    m_item.m_isTitle = true;
    if (CTextControl* text = ControlAs<CTextControl>(FindChild(0x3E9, 1), TypeText))
        text->SetText(title->name, 0);
    if (void* image = ControlAs<CCommonControl>(FindChild(0x3EB, 5), TypeImage)) {
        SetImage(image, title->icon, 0x80, 0x80, reinterpret_cast<DWORD>(g_titleIconFrame),
                 g_titleIconFrameWidth, g_titleIconFrameHeight);
    }
    SetSize(title->totalSize[0], title->totalSize[1]);
    Layout(!g_compactList);
    return S_OK;
}

void CProgramItemEntry::SetScreenBody(CMenuScreen*) {}

bool CProgramItemEntry::HandleButtonBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    const XboxString* directory;
    const XboxString* file;
    if (m_title) {
        directory = &m_title->directory;
        file = &m_title->file;
    } else if (m_other) {
        directory = &m_other->directory;
        file = &m_other->file;
    } else {
        return false;
    }
    PlaySelectSound(g_sounds);
    LaunchTitle(directory->c_str(), file->c_str(), 1);
    return false;
}

int CProgramItemEntry::GetButtonHintBody(int kind)
{
    if (kind == 0)
        return 0x3D;
    if (kind == 5 && Owner(this)->CanDelete())
        return 0x3E;
    return 0;
}

// The help line shows where the entry is, with drive names as players know them.
void CProgramItemEntry::HighlightedBody()
{
    const DWORD colour = 0xFFCCCCB0;
    if (m_special1) {
        g_menuSystem->SetHelpText(LocalisedString(0x1E), 0, colour);
        return;
    }
    if (m_special2) {
        g_menuSystem->SetHelpText(LocalisedString(0x20), 0, colour);
        return;
    }

    const XboxString* directory = m_title ? &m_title->directory
                                  : m_other ? &m_other->directory
                                            : nullptr;
    const XboxString* file = m_title ? &m_title->file : m_other ? &m_other->file : nullptr;
    if (!directory) {
        g_menuSystem->SetHelpTextNarrow("", 1, colour);
        return;
    }

    const size_t directoryLength = strlen(directory->c_str());
    const size_t fileLength = strlen(file->c_str());
    char* path = static_cast<char*>(malloc(directoryLength + fileLength + 8));
    if (!path)
        return;
    // Two bytes are left in front for "a:" to become "dvd:".
    char* text = path + 2;
    memcpy(text, directory->c_str(), directoryLength);
    text[directoryLength] = '\\';
    memcpy(text + directoryLength + 1, file->c_str(), fileLength + 1);

    if (strncmp(text, "c:\\devkit", 9) == 0) {
        text += 9 - 3;
        memcpy(text, "xe:", 3);
    } else if (strncmp(text, "a:\\", 3) == 0) {
        text -= 2;
        memcpy(text, "dvd:", 4);
    }
    g_menuSystem->SetHelpTextNarrow(text, 1, colour);
    free(path);
}

// The icons the program list draws, and what D3DX said about each.
extern "C" IDirect3DDevice8* g_iconDevice XS_ORIGINAL(001c5798);
extern "C" D3DXIMAGE_INFO g_iconInfo0 XS_ORIGINAL(001c540c);
extern "C" D3DXIMAGE_INFO g_iconInfo1 XS_ORIGINAL(001c53f8);
extern "C" D3DXIMAGE_INFO g_iconInfo2 XS_ORIGINAL(001c53e4);
extern "C" IDirect3DTexture8* g_icon0 XS_ORIGINAL(001c5420);
extern "C" IDirect3DTexture8* g_icon1 XS_ORIGINAL(001c5424);
extern "C" IDirect3DTexture8* g_icon2 XS_ORIGINAL(001c5428);

static HRESULT LoadIcon(DWORD nameId, D3DXIMAGE_INFO* info, IDirect3DTexture8** texture)
{
    char path[0x105];
    _snprintf(path, sizeof(path) - 1, "%ls", LocalisedString(nameId));
    path[sizeof(path) - 1] = 0;
    return D3DXCreateTextureFromFileExA(
        g_iconDevice, path, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0, D3DFMT_A8R8G8B8,
        static_cast<D3DPOOL>(0), D3DX_FILTER_NONE, D3DX_FILTER_NONE, 0, info, nullptr, texture);
}

// The program list's entry is a control type of its own, 0x65.
extern "C" HRESULT RegisterTextures() XS_REPLACE(00020bb7);
extern "C" HRESULT RegisterTextures()
{
    if (FAILED(RegisterControl(0x65, CProgramItem::Create)))
        return E_FAIL;
    if (FAILED(LoadIcon(0x2F, &g_iconInfo0, &g_icon0)))
        g_icon0 = nullptr;
    if (FAILED(LoadIcon(0x30, &g_iconInfo1, &g_icon1)))
        g_icon1 = nullptr;
    // As the console did: a failure here forgets the second icon, not this one.
    if (FAILED(LoadIcon(0x32, &g_iconInfo2, &g_icon2)))
        g_icon1 = nullptr;
    return S_OK;
}

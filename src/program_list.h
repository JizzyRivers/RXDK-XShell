// XShell's program list: the launch menu and its entries, written from the
// console's binary. Names are descriptions, not Microsoft's.
#pragma once

#include <string.h>

#include "dialogs.h"

// The C++ library strings in the original objects. Text shorter than the
// inline buffer is held in it.
struct XboxString {
    DWORD allocator;
    union {
        char inlined[16];
        char* pointer;
    };
    DWORD size;
    DWORD capacity;

    const char* c_str() const { return capacity < 16 ? inlined : pointer; }

    void Init()
    {
        size = 0;
        capacity = 15;
        inlined[0] = 0;
    }
    void Free()
    {
        if (capacity >= 16)
            xs_delete(pointer);
        Init();
    }
    void Assign(const char* text, size_t length)
    {
        if (length > capacity) {
            char* grown = static_cast<char*>(xs_new(length + 1));
            if (!grown)
                return;
            Free();
            pointer = grown;
            capacity = length;
        }
        char* to = capacity < 16 ? inlined : pointer;
        memmove(to, text, length);
        to[length] = 0;
        size = length;
    }
    void Assign(const char* text) { Assign(text, strlen(text)); }
};

// The C++ library's list in the original objects: a ring through a head node.
template <class T>
struct XsList {
    struct Node {
        Node* next;
        Node* previous;
        T value;
    };

    DWORD allocator;
    Node* head;
    DWORD size;

    void Init()
    {
        head = static_cast<Node*>(xs_new(sizeof(Node)));
        head->next = head->previous = head;
        size = 0;
    }
    Node* Begin() const { return head->next; }
    void InsertBefore(Node* at, const T& value)
    {
        Node* node = static_cast<Node*>(xs_new(sizeof(Node)));
        if (!node)
            return;
        node->next = at;
        node->previous = at->previous;
        node->value = value;
        at->previous->next = node;
        at->previous = node;
        ++size;
    }
    void PushBack(const T& value) { InsertBefore(head, value); }
    // Returns the node that followed.
    Node* Erase(Node* node)
    {
        Node* next = node->next;
        node->previous->next = next;
        next->previous = node->previous;
        xs_delete(node);
        --size;
        return next;
    }
    void Free()
    {
        while (head->next != head)
            Erase(head->next);
        xs_delete(head);
        head = nullptr;
    }
};

class CProgramItem;
struct OtherInfo;

// An executable that has its own entry and name: a game's default.xbe, or the
// first one found in its directory.
struct TitleInfo {
    XboxString directory;    // 00
    XboxString file;         // 1c
    DWORD written[2];        // 38  last write time; cleared once deleted
    DWORD totalSize[2];      // 40  of everything under the directory
    DWORD fileCount;         // 48
    XsList<OtherInfo*> others;  // 4c  its other executables
    wchar_t name[0x28];      // 58
    DWORD titleId;           // a8
    void* icon;              // ac
    CProgramItem* item;      // b0
    bool parity;             // b4  matches the scanner's when still on disk
    bool isNew;              // b5  not yet in the list control
    bool cannotDelete;       // b6
    bool sizeChanged;        // b7
};

// Any other executable.
struct OtherInfo {
    XboxString directory;    // 00
    XboxString file;         // 1c
    DWORD written[2];        // 38
    wchar_t name[0x28];      // 40
    DWORD titleId;           // 90
    CProgramItem* item;      // 94
    bool parity;             // 98
    bool isNew;              // 99
    bool cannotDelete;       // 9a
};

class CProgramItemEntry : public CMenuItem {
public:
    void SetScreenBody(CMenuScreen* screen) XS_REPLACE(00020756);
    bool HandleButtonBody(int button) XS_REPLACE(0002141f);
    int GetButtonHintBody(int kind) XS_REPLACE(000205bc);
    void HighlightedBody() XS_REPLACE(000218a9);

    OtherInfo* m_other;  // 04
    TitleInfo* m_title;  // 08
    bool m_isTitle;      // 0c
    bool m_special1;     // 0d  has its own layout and help string 0x1E
    bool m_special2;     // 0e  help string 0x20
};

class CProgramItem : public CCompositeControl {
public:
    CProgramItem* Construct() XS_REPLACE(00020719);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00020b8f);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CProgramItem** created) XS_REPLACE(00020759);

    void SetVisibleUnlessTitle(bool visible) XS_REPLACE(0002053f);
    bool CanDelete() const XS_REPLACE(00020550);
    void Hide() XS_REPLACE(0002058e);
    // Deletes the title's files: 0 done, 1 something was left, 2 cancelled.
    int DeleteFiles(void* progress) XS_REPLACE(000214f2);
    void SetSize(DWORD low, DWORD high) XS_REPLACE(000204d8);
    void SetSelectedIcon(bool selected) XS_REPLACE(000205ee);
    void Layout(bool large) XS_REPLACE(000207fa);
    HRESULT SetOther(OtherInfo* other) XS_REPLACE(00020d44);
    HRESULT SetTitle(TitleInfo* title) XS_REPLACE(00020e0e);

    CProgramItemEntry m_item;  // 64
};

// What one directory held, while it is being scanned.
struct ScanDirectory {
    DWORD executables;              // 00
    XboxString path;                // 04
    XsList<OtherInfo*> others;      // 20
    XsList<XboxString> subdirs;     // 2c
    OtherInfo* defaultXbe;          // 38
    ULONGLONG totalSize;            // 40
    DWORD fileCount;                // 48
};

// Finds titles on a thread of its own. The list control takes them from it a few
// at a time.
class CTitleScanner {
public:
    CTitleScanner* Construct() XS_REPLACE(00016e63);
    void Start(DWORD interval) XS_REPLACE(00029601);
    void Stop() XS_REPLACE(000272ff);
    void Lock() XS_REPLACE(00027342);
    void Unlock() XS_REPLACE(00027353);
    // Brings the list control up to date; true if it changed.
    bool Fill(CCompositeControl* list, DWORD sortOrder) XS_REPLACE(000282bb);

    XsList<TitleInfo*> m_titles;      // 00
    XsList<OtherInfo*> m_others;      // 0c  executables that belong to no title
    XsList<TitleInfo*>::Node* m_nextTitle;  // 18
    XsList<OtherInfo*>::Node* m_nextOther;  // 1c
    CCommonControl* m_previous;       // 20  the entry placed last
    DWORD m_scanning;                 // 24
    DWORD m_stop;                     // 28
    HANDLE m_wake;                    // 2c
    HANDLE m_thread;                  // 30
    DWORD m_scannedAt;                // 34
    DWORD m_interval;                 // 38
    bool m_first;                     // 3c
    DWORD m_depth;                    // 40
    bool m_inSubdirectory;            // 44  never set in the original
    bool m_tools;                     // 45  scanning c:\devkit\tools
    bool m_diskParity;                // 46
    bool m_discParity;                // 47
    bool m_onDisc;                    // 48
    char m_path[0x107];               // 49  search pattern, ends in "*"
    CRITICAL_SECTION m_lock;          // 150
    DWORD m_trayCount;                // 16c
    DWORD m_accessCount;              // 170

private:
    static DWORD WINAPI Thread(void* scanner);
    void Pass();
    bool DiscChanged();
    void Scan();
    void CollectNested(TitleInfo* title);
    OtherInfo* Found(const WIN32_FIND_DATAA& found);
    void AddTitle(ScanDirectory* directory);
    void AddOther(XsList<OtherInfo*>& list, OtherInfo* info);
    void AddDashboard();
    void Descend(size_t length, const char* name);
    void Ascend(size_t length);
    bool Parity() const { return m_onDisc ? m_discParity : m_diskParity; }
    bool StillThere(const XboxString& directory, bool parity) const;
    bool AddNext(CCompositeControl* list, DWORD sortOrder);
};

static_assert(sizeof(CTitleScanner) == 0x174);

class CLaunchMenu : public CStdMenuScreen {
public:
    CLaunchMenu* Construct() XS_REPLACE(00016884);
    void Destruct() XS_REPLACE(000168bc);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00016b46);
    HRESULT InitBody(void* context, const ControlDescription* description) XS_REPLACE(00016f14);
    bool HandleButtonBody(int button) XS_REPLACE(00016fe7);
    int GetButtonHintBody(int kind) XS_REPLACE(00016656);
    void HandleInputBody(void* a, DWORD b) XS_REPLACE(000165e0);
    void OnEnterBody() XS_REPLACE(00016aa5);
    int Slot15Body() XS_REPLACE(000168ac);

    void ShowSortTitle() XS_REPLACE(000165b8);
    void StopScanning() XS_REPLACE(00016647);
    void ApplySortOrder() XS_REPLACE(00016681);
    void LayoutList() XS_REPLACE(000168c9);
    bool DeleteCurrent() XS_REPLACE(00016d40);

    // Deleting a title: confirm, then work on a thread, then report.
    void Confirmed(int result) XS_REPLACE(00016c55);
    int DeleteWork(void* progress) XS_REPLACE(00016713);
    void Deleted(int result) XS_REPLACE(00016a16);
    static void XS_STDCALL ConfirmedCallback(int result, void* menu) XS_REPLACE(00016cf4);
    static int XS_STDCALL DeleteWorkCallback(void* progress, void* menu) XS_REPLACE(00016a02);
    static void XS_STDCALL DeletedCallback(int result, void* menu) XS_REPLACE(00016b69);

    CTitleScanner* m_scanner;  // 14
    bool m_sortOrder;          // 18
    CMenuItem* m_tools;        // 1c  what the X button opens
    bool m_stopped;            // 20
};

static_assert(sizeof(TitleInfo) == 0xb8);
static_assert(offsetof(TitleInfo, name) == 0x58);
static_assert(offsetof(TitleInfo, icon) == 0xac);
static_assert(offsetof(OtherInfo, cannotDelete) == 0x9a);
static_assert(sizeof(ScanDirectory) == 0x50);
static_assert(sizeof(CProgramItem) == 0x74);
static_assert(offsetof(CTitleScanner, m_path) == 0x49);
static_assert(offsetof(CTitleScanner, m_lock) == 0x150);
static_assert(sizeof(CLaunchMenu) == 0x24);

extern "C" BYTE g_sortSetting XS_ORIGINAL(001c52b9);
extern "C" BYTE g_compactList XS_ORIGINAL(001c52ba);

// Device textures made at start-up: the save icon, plain and highlighted.
extern "C" void* g_saveIcon XS_ORIGINAL(001c5420);
extern "C" DWORD g_saveIconWidth XS_ORIGINAL(001c540c);
extern "C" DWORD g_saveIconHeight XS_ORIGINAL(001c5410);
extern "C" void* g_saveIconSelected XS_ORIGINAL(001c5424);
extern "C" DWORD g_saveIconSelectedWidth XS_ORIGINAL(001c53f8);
extern "C" DWORD g_saveIconSelectedHeight XS_ORIGINAL(001c53fc);
extern "C" void* g_titleIconFrame XS_ORIGINAL(001c5428);
extern "C" DWORD g_titleIconFrameWidth XS_ORIGINAL(001c53e4);
extern "C" DWORD g_titleIconFrameHeight XS_ORIGINAL(001c53e8);

// Hands a texture image what to show; in images.cpp.
void SetImage(void* image, void* texture, DWORD width, DWORD height, DWORD second,
              DWORD secondWidth, DWORD secondHeight);
extern "C" void XS_STDCALL FormatSize(DWORD low, DWORD high, wchar_t* out,
                                      DWORD count) XS_REPLACE(0002accd);

extern "C" void XS_THISCALL SetScrollPosition(void* bar, int a, int b, int c,
                                             int d) XS_REPLACE(000a3ec0);
void ListRefresh(CCompositeControl* list);  // in list.cpp
extern "C" void XS_THISCALL PlaySortSound(void* sounds) XS_REPLACE(00021cab);

extern "C" char g_toolsDescription[] XS_ORIGINAL(001b6348);
extern "C" void* const CLaunchMenu_vtable[] XS_ORIGINAL(0007bb24);
extern "C" void* const CProgramItem_vtable[] XS_ORIGINAL(0007c5e4);
extern "C" void* const CProgramItemEntry_vtable[] XS_ORIGINAL(0007c5cc);

extern "C" char TypeProgramItem[] XS_ORIGINAL(001bc4ec);
extern "C" char TypeText[] XS_ORIGINAL(001a76e0);
extern "C" char TypeImage[] XS_ORIGINAL(001bcb24);
extern "C" char TypeExtra[] XS_ORIGINAL(001bcb50);
extern "C" char TypeScrollBar[] XS_ORIGINAL(001bc52c);

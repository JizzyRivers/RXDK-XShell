// CStorage: a drive the launcher works on, written from the console's binary.
// The hard disk and each memory unit derive from it.
//
// The objects keep the console's virtual tables, so the methods are declared
// here in slot order and never defined: each has a body of the same name with
// "Body" or a plain name beside it, which delink.py puts into the slot.
#pragma once

#include <xtl.h>

#include "save_list.h"
#include "xshell_original.h"

class CStorage {
public:
    // Asked between files. Non-zero stops the work.
    typedef int(XS_STDCALL* CancelCheck)(void* context);

    virtual void Destroy(int flags);                                  // 00
    virtual HRESULT Resize(const char* path, LONGLONG change);        // 04
    virtual HRESULT CopyImages(const char* directory, BOOL title, BOOL save);  // 08
    virtual HRESULT WriteTitleMeta(const char* directory, const wchar_t* title,
                                   const wchar_t* language, const wchar_t* skip,
                                   BOOL tagged);                       // 0c
    virtual HRESULT CreateTitle(char drive, const char* folder, const wchar_t* title,
                                BOOL tagged);                          // 10
    virtual HRESULT CreateSave(const wchar_t* name, char* path, UINT pathSize,
                               const SYSTEMTIME* time, const char* image,
                               BOOL noCopy);                           // 14
    virtual HRESULT CreateEmpty(const char* path);                    // 18
    virtual HRESULT CreateSized(const char* path, LONGLONG size);     // 1c
    virtual void CopyTree(const char* from, const char* to);          // 20
    virtual BOOL ClearStart(void* device);                            // 24
    virtual BOOL DeleteTree(const char* directory);                   // 28
    virtual BOOL DeleteDrive(char letter);                            // 2c
    virtual DWORD FileSize(const char* path);                         // 30
    virtual DWORD FreeBlocks();                                       // 34
    virtual DWORD TotalBlocks();                                      // 38
    virtual char Drive();                                             // 3c
    virtual void SetDrive(char letter);                               // 40
    virtual BOOL Exists(const char* path);                            // 44
    virtual void Fill(const char* directory, DWORD blocks);           // 48
    virtual HRESULT FragmentStart();                                  // 4c
    virtual HRESULT FragmentFolder(const char* directory);            // 50
    virtual HRESULT FragmentFiles(const char* directory);             // 54
    virtual HRESULT FragmentFile(const char* directory, const char* name);  // 58
    virtual DWORD Map(char letter, const char* device);               // 5c
    virtual DWORD Unmap(char letter);                                 // 60
    virtual HRESULT CopyName(wchar_t* name, int size);                // 64
    virtual const wchar_t* Label();                                   // 68
    virtual void ReadSaves();                                         // 6c
    virtual HRESULT UnmountTitle();                                   // 70
    virtual HRESULT MountTitleId(DWORD titleId);                      // 74
    virtual HRESULT MountTitleWide(const wchar_t* titleId);           // 78
    virtual HRESULT MountTitle(const char* titleId);                  // 7c
    virtual void SetCancelled(int cancelled);                         // 80
    virtual int Cancelled();                                          // 84
    virtual void SetCancelCheck(CancelCheck check, void* context);    // 88

    void* DeletingDestructor(unsigned flags) XS_REPLACE(0009db54);
    void Destruct() XS_REPLACE(0009c7a9);
    HRESULT CopyImagesBody(const char* directory, BOOL title, BOOL save) XS_REPLACE(0009cb51);
    HRESULT WriteTitleMetaBody(const char* directory, const wchar_t* title,
                               const wchar_t* language, const wchar_t* skip,
                               BOOL tagged) XS_REPLACE(0009c811);
    HRESULT CreateTitleBody(char drive, const char* folder, const wchar_t* title,
                            BOOL tagged) XS_REPLACE(0009cabe);
    HRESULT CreateSaveBody(const wchar_t* name, char* path, UINT pathSize,
                           const SYSTEMTIME* time, const char* image,
                           BOOL noCopy) XS_REPLACE(0009cc1a);
    void CopyTreeBody(const char* from, const char* to) XS_REPLACE(0009d0ce);
    BOOL ClearStartBody(void* device) XS_REPLACE(0009cd6d);
    BOOL DeleteDriveBody(char letter) XS_REPLACE(0009c7cd);
    char DriveBody() XS_REPLACE(0001208e);
    void SetDriveBody(char letter) XS_REPLACE(0009c0ed);
    HRESULT CopyNameBody(wchar_t* name, int size) XS_REPLACE(0009d8a5);
    const wchar_t* LabelBody() XS_REPLACE(00018240);
    void ReadSavesBody() XS_REPLACE(0009d8e7);
    HRESULT ResizeBody(const char* path, LONGLONG change) XS_REPLACE(0009cfca);
    HRESULT CreateEmptyBody(const char* path) XS_REPLACE(0009d6c8);
    HRESULT CreateSizedBody(const char* path, LONGLONG size) XS_REPLACE(0009cf6f);
    BOOL DeleteTreeBody(const char* directory) XS_REPLACE(0009d205);
    DWORD FileSizeBody(const char* path) XS_REPLACE(0009d623);
    DWORD FreeBlocksBody() XS_REPLACE(0009db70);
    DWORD TotalBlocksBody() XS_REPLACE(0009db87);
    BOOL ExistsBody(const char* path) XS_REPLACE(0009d669);
    void FillBody(const char* directory, DWORD blocks) XS_REPLACE(0009cdff);
    HRESULT FragmentStartBody() XS_REPLACE(0009d7ad);
    HRESULT FragmentFolderBody(const char* directory) XS_REPLACE(0009d2f9);
    HRESULT FragmentFilesBody(const char* directory) XS_REPLACE(0009dbf5);
    HRESULT FragmentFileBody(const char* directory, const char* name) XS_REPLACE(0009d453);
    DWORD MapBody(char letter, const char* device) XS_REPLACE(0009d706);
    DWORD UnmapBody(char letter) XS_REPLACE(0009d762);
    HRESULT UnmountTitleBody() XS_REPLACE(0009c560);
    HRESULT MountTitleBody(const char* titleId) XS_REPLACE(0009c3a6);
    void SetCancelledBody(int cancelled) XS_REPLACE(0009d927);
    int CancelledBody() XS_REPLACE(0009d948);
    void SetCancelCheckBody(CancelCheck check, void* context) XS_REPLACE(0009d973);

    HRESULT DiskSpace(DWORD* total, DWORD* free_) XS_REPLACE(0009d052);
    HRESULT RemoveSoundtracks() XS_REPLACE(0009c630);
    HRESULT RemoveNicknames() XS_REPLACE(0009c701);

    wchar_t* m_name;              // 04
    char m_letter;                // 08
    SaveList<SaveTitle> m_saves;  // 0c  the saved games, by title
    CRITICAL_SECTION m_lock;      // 28
    int m_cancelled;              // 44
    CancelCheck m_cancelCheck;    // 48
    void* m_cancelContext;        // 4c
};

static_assert(offsetof(CStorage, m_lock) == 0x28);
static_assert(offsetof(CStorage, m_cancelled) == 0x44);
static_assert(sizeof(CStorage) == 0x50);

// The console's hard disk object.
extern "C" BYTE g_hardDisk[] XS_ORIGINAL(001c5d28);
inline CStorage* HardDisk() { return reinterpret_cast<CStorage*>(g_hardDisk); }

// The hard disk: the object has the letter of its second mapping after it.
class CHardDisk : public CStorage {
public:
    void* DeletingDestructor(unsigned flags) XS_REPLACE(0009c75b);
    void Destruct() XS_REPLACE(0009c14b);
    HRESULT MountTitleIdBody(DWORD titleId) XS_REPLACE(0009c586);
    HRESULT MountTitleWideBody(const wchar_t* titleId) XS_REPLACE(0009c460);
    // As CStorage::CreateSaveBody, with U: standing for the drive.
    HRESULT CreateSaveBody(const wchar_t* name, char* path, UINT pathSize,
                           const SYSTEMTIME* time, const char* image,
                           BOOL noCopy) XS_REPLACE(0009c51a);

    char m_secondLetter;          // 50
};

// A memory unit in a controller. The console keeps eight of these, one for
// each port and slot.
class CMemoryUnit : public CStorage {
public:
    void* DeletingDestructor(unsigned flags) XS_REPLACE(0009e09e);
    void Destruct() XS_REPLACE(0009ddc1);
    HRESULT Unmount() XS_REPLACE(0009dde4);
    HRESULT ReadName() XS_REPLACE(0009de2b);
    HRESULT ReadNameAfterMount() XS_REPLACE(0009e03f);
    HRESULT SetName(const wchar_t* name) XS_REPLACE(0009de9c);
    DWORD TotalBlocksIfMounted() XS_REPLACE(0009df2d);
    DWORD FreeBlocksIfMounted() XS_REPLACE(0009df3b);
    HRESULT GetName(wchar_t* name, int size) XS_REPLACE(0009df49);
    HRESULT SetPosition(const wchar_t* kind, DWORD port, DWORD slot) XS_REPLACE(0009df73);
    int HasName() XS_REPLACE(0009e021);
    DWORD Index() XS_REPLACE(0009e035);
    HRESULT Erase() XS_REPLACE(0009e0ba);
    HRESULT Mount(int forTitle) XS_REPLACE(0009e1cd);
    HRESULT Remount() XS_REPLACE(0009e226);
    HRESULT MountAsTitle(const char* titleId) XS_REPLACE(0009e23b);
    HRESULT MountAsTitleWide(const wchar_t* titleId) XS_REPLACE(0009e285);
    HRESULT MountAsTitleId(DWORD titleId) XS_REPLACE(0009e2cf);
    HRESULT Format(int mountAfter) XS_REPLACE(0009e2f3);

    wchar_t* m_volumeName;  // 50
    int m_mounted;          // 54
    int m_formatted;        // 58
    DWORD m_port;           // 5c
    DWORD m_slot;           // 60
};

static_assert(offsetof(CMemoryUnit, m_volumeName) == 0x50);
static_assert(sizeof(CMemoryUnit) == 0x64);

const int kMemoryUnits = 8;
extern "C" BYTE g_memoryUnitData[] XS_ORIGINAL(001c5da0);
inline CMemoryUnit* MemoryUnits() { return reinterpret_cast<CMemoryUnit*>(g_memoryUnitData); }

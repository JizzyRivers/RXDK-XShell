// CMemoryUnit: mounting, naming and formatting memory units, written from the
// console's binary.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "menu.h"
#include "storage.h"

namespace {

const UINT kNameLength = 0x20;
const ULONG kEraseSize = 0x2000;
const ULONG kFsctlDismountVolume = 0x90020;
const ULONG kFsctlWriteVolumeName = 0x98120;
const ULONG kCaseInsensitive = 0x40;

struct KernelString {
    USHORT length;
    USHORT maximum;
    void* buffer;
};

struct KernelObject {
    HANDLE root;
    KernelString* name;
    ULONG attributes;
};

struct KernelStatus {
    LONG status;
    ULONG information;
};

// What the file system is told when a volume is named.
struct VolumeName {
    ULONG informationClass;
    ULONG length;
    void* name;
};

// The title id in this program's certificate, which a title mount goes by.
DWORD* TitleId() { return reinterpret_cast<DWORD*>(*reinterpret_cast<BYTE**>(0x10118) + 8); }

}  // namespace

extern "C" void(XS_STDCALL* KernelInitName)(KernelString*, const char*)
    __asm__("__imp__RtlInitAnsiString@8");
extern "C" LONG(XS_STDCALL* KernelOpenFile)(HANDLE*, ULONG, KernelObject*, KernelStatus*, ULONG,
                                            ULONG) __asm__("__imp__NtOpenFile@24");
extern "C" LONG(XS_STDCALL* KernelWriteFile)(HANDLE, HANDLE, void*, void*, KernelStatus*,
                                             const void*, ULONG, LARGE_INTEGER*)
    __asm__("__imp__NtWriteFile@32");
extern "C" LONG(XS_STDCALL* KernelFsControl)(HANDLE, HANDLE, void*, void*, KernelStatus*, ULONG,
                                             void*, ULONG, void*, ULONG)
    __asm__("__imp__NtFsControlFile@40");
extern "C" LONG(XS_STDCALL* KernelClose)(HANDLE) __asm__("__imp__NtClose@4");
extern "C" DWORD(XS_STDCALL* KernelError)(LONG) __asm__("__imp__RtlNtStatusToDosError@4");

// The console's convention; delink.py adapts these to RXDK's __cdecl copies.
extern "C" LONG __stdcall MemoryUnitDevice(DWORD port, DWORD slot,
                                         KernelString*) XS_ORIGINAL(001999fd);
extern "C" void __stdcall CloseMemoryUnitDevice(DWORD port, DWORD slot) XS_ORIGINAL(00199990);
extern "C" BOOL XS_STDCALL FormatVolume(KernelString*) XS_ORIGINAL(0008c097);
extern "C" DWORD XS_STDCALL MountRoot(DWORD port, DWORD slot, char* drive) XS_ORIGINAL(001a070e);
extern "C" HRESULT XS_THISCALL StorageSetLabel(CStorage*, const wchar_t*) XS_REPLACE(0009d84d);
// Keeps a copy of the label in the field after the table pointer.
extern "C" HRESULT XS_THISCALL StorageSetLabel(CStorage* storage, const wchar_t* label)
{
    if (!label)
        return E_INVALIDARG;
    wchar_t*& held = reinterpret_cast<wchar_t**>(storage)[1];
    xs_delete(held);
    held = static_cast<wchar_t*>(xs_new((wcslen(label) + 1) * sizeof(wchar_t)));
    if (!held)
        return E_FAIL;
    wcscpy(held, label);
    return S_OK;
}

// Writes the name of the volume on a drive. XAPI did this on the console and
// first asked whether it had mounted the drive. The units are mounted by
// RXDK's XAPI here, which the console's own flag does not know about, so the
// open below is left to fail instead.
extern "C" DWORD XS_STDCALL WriteVolumeName(char drive, const wchar_t* name)
    XS_REPLACE(000a1065);
extern "C" DWORD XS_STDCALL WriteVolumeName(char drive, const wchar_t* name)
{
    char path[8];
    sprintf(path, "\\??\\%c:", drive);
    KernelString device;
    KernelInitName(&device, path);

    KernelObject object = {nullptr, &device, kCaseInsensitive};
    KernelStatus status;
    HANDLE volume;
    LONG result = KernelOpenFile(&volume, 0x40100000, &object, &status, 7, 0x10);
    if (result >= 0) {
        wchar_t copy[kNameLength];
        lstrcpynW(copy, name, kNameLength);
        VolumeName request = {0x10, sizeof(copy), copy};
        result = KernelFsControl(volume, nullptr, nullptr, nullptr, &status,
                                 kFsctlWriteVolumeName, &request, sizeof(request), nullptr, 0);
        KernelClose(volume);
    }
    return KernelError(result);
}

HRESULT CMemoryUnit::Unmount()
{
    if (!m_mounted)
        return E_ABORT;
    if (XUnmountMU(m_port, m_slot))
        return E_FAIL;
    m_mounted = 0;
    m_formatted = 0;
    if (m_volumeName) {
        xs_delete(m_volumeName);
        m_volumeName = nullptr;
    }
    m_letter = 0;
    return S_OK;
}

HRESULT CMemoryUnit::ReadNameAfterMount()
{
    wchar_t name[kNameLength + 2] = {};
    if (XMUNameFromDriveLetter(m_letter, name, kNameLength) == ERROR_SUCCESS) {
        m_volumeName = static_cast<wchar_t*>(xs_new((wcslen(name) + 1) * sizeof(wchar_t)));
        if (!m_volumeName)
            return E_FAIL;
        wcscpy(m_volumeName, name);
    }
    return S_OK;
}

HRESULT CMemoryUnit::ReadName()
{
    if (m_volumeName) {
        xs_delete(m_volumeName);
        m_volumeName = nullptr;
    }
    return ReadNameAfterMount();
}

HRESULT CMemoryUnit::SetName(const wchar_t* name)
{
    if (!name || wcslen(name) >= kNameLength)
        return E_INVALIDARG;
    if (m_volumeName) {
        xs_delete(m_volumeName);
        m_volumeName = nullptr;
    }
    if (WriteVolumeName(Drive(), name))
        return E_FAIL;
    m_volumeName = static_cast<wchar_t*>(xs_new((wcslen(name) + 1) * sizeof(wchar_t)));
    if (!m_volumeName)
        return E_OUTOFMEMORY;
    wcscpy(m_volumeName, name);
    return S_OK;
}

DWORD CMemoryUnit::TotalBlocksIfMounted() { return m_mounted ? TotalBlocksBody() : 0; }

DWORD CMemoryUnit::FreeBlocksIfMounted() { return m_mounted ? FreeBlocksBody() : 0; }

HRESULT CMemoryUnit::GetName(wchar_t* name, int size)
{
    if (!name)
        return E_INVALIDARG;
    *name = 0;
    if (m_volumeName)
        lstrcpynW(name, m_volumeName, size);
    return S_OK;
}

// Labels the unit by its controller and slot, as in "Memory Unit 1A".
HRESULT CMemoryUnit::SetPosition(const wchar_t* kind, DWORD port, DWORD slot)
{
    if (!kind || port > 3 || slot > 1)
        return E_INVALIDARG;
    const size_t size = (wcslen(kind) + 4) * sizeof(wchar_t);
    wchar_t* label = static_cast<wchar_t*>(xs_new(size));
    if (label) {
        memset(label, 0, size);
        swprintf(label, size / sizeof(wchar_t), L"%ls %c%c", kind, static_cast<int>('1' + port),
                 slot ? 'B' : 'A');
        StorageSetLabel(this, label);
        xs_delete(label);
    }
    m_slot = slot;
    m_port = port;
    return S_OK;
}

int CMemoryUnit::HasName() { return m_volumeName && m_volumeName[0]; }

DWORD CMemoryUnit::Index() { return m_port * 2 + m_slot; }

// Writes over the start of the unit, leaving it unformatted.
HRESULT CMemoryUnit::Erase()
{
    wchar_t buffer[0x40];
    KernelString device = {0, sizeof(buffer) - 1, buffer};
    if (m_mounted && FAILED(Unmount()))
        return E_FAIL;
    if (MemoryUnitDevice(m_port, m_slot, &device) < 0)
        return E_FAIL;

    HRESULT result = E_FAIL;
    // The write must start on a page.
    BYTE* memory = static_cast<BYTE*>(LocalAlloc(LPTR, 0x3000));
    BYTE* block = reinterpret_cast<BYTE*>((reinterpret_cast<DWORD>(memory) & ~0xFFF) + 0x1000);
    memset(block, 0xFF, kEraseSize);

    KernelObject object = {nullptr, &device, kCaseInsensitive};
    KernelStatus status;
    HANDLE volume;
    if (KernelOpenFile(&volume, 0x10100000, &object, &status, 3, 0x18) >= 0) {
        LARGE_INTEGER offset = {};
        KernelWriteFile(volume, nullptr, nullptr, nullptr, &status, block, kEraseSize, &offset);
        KernelFsControl(volume, nullptr, nullptr, nullptr, &status, kFsctlDismountVolume, nullptr,
                        0, nullptr, 0);
        KernelClose(volume);
        LocalFree(memory);
        result = S_OK;
    }
    CloseMemoryUnitDevice(m_port, m_slot);
    return result;
}

HRESULT CMemoryUnit::Mount(int forTitle)
{
    if (m_mounted && FAILED(Unmount()))
        return E_FAIL;
    const DWORD error = forTitle ? XMountMUA(m_port, m_slot, &m_letter)
                                 : MountRoot(m_port, m_slot, &m_letter);
    if (error == ERROR_SUCCESS) {
        m_mounted = 1;
        m_formatted = 1;
        return ReadNameAfterMount();
    }
    if (error == ERROR_UNRECOGNIZED_VOLUME)
        m_formatted = 0;
    return E_FAIL;
}

HRESULT CMemoryUnit::Remount()
{
    Unmount();
    Mount(0);
    return S_OK;
}

HRESULT CMemoryUnit::MountAsTitle(const char* titleId)
{
    if (!titleId)
        return E_INVALIDARG;
    const DWORD own = *TitleId();
    *TitleId() = strtoul(titleId, nullptr, 16);
    const HRESULT result = Mount(1);
    *TitleId() = own;
    return result;
}

HRESULT CMemoryUnit::MountAsTitleWide(const wchar_t* titleId)
{
    if (!titleId)
        return E_INVALIDARG;
    const DWORD own = *TitleId();
    *TitleId() = wcstoul(titleId, nullptr, 16);
    const HRESULT result = Mount(1);
    *TitleId() = own;
    return result;
}

HRESULT CMemoryUnit::MountAsTitleId(DWORD titleId)
{
    const DWORD own = *TitleId();
    *TitleId() = titleId;
    const HRESULT result = Mount(1);
    *TitleId() = own;
    return result;
}

HRESULT CMemoryUnit::Format(int mountAfter)
{
    wchar_t buffer[0x20];
    KernelString device = {0, sizeof(buffer) - 1, buffer};
    if (m_mounted && FAILED(Unmount()))
        return E_FAIL;
    if (MemoryUnitDevice(m_port, m_slot, &device) < 0)
        return E_FAIL;
    const BOOL formatted = FormatVolume(&device);
    CloseMemoryUnitDevice(m_port, m_slot);
    if (!formatted)
        return E_FAIL;
    if (mountAfter)
        Mount(0);
    return S_OK;
}

// The utility partition record. Written from the console's binary.
#include "cache_partitions.h"

#include <string.h>

// The kernel's own, as src/memory_unit.cpp takes them.
struct DiskName {
    USHORT length, maximumLength;
    const char* buffer;
};
struct DiskObject {
    HANDLE root;
    DiskName* name;
    ULONG attributes;
};
struct DiskStatus {
    LONG status;
    ULONG_PTR information;
};

extern "C" LONG(XS_STDCALL* DiskOpen)(HANDLE*, ULONG, DiskObject*, DiskStatus*, ULONG,
                                      ULONG) __asm__("__imp__NtOpenFile@24");
extern "C" LONG(XS_STDCALL* DiskRead)(HANDLE, HANDLE, void*, void*, DiskStatus*, void*, ULONG,
                                      LARGE_INTEGER*) __asm__("__imp__NtReadFile@32");
extern "C" LONG(XS_STDCALL* DiskWrite)(HANDLE, HANDLE, void*, void*, DiskStatus*, const void*,
                                       ULONG, LARGE_INTEGER*) __asm__("__imp__NtWriteFile@32");
extern "C" LONG(XS_STDCALL* DiskClose)(HANDLE) __asm__("__imp__NtClose@4");
extern "C" DWORD* const g_partitionSlots __asm__("__imp__HalDiskCachePartitionCount");

namespace {

const LONGLONG kRecordOffset = 0x800;

struct Record {
    DWORD signature;        // 000
    DWORD version;          // 004
    CachePartition entries[kCachePartitions];
    BYTE unused[4];         // 1f4
    DWORD trailer;          // 1f8
    BYTE padding[4];        // 1fc
};

static_assert(sizeof(Record) == 0x200);

bool IsValid(const Record& record)
{
    return record.signature == 0x97315286 && record.trailer == 0xAA550000 &&
           record.version == 2;
}

DWORD EntryCount()
{
    DWORD count = *g_partitionSlots;
    return count > kCachePartitions ? kCachePartitions : count;
}

LONG OpenDisk(HANDLE* disk)
{
    static const char path[] = "\\Device\\Harddisk0\\partition0";
    DiskName name = {sizeof(path) - 1, sizeof(path), path};
    DiskObject attributes = {nullptr, &name, 0x40};
    DiskStatus status;
    return DiskOpen(disk, 0xC0100000, &attributes, &status,
                      FILE_SHARE_READ | FILE_SHARE_WRITE, 0x10);
}

}  // namespace

extern "C" LONG XS_STDCALL ReadCachePartitions(CachePartition* entries, DWORD size,
                                              DWORD* count)
{
    *count = 0;
    HANDLE disk;
    LONG result = OpenDisk(&disk);
    if (result < 0)
        return result;

    Record record;
    DiskStatus status;
    LARGE_INTEGER at;
    at.QuadPart = kRecordOffset;
    result = DiskRead(disk, nullptr, nullptr, nullptr, &status, &record, sizeof(record), &at);
    if (result >= 0) {
        if (!IsValid(record))
            memset(&record, 0, sizeof(record));
        for (DWORD i = 0; i < EntryCount(); ++i) {
            if (!record.entries[i].titleId)
                continue;
            if (entries && *count * sizeof(CachePartition) + sizeof(CachePartition) <= size)
                entries[*count] = record.entries[i];
            ++*count;
        }
    }
    DiskClose(disk);
    return result;
}

extern "C" LONG XS_STDCALL ForgetCachePartition(DWORD titleId)
{
    HANDLE disk;
    LONG result = OpenDisk(&disk);
    if (result < 0)
        return result;

    Record record;
    DiskStatus status;
    LARGE_INTEGER at;
    at.QuadPart = kRecordOffset;
    result = DiskRead(disk, nullptr, nullptr, nullptr, &status, &record, sizeof(record), &at);
    if (result >= 0 && IsValid(record)) {
        for (DWORD i = 0; i < EntryCount(); ++i) {
            if (record.entries[i].titleId == titleId) {
                record.entries[i].titleId = 0;
                record.entries[i].inUse = 0;
                break;
            }
        }
        DiskWrite(disk, nullptr, nullptr, nullptr, &status, &record, sizeof(record), &at);
    }
    return DiskClose(disk);
}

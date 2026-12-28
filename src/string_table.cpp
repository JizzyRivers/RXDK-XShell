// The launcher's strings, read for one language from xlaunch.strings. Written from the
// console's binary; names are descriptions.
#include <wchar.h>

#include <xtl.h>

#include "menu.h"

extern "C" void* XS_STDCALL LoadStrings(const char* path,
                                        const void* language) XS_REPLACE(000a1132);

namespace {

// Where one language's table is in the file.
struct Language {
    wchar_t name[40];
    DWORD offset;
    DWORD size;
};

const DWORD kLanguages = 10;  // as many as the header holds

struct Header {
    DWORD unknown;
    DWORD count;
    Language languages[kLanguages];
};

static_assert(sizeof(Header) == 0x378);

const DWORD kSmallestHeader = 0x60;  // one language
const DWORD kMemory = 0x24830000;    // XMemAlloc attributes

void* ReadTable(HANDLE file, const Language& language)
{
    if (SetFilePointer(file, language.offset, nullptr, FILE_BEGIN) != language.offset) {
        SetLastError(ERROR_BAD_LENGTH);
        return INVALID_HANDLE_VALUE;
    }
    void* table = XMemAlloc(language.size, kMemory);
    if (!table) {
        SetLastError(ERROR_OUTOFMEMORY);
        return INVALID_HANDLE_VALUE;
    }
    DWORD read;
    if (ReadFile(file, table, language.size, &read, nullptr) && read == language.size)
        return table;
    XMemFree(table, kMemory);
    return INVALID_HANDLE_VALUE;
}

}  // namespace

// INVALID_HANDLE_VALUE if the file has no table for the language.
extern "C" void* XS_STDCALL LoadStrings(const char* path, const void* language)
{
    HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                              0, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return INVALID_HANDLE_VALUE;
    void* table = INVALID_HANDLE_VALUE;
    Header header;
    DWORD read;
    if (ReadFile(file, &header, sizeof(header), &read, nullptr)) {
        if (read < kSmallestHeader) {
            SetLastError(ERROR_BAD_LENGTH);
        } else {
            for (DWORD i = 0; i < header.count && i < kLanguages; ++i) {
                if (!wcscmp(header.languages[i].name,
                            static_cast<const wchar_t*>(language))) {
                    table = ReadTable(file, header.languages[i]);
                    break;
                }
            }
        }
    }
    CloseHandle(file);
    return table;
}

// The table is a count, then pairs of id and offset in order of id.
extern "C" const wchar_t* XS_STDCALL LookupString(void* table, DWORD id)
{
    const DWORD* words = static_cast<const DWORD*>(table);
    DWORD low = 0;
    DWORD high = words[0];
    while (low != high) {
        const DWORD middle = (low + high) / 2;
        const DWORD found = words[1 + 2 * middle];
        if (id == found)
            return reinterpret_cast<const wchar_t*>(static_cast<const char*>(table) +
                                                    words[2 + 2 * middle]);
        if (id < found)
            high = middle;
        else
            low = middle + 1;
    }
    return nullptr;
}

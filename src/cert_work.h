// CCertTools: the work behind each certification command, written from the
// console's binary. CCertToolsMenuScreen calls it on a pop-up's thread.
#pragma once

#include <xtl.h>

#include "xshell_original.h"

class CCertTools {
public:
    static CCertTools* Get() XS_REPLACE(000128a9);

    // One method for each command of the screen.
    HRESULT RemoveSoundtracksAndNicknames() XS_REPLACE(00011031);
    HRESULT RemoveSoundtracks() XS_REPLACE(0001106d);
    HRESULT ConsumeSaveSlots(const char* name) XS_REPLACE(00011079);
    HRESULT ClearUtilityDrive(int choice) XS_REPLACE(00011150);
    HRESULT FillBlocks(DWORD blocks) XS_REPLACE(00011167);
    HRESULT CreateSoundtrack() XS_REPLACE(000111fe);
    HRESULT SetNickname() XS_REPLACE(00011238);
    HRESULT CreateSavedGame(char* titleId) XS_REPLACE(00011259);
    HRESULT FragmentFolders(void* progress) XS_REPLACE(000120b2);
    HRESULT NameMemoryUnits() XS_REPLACE(0001213a);
    HRESULT ListAllFiles() XS_REPLACE(0001216a);
    HRESULT FindReservedFolder(char* titleId, int* found, char* where) XS_REPLACE(00012332);
    HRESULT FindUserSignature(char* titleId, int* found, BYTE* user,
                              char* where) XS_REPLACE(000123af);
    HRESULT DeleteCertFiles(const char* directory) XS_REPLACE(000127e3);

private:
    static int XS_STDCALL Cancelled(void* popup) XS_REPLACE(000120a0);

    void ListFiles(const char* directory, const char* listing, int partition)
        XS_REPLACE(000115e6);
    static HRESULT XS_STDCALL DeleteBySuffix(const char* directory, const char* suffix)
        XS_REPLACE(0001182c);
    HRESULT SearchForReserved(const char* pattern, int* found, char* where) XS_REPLACE(00011c49);
    HRESULT SearchForSignature(const BYTE* users, DWORD count, const char* directory, int* found,
                               char* where, DWORD* user) XS_REPLACE(00011dcd);

    BOOL m_utilityMounted;
};

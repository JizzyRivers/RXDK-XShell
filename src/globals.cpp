// The launcher's global objects, made before main. The data stays where the console's
// binary has it; these are the initialisers the C runtime's table calls. Written from the
// console's binary.
//
// The console's also ask for the objects to be destroyed at exit. The launcher leaves only
// by starting another program, so nothing here does.
#include <string.h>

#include <xtl.h>

#include "config.h"
#include "program_list.h"
#include "sounds.h"
#include "storage.h"

extern "C" void* xs_new_array(size_t size) __asm__("??_U@YAPAXI@Z");

extern "C" CXboxConfig g_config XS_ORIGINAL(001c5908);
extern "C" CSoundBank g_soundBank XS_ORIGINAL(001c5d20);
extern "C" char g_programList[] XS_ORIGINAL(001c60c0);

extern "C" HRESULT XS_THISCALL StorageSetLabel(CStorage* storage, const wchar_t* label)
    XS_REPLACE(0009d84d);

extern "C" void* const CStorage_vtable[] XS_ORIGINAL(0007ead0);
extern "C" void* const CHardDisk_vtable[] XS_ORIGINAL(0007ea08);
extern "C" void* const CMemoryUnit_vtable[] XS_ORIGINAL(0007ed00);

namespace {

const char kTitleData[] = "\\Device\\Harddisk0\\partition1\\tdata";
const char kUserData[] = "\\Device\\Harddisk0\\partition1\\udata";
const wchar_t kHardDiskName[] = L"Xbox Hard Disk";

void SetTable(CStorage* storage, void* const* table)
{
    *reinterpret_cast<void* const**>(storage) = table;
}

// What the hard disk and a memory unit have in common.
void ConstructStorage(CStorage* storage)
{
    SetTable(storage, CStorage_vtable);
    storage->m_name = nullptr;
    // An empty list of saved games.
    memset(storage->m_saves, 0, sizeof(storage->m_saves));
    *reinterpret_cast<DWORD*>(storage->m_saves + 0x14) = 1;
    storage->m_cancelled = 0;
    storage->m_cancelCheck = nullptr;
    storage->m_cancelContext = nullptr;
    storage->m_letter = 0;
    InitializeCriticalSection(&storage->m_lock);
}

}  // namespace

extern "C" void MakeConfig() XS_REPLACE(0002cb07);
extern "C" void MakeConfig()
{
    g_config.Construct();
}

// The sounds are an array from new[], with its length in front.
extern "C" void MakeSounds() XS_REPLACE(0002cb22);
extern "C" void MakeSounds()
{
    g_soundBank.m_sounds = nullptr;
    void* memory = xs_new_array(sizeof(DWORD) + CSoundBank::Count * sizeof(CWaveSound));
    if (!memory)
        return;
    *static_cast<DWORD*>(memory) = CSoundBank::Count;
    CWaveSound* sounds = reinterpret_cast<CWaveSound*>(static_cast<DWORD*>(memory) + 1);
    for (int i = 0; i < CSoundBank::Count; ++i)
        sounds[i].Construct();
    g_soundBank.m_sounds = sounds;
}

// The hard disk has the game data folders under two more drive letters.
extern "C" void MakeHardDisk() XS_REPLACE(0002cb3d);
extern "C" void MakeHardDisk()
{
    CStorage* disk = HardDisk();
    ConstructStorage(disk);
    SetTable(disk, CHardDisk_vtable);
    *reinterpret_cast<char*>(disk + 1) = 'S';
    disk->m_letter = 'V';
    disk->MapBody('S', kTitleData);
    disk->MapBody(disk->m_letter, kUserData);
    StorageSetLabel(disk, kHardDiskName);
}

extern "C" void MakeMemoryUnits() XS_REPLACE(0002cb58);
extern "C" void MakeMemoryUnits()
{
    for (int i = 0; i < kMemoryUnits; ++i) {
        CMemoryUnit* unit = &MemoryUnits()[i];
        ConstructStorage(unit);
        unit->m_volumeName = nullptr;
        unit->m_mounted = 0;
        unit->m_formatted = 0;
        unit->m_port = 0;
        unit->m_slot = 0;
        SetTable(unit, CMemoryUnit_vtable);
    }
}

extern "C" void MakeProgramList() XS_REPLACE(0002cb85);
extern "C" void MakeProgramList()
{
    reinterpret_cast<CLaunchMenu*>(g_programList)->Construct();
}

// These only arranged for something to be destroyed at exit, or made objects the source
// does not use: the console's font cache starts as zeros, and its table of control kinds
// is replaced by the arrays in registry.cpp.
extern "C" void NothingToMake1() XS_REPLACE(0001ca9d);
extern "C" void NothingToMake1() {}
extern "C" void NothingToMake2() XS_REPLACE(00025a74);
extern "C" void NothingToMake2() {}
extern "C" void NothingToMake3() XS_REPLACE(0002caf8);
extern "C" void NothingToMake3() {}
extern "C" void NothingToMake4() XS_REPLACE(000dae30);
extern "C" void NothingToMake4() {}
extern "C" void NothingToMake5() XS_REPLACE(000dae40);
extern "C" void NothingToMake5() {}

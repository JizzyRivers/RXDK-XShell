// The menu's sounds: five wave files played through DirectSound. Written from
// the console's binary.
#pragma once

#include <xtl.h>
#include <dsound.h>

#include "xshell_original.h"

class CWaveSound {
public:
    CWaveSound* Construct() XS_REPLACE(0009beb5);
    void Destroy() XS_REPLACE(0009bed7);
    bool Open(IDirectSound* device, const char* path, long volume) XS_REPLACE(0009c033);
    void SetVolume(long volume) XS_REPLACE(0009bff5);
    bool Playing() XS_REPLACE(0009bfc9);
    void Rewind() XS_REPLACE(0009c01d);
    void Play() XS_REPLACE(0009c0cf);

    IDirectSound* m_device;        // 00
    IDirectSoundBuffer* m_buffer;  // 04
    XFileMediaObject* m_file;      // 08
    XMEDIAPACKET m_data;           // 0c  the samples and their size
    char* m_path;                  // 24
    long m_volume;                 // 28
    DWORD m_open;                  // 2c

private:
    bool Load() XS_REPLACE(0009bf23);
};

static_assert(sizeof(XMEDIAPACKET) == 0x18);
static_assert(sizeof(CWaveSound) == 0x30);

// The five sounds, at g_sounds. The original's start-up code makes the array.
class CSoundBank {
public:
    enum Kind { Select, Back, Move, Key, Error, Count };

    HRESULT Load(IDirectSound* device) XS_REPLACE(00021b6b);
    DWORD Playing(DWORD which) XS_REPLACE(00021c45);

    CWaveSound* m_sounds;
};

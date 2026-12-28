// The image controls. Written from the console's binary.
#pragma once

#include "controls.h"
#include "dialogs.h"

struct IDirect3DVertexBuffer8;
struct IDirect3DBaseTexture8;

// How an image is fitted to its control.
enum ImageFlags : DWORD {
    kImageCentre = 1,     // centred, instead of at the top left
    kImageFit = 0xE,      // which of the fits below
    kFitNone = 0,         // shown at its own size
    kFitHeight = 4,       // scaled to the control's height, keeping its shape
    kFitWidth = 6,        // scaled to the control's width, keeping its shape
    kFitCover = 8,        // the larger of the two scales
    kFitInside = 10,      // the smaller of the two scales
                          // any other value stretches it to the control
    kImageNoEnlarge = 0x10,
    kImageNoShrink = 0x20,
};

// What the image controls share: a textured rectangle.
class CImageControl : public CCommonControl {
public:
    virtual void LoadTexture(void* context);  // 14: each kind has its own
    virtual void Layout();                    // 15: fills the vertex buffer

    CImageControl* Construct() XS_REPLACE(000a8530);
    void Destruct() XS_REPLACE(000a5950);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000a59b0);
    void DrawBody(void* context) XS_REPLACE(000a60e0);
    void SetOriginBody(LONG x, LONG y) XS_REPLACE(000a5a00);
    void UpdateScreenRectBody() XS_REPLACE(000a59e0);
    void LayoutBody() XS_REPLACE(000a5a30);

    DWORD m_screenWidth;             // 48
    DWORD m_screenHeight;            // 4c
    DWORD m_unused50[2];             // 50
    IDirect3DBaseTexture8* m_texture;  // 58
    IDirect3DBaseTexture8* m_second;   // 5c  drawn over the first
    IDirect3DVertexBuffer8* m_vertices;  // 60
    DWORD m_fit;                     // 64  ImageFlags
    bool m_load;                     // 68  call LoadTexture before drawing
    LONG m_imageWidth;               // 6c
    LONG m_imageHeight;              // 70
    LONG m_secondWidth;              // 74
    LONG m_secondHeight;             // 78
};

// An image read from a file named in its data.
class CBitmapControl : public CImageControl {
public:
    CBitmapControl* Construct() XS_REPLACE(000a8500);
    void Destruct() XS_REPLACE(000a6470);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000a64b0);
    HRESULT CreateChildrenBody(void* context, void* data, void* size) XS_REPLACE(000a64e0);
    void LoadTextureBody(void* context) XS_REPLACE(000a65c0);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CBitmapControl** created) XS_REPLACE(000a8400);

    char* m_path;  // 7c
};

// A title's picture, read from the $$XTIMAGE section of its executable.
class CTitleImageControl : public CImageControl {
public:
    CTitleImageControl* Construct() XS_REPLACE(000a8680);
    void Destruct() XS_REPLACE(000a6640);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000a6680);
    HRESULT CreateChildrenBody(void* context, void* data, void* size) XS_REPLACE(000a66b0);
    void LoadTextureBody(void* context) XS_REPLACE(000a6840);
    void SetPath(const char* path) XS_REPLACE(000a67a0);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CTitleImageControl** created) XS_REPLACE(000a8580);

    char* m_path;  // 7c
};

// Shows textures that something else made. They may be handed over from
// another thread, and are taken up at the next draw.
class CTextureImageControl : public CImageControl {
public:
    CTextureImageControl* Construct() XS_REPLACE(000a87b0);
    void Destruct() XS_REPLACE(000a69d0);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000a6a40);
    HRESULT CreateChildrenBody(void* context, void* data, void* size) XS_REPLACE(000a6a70);
    void LoadTextureBody(void* context) XS_REPLACE(000a6b50);
    void SetTextures(IDirect3DBaseTexture8* texture, DWORD width, DWORD height,
                     IDirect3DBaseTexture8* second, DWORD secondWidth,
                     DWORD secondHeight) XS_REPLACE(000a6ab0);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CTextureImageControl** created) XS_REPLACE(000a86b0);

    IDirect3DBaseTexture8* volatile m_nextTexture;  // 7c
    IDirect3DBaseTexture8* volatile m_nextSecond;   // 80
};

static_assert(sizeof(CBitmapControl) == 0x80);
static_assert(sizeof(CTitleImageControl) == 0x80);
static_assert(sizeof(CTextureImageControl) == 0x84);

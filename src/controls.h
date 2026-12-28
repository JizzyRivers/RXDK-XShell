// XShell's two control base classes, written from the console's binary.
//
// Layout, virtual table order and behaviour are what the binary does. Member
// and method names are descriptions, not Microsoft's.
//
// Virtual methods are declared here only to make calls through the original
// virtual tables. Each body is a separate non-virtual method tagged with the
// address it replaces. Destroy is never defined, so no new table is emitted.
#pragma once
#include <stddef.h>
#include <xtl.h>

#include "xshell_original.h"

struct ControlParams {
    DWORD subId;
    DWORD id;
    DWORD unknown08;
    LONG x, y;
    LONG width, height;
    DWORD flags;
};

enum ControlFlags : DWORD {
    kHidden = 1,  // set by SetVisible(false)
    kFlag2 = 2,   // set by SetFlag2(false); meaning not known
    kFlag4 = 4,   // set by SetFlag4(false); meaning not known
};

const DWORD kDrawnUnder = 0x100;  // a highlight drawn under what it marks

// The list of child descriptions a screen is built from.
struct ControlList {
    DWORD count;
    const void* const* items;
};

class CCompositeControl;

class CCommonControl {
public:
    virtual void* Destroy(unsigned flags);                                 // 0
    virtual HRESULT Init(const ControlParams* params);                     // 1
    virtual HRESULT CreateChildren(void* context, void* a, void* b);       // 2
    virtual void Draw(void* context);                                      // 3
    virtual void HandleInput(void* a, void* b);                            // 4
    virtual void Move(LONG x, LONG y, bool absolute);                      // 5
    virtual void SetWidth(LONG width);                                     // 6
    virtual void SetHeight(LONG height);                                   // 7
    virtual void SetBounds(const RECT* bounds);                            // 8
    virtual void SetOrigin(LONG x, LONG y);                                // 9
    virtual void SetFlag2(bool on);                                        // 10
    virtual void SetVisible(bool visible);                                 // 11
    virtual void SetFlag4(bool on);                                        // 12
    virtual void UpdateScreenRect();                                       // 13

    // Bodies, named ...Body where the slot is virtual.
    CCommonControl* Construct() XS_REPLACE(000129e5);
    void Destruct() XS_REPLACE(000a26b0);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00012a4f);
    HRESULT InitBody(const ControlParams* params) XS_REPLACE(000a26d0);
    void HandleInputBody(void* a, void* b) XS_REPLACE(00012a27);
    void MoveBody(LONG x, LONG y, bool absolute) XS_REPLACE(000a2890);
    void SetWidthBody(LONG width) XS_REPLACE(000a2940);
    void SetHeightBody(LONG height) XS_REPLACE(000a2970);
    void SetBoundsBody(const RECT* bounds) XS_REPLACE(000a2850);
    void SetOriginBody(LONG x, LONG y) XS_REPLACE(00012a2a);
    void SetFlag2Body(bool on) XS_REPLACE(000a29a0);
    void SetVisibleBody(bool visible) XS_REPLACE(000a2a20);
    void SetFlag4Body(bool on) XS_REPLACE(000a29e0);
    void UpdateScreenRectBody() XS_REPLACE(000a2780);

    void CopyGeometry(const CCommonControl* source) XS_REPLACE(000a28f0);
    void SetParent(CCompositeControl* parent) XS_REPLACE(000a2c10);
    bool IsVisible() const XS_REPLACE(000a2cc0);
    DWORD Id() const XS_REPLACE(00012a3f);

    CCompositeControl* m_parent;  // 04
    DWORD m_subId;                // 08
    DWORD m_id;                   // 0c
    DWORD m_unknown10;            // 10
    RECT m_bounds;                // 14  the parent's rectangle, used to clip
    LONG m_x, m_y;                // 24
    LONG m_width, m_height;       // 2c
    RECT m_screen;                // 34  position after offset and clipping
    DWORD m_flags;                // 44
};

class CCompositeControl : public CCommonControl {
public:
    void* Destroy(unsigned flags) override;                                // 0
    virtual CCommonControl* FirstChild();                                  // 14
    virtual CCommonControl* LastChild();                                   // 15
    virtual CCommonControl* NextChild(CCommonControl* child);              // 16
    virtual CCommonControl* FindChild(DWORD id, DWORD subId);              // 17
    virtual void InsertChild(CCommonControl* child, CCommonControl* after);  // 18
    virtual void RemoveChild(CCommonControl* child);                       // 19
    virtual void OnChildVisibility(CCommonControl* child, bool visible);   // 20
    virtual void LayoutChildren();                                         // 21

    CCompositeControl* Construct() XS_REPLACE(00012a72);
    void Destruct() XS_REPLACE(000a2a80);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00012aa1);
    HRESULT CreateChildrenBody(void* context, void* a, void* b) XS_REPLACE(000a2b20);
    void DrawBody(void* context) XS_REPLACE(000a2c70);
    void HandleInputBody(void* a, void* b) XS_REPLACE(000a2c30);
    void MoveBody(LONG x, LONG y, bool absolute) XS_REPLACE(000a2ea0);
    void SetWidthBody(LONG width) XS_REPLACE(000a2ed0);
    void SetHeightBody(LONG height) XS_REPLACE(000a2f00);
    void SetBoundsBody(const RECT* bounds) XS_REPLACE(000a2f30);
    void SetOriginBody(LONG x, LONG y) XS_REPLACE(000a2f60);
    void SetFlag2Body(bool on) XS_REPLACE(000a2ff0);
    void SetVisibleBody(bool visible) XS_REPLACE(000a3040);
    void SetFlag4Body(bool on) XS_REPLACE(000a3090);
    CCommonControl* FirstChildBody() XS_REPLACE(00012a96);
    CCommonControl* LastChildBody() XS_REPLACE(00012a9a);
    CCommonControl* NextChildBody(CCommonControl* child) XS_REPLACE(000a2ce0);
    CCommonControl* FindChildBody(DWORD id, DWORD subId) XS_REPLACE(000a2d20);
    void InsertChildBody(CCommonControl* child, CCommonControl* after) XS_REPLACE(000a2d70);
    void RemoveChildBody(CCommonControl* child) XS_REPLACE(000a2e20);
    void OnChildVisibilityBody(CCommonControl* child, bool visible) XS_REPLACE(00012a9e);
    void LayoutChildrenBody() XS_REPLACE(000a2fb0);

    LONG m_originX, m_originY;       // 48
    CCompositeControl* m_previous;   // 50  sibling links, used by the parent
    CCompositeControl* m_next;       // 54
    CCompositeControl* m_firstChild; // 58
    CCompositeControl* m_lastChild;  // 5c
    LONG m_childCount;               // 60
};

inline bool CanSelect(const CCommonControl* control)
{
    return !(control->m_flags & (kHidden | kFlag4));
}

#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(sizeof(ControlParams) == 0x20);
static_assert(offsetof(CCommonControl, m_bounds) == 0x14);
static_assert(offsetof(CCommonControl, m_screen) == 0x34);
static_assert(offsetof(CCommonControl, m_flags) == 0x44);
static_assert(sizeof(CCommonControl) == 0x48);
static_assert(offsetof(CCompositeControl, m_previous) == 0x50);
static_assert(offsetof(CCompositeControl, m_firstChild) == 0x58);
static_assert(sizeof(CCompositeControl) == 0x64);

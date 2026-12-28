// The scrolling list that menus and several pop-ups are made of. Written from
// the console's binary.
#pragma once

#include "menu.h"

// What a list is made from.
struct ListData {
    ControlList children;   // 00  as for any composite
    const void* highlight;  // 08  drawn over the current child
};

static_assert(sizeof(ListData) == 0x0C);

// The children stacked from the top, as many as fit, with one of them current.
class CListControl : public CCompositeControl {
public:
    CListControl* Construct() XS_REPLACE(000a83b0);
    void Destruct() XS_REPLACE(000a4440);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(000a44c0);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CListControl** created) XS_REPLACE(000a82b0);

    HRESULT CreateChildrenBody(void* context, void* data, void* size) XS_REPLACE(000a44f0);
    void DrawBody(void* context) XS_REPLACE(000a4890);
    void HandleInputBody(void* a, void* b) XS_REPLACE(000a4610);
    void SetOriginBody(LONG x, LONG y) XS_REPLACE(000a4650);
    void UpdateScreenRectBody() XS_REPLACE(000a46c0);
    void InsertChildBody(CCommonControl* child, CCommonControl* after) XS_REPLACE(000a4ad0);
    void RemoveChildBody(CCommonControl* child) XS_REPLACE(000a4bc0);
    void OnChildVisibilityBody(CCommonControl* child, bool visible) XS_REPLACE(000a4c80);
    void LayoutChildrenBody() XS_REPLACE(000a4690);

    // Positions the children from the top one down.
    bool Arrange() XS_REPLACE(000a4960);
    // Arrange, then bring the current child back into view.
    void Refresh() XS_REPLACE(000a4aa0);
    // Scrolls back up if there is room below the last child.
    void FillUp() XS_REPLACE(000a50a0);

    bool IsShown(CCommonControl* child) XS_REPLACE(000a4790);
    // The visible sibling after or before, optionally one that can be current.
    CCommonControl* NextVisible(CCommonControl* child, bool selectable) XS_REPLACE(000a47e0);
    CCommonControl* PreviousVisible(CCommonControl* child, bool selectable)
        XS_REPLACE(000a4830);

    bool ScrollUp() XS_REPLACE(000a4d80);
    bool ScrollDown() XS_REPLACE(000a4dd0);
    // Makes a child that is in view current; null for none.
    bool SetCurrent(CCommonControl* child) XS_REPLACE(000a4e30);
    // Scrolls as far as needed, then makes the child current.
    bool Show(CCommonControl* child) XS_REPLACE(000a4eb0);
    bool Select(DWORD id) XS_REPLACE(000a4f70);
    bool MoveUp() XS_REPLACE(000a4fa0);
    bool MoveDown() XS_REPLACE(000a5010);
    CCommonControl* Current() XS_REPLACE(000a5080);

    // For the arrows that say there is more.
    bool HasMoreAbove() XS_REPLACE(00016168);
    bool HasMoreBelow() XS_REPLACE(0001b2c2);

    CCommonControl* m_highlight;  // 64
    CCommonControl* m_top;        // 68  the first child in view
    CCommonControl* m_current;    // 6c
    CCommonControl* m_end;        // 70  the first that does not fit, or null
};

static_assert(sizeof(CListControl) == 0x74);

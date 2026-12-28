// The button hints along the bottom of the screen: a picture of a button and what it
// does, for up to four of the six buttons. Written from the console's binary; names are
// descriptions.
#include <xtl.h>

#include "dialogs.h"
#include "menu.h"

extern "C" HRESULT XS_THISCALL CreateTasks(void* hints, void* context) XS_REPLACE(00014fe8);
extern "C" void XS_THISCALL RunTasks(void* hints, CMenuSystem* menu) XS_REPLACE(000152cc);
extern "C" void XS_THISCALL DrawTasks(void* hints, void* surface) XS_REPLACE(0001555c);

extern "C" char TypeTextControlInfo[] XS_ORIGINAL(001a76e0);
extern "C" char g_hintPanelA[] XS_ORIGINAL(001a7d4c);
extern "C" char g_hintPanelB[] XS_ORIGINAL(001a7d84);
extern "C" char g_hintPanelC[] XS_ORIGINAL(001a7dbc);
extern "C" char g_hintPanelD[] XS_ORIGINAL(001a7df4);
extern "C" char g_hintPanelE[] XS_ORIGINAL(001a7e2c);
extern "C" char g_hintPanelF[] XS_ORIGINAL(001a7e64);
extern "C" char g_hintLineA[] XS_ORIGINAL(001a805c);
extern "C" char g_hintLineB[] XS_ORIGINAL(001a8094);
extern "C" char g_hintLineC[] XS_ORIGINAL(001a80cc);
extern "C" char g_hintLineD[] XS_ORIGINAL(001a8104);

namespace {

const int kButtons = 6;
const int kShown = 4;

struct ButtonHints {
    CCommonControl* panel[kButtons];  // 00  the buttons' pictures, by hint kind
    CCommonControl* shown[kShown];    // 18  the one in each place
    CTextControl* line[kShown];       // 28
    int text[kShown];                 // 38  the string in each line
    LONG x[kShown], y[kShown];        // 48  where each place is
};

static_assert(sizeof(ButtonHints) == 0x68);

}  // namespace

extern "C" HRESULT XS_THISCALL CreateTasks(void* at, void* context)
{
    ButtonHints* hints = static_cast<ButtonHints*>(at);
    for (int i = 0; i < kShown; ++i) {
        hints->text[i] = 0;
        hints->shown[i] = nullptr;
        hints->line[i] = nullptr;
    }

    const char* const panels[kButtons] = { g_hintPanelA, g_hintPanelB, g_hintPanelC,
                                           g_hintPanelD, g_hintPanelE, g_hintPanelF };
    for (int i = 0; i < kButtons; ++i) {
        const HRESULT hr = CreateControl(context, panels[i], &hints->panel[i]);
        if (hr < 0)
            return hr;
    }
    const char* const lines[kShown] = { g_hintLineA, g_hintLineB, g_hintLineC, g_hintLineD };
    for (int i = 0; i < kShown; ++i) {
        CCommonControl* control;
        const HRESULT hr = CreateControl(context, lines[i], &control);
        if (hr < 0)
            return hr;
        hints->line[i] = ControlAs<CTextControl>(control, TypeTextControlInfo);
    }

    const RECT screen = { 0, 0, 640, 480 };
    for (int i = 0; i < kButtons; ++i) {
        hints->panel[i]->SetBounds(&screen);
        hints->panel[i]->SetOrigin(640, 480);
    }
    for (int i = 0; i < kShown; ++i) {
        hints->line[i]->SetBounds(&screen);
        hints->line[i]->SetOrigin(640, 480);
    }
    return S_OK;
}

// Fills the places from the last one back with what the menu says each button does.
extern "C" void XS_THISCALL RunTasks(void* at, CMenuSystem* menu)
{
    ButtonHints* hints = static_cast<ButtonHints*>(at);
    const int order[kButtons] = { 4, 5, 3, 2, 1, 0 };
    // The pictures are not in the kinds' order.
    const int picture[kButtons] = { 0, 1, 4, 5, 3, 2 };

    int place = kShown;
    for (int i = 0; i < kButtons && place; ++i) {
        const int kind = order[i];
        const int id = menu->GetButtonHint(kind);
        if (!id)
            continue;
        --place;
        if (id != hints->text[place]) {
            hints->text[place] = id;
            hints->line[place]->SetText(LocalisedString(id), 0);
        }
        CCommonControl* panel = hints->panel[picture[kind]];
        if (hints->shown[place] != panel) {
            panel->Move(hints->x[place], hints->y[place], true);
            hints->shown[place] = panel;
        }
    }
    while (place) {
        --place;
        hints->line[place]->SetText(L"", 0);
        hints->text[place] = 0;
        hints->shown[place] = nullptr;
    }
}

extern "C" void XS_THISCALL DrawTasks(void* at, void* surface)
{
    ButtonHints* hints = static_cast<ButtonHints*>(at);
    for (int i = 0; i < kShown; ++i) {
        if (hints->shown[i]) {
            hints->shown[i]->Draw(surface);
            hints->line[i]->Draw(surface);
        }
    }
}

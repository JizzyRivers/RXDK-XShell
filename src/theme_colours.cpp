// The colours a theme's theme.json sets. The console's XShell has no themes.
#include <stdlib.h>
#include <string.h>

#include <xtl.h>

#include "theme.h"
#include "theme_colours.h"

namespace {

enum Colour {
    kHeading, kSubtitle, kFreeSpace, kStatus, kButtonHint, kHelp, kHelpError,
    kListName, kListSize, kMenuItem, kMenuValue, kMenuValueWarning, kMenuValueLocked,
    kDialogText, kDialogChoice, kDialogButton,
    kKeyboardLabel, kKeyboardKey, kKeyboardButton, kKeyboardInput, kKeyboardInputFull,
    kKeyboardOutline, kKeyboardHighlightStart, kKeyboardHighlightEnd,
    kOutline, kHighlightStart, kHighlightEnd,
    kPasscodeButton, kPasscodeX, kPasscodeY, kSafeAreaHdtv, kSafeArea,
    kColourCount,
};

// Each as it is named in theme.json, with the console's colour. In the order
// above; tools/test_assets.py checks Default\theme.json against this table.
const struct {
    const char* key;
    DWORD stock;
} kColours[] = {
    {"heading", colour::kHeading},
    {"subtitle", colour::kSubtitle},
    {"freeSpace", colour::kFreeSpace},
    {"status", colour::kStatus},
    {"buttonHint", colour::kButtonHint},
    {"help.text", colour::kText},
    {"help.error", colour::kErrorText},
    {"programList.name", colour::kText},
    {"programList.size", colour::kText},
    {"menu.item", colour::kText},
    {"menu.value", colour::kText},
    {"menu.valueWarning", colour::kWarningText},
    {"menu.valueLocked", colour::kLockedText},
    {"dialog.text", colour::kText},
    {"dialog.choice", colour::kText},
    {"dialog.button", colour::kText},
    {"keyboard.label", colour::kText},
    {"keyboard.key", colour::kText},
    {"keyboard.button", colour::kText},
    {"keyboard.input", colour::kInputText},
    {"keyboard.inputFull", colour::kInputFullText},
    {"keyboard.outline", colour::kOutline},
    {"keyboard.highlightStart", colour::kHighlightStart},
    {"keyboard.highlightEnd", colour::kHighlightEnd},
    {"outline", colour::kOutline},
    {"highlight.start", colour::kHighlightStart},
    {"highlight.end", colour::kHighlightEnd},
    {"passcode.button", colour::kPasscodeButton},
    {"passcode.x", colour::kPasscodeX},
    {"passcode.y", colour::kPasscodeY},
    {"safeArea.hdtv", colour::kSafeAreaHdtv},
    {"safeArea.standard", colour::kSafeArea},
};

static_assert(sizeof(kColours) / sizeof(kColours[0]) == kColourCount);

const DWORD kLargestFile = 0x4000;
const size_t kKeySize = 64;

DWORD s_colours[kColourCount];
bool s_keyboard;

// theme.json is objects of strings, a colour being "#RRGGBB" or "#AARRGGBB".
// Anything else is skipped, and reading stops at what is not JSON.
struct Reader {
    const char* at;

    void Space()
    {
        while (*at == ' ' || *at == '\t' || *at == '\r' || *at == '\n')
            ++at;
    }

    bool Take(char wanted)
    {
        Space();
        if (*at != wanted)
            return false;
        ++at;
        return true;
    }

    // Escapes are kept as they are: no name or colour has any.
    bool String(char* to, size_t size)
    {
        if (!Take('"'))
            return false;
        size_t length = 0;
        for (; *at && *at != '"'; ++at) {
            if (*at == '\\' && at[1])
                ++at;
            if (length + 1 < size)
                to[length++] = *at;
        }
        to[length] = 0;
        return Take('"');
    }

    bool Object(const char* prefix, int depth)
    {
        if (!Take('{'))
            return false;
        if (Take('}'))
            return true;
        do {
            char name[kKeySize], key[kKeySize];
            if (!String(name, sizeof(name)) || !Take(':'))
                return false;
            _snprintf(key, sizeof(key) - 1, "%s%s", prefix, name);
            key[sizeof(key) - 1] = 0;
            if (!Value(key, depth))
                return false;
        } while (Take(','));
        return Take('}');
    }

    bool Value(const char* key, int depth)
    {
        Space();
        if (*at == '{') {
            char prefix[kKeySize];
            _snprintf(prefix, sizeof(prefix) - 1, "%s.", key);
            prefix[sizeof(prefix) - 1] = 0;
            return depth < 4 && Object(prefix, depth + 1);
        }
        if (*at == '"') {
            char value[kKeySize];
            if (!String(value, sizeof(value)))
                return false;
            Set(key, value);
            return true;
        }
        while (*at && *at != ',' && *at != '}')
            ++at;
        return true;
    }

    static void Set(const char* key, const char* value)
    {
        const size_t length = strlen(value);
        if (value[0] != '#' || (length != 7 && length != 9))
            return;
        char* end;
        DWORD colour = strtoul(value + 1, &end, 16);
        if (*end)
            return;
        if (length == 7)
            colour |= 0xff000000;
        for (int i = 0; i < kColourCount; ++i) {
            if (!strcmp(key, kColours[i].key))
                s_colours[i] = colour;
        }
    }
};

void Read(const char* path)
{
    const HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                                    OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return;
    static char text[kLargestFile + 1];
    DWORD read = 0;
    if (ReadFile(file, text, kLargestFile, &read, nullptr)) {
        text[read] = 0;
        // Past the mark some editors put at the start of UTF-8.
        Reader reader = {text + (memcmp(text, "\xef\xbb\xbf", 3) ? 0 : 3)};
        reader.Object("", 0);
    }
    CloseHandle(file);
}

}  // namespace

void ThemeColoursLoad()
{
    for (int i = 0; i < kColourCount; ++i)
        s_colours[i] = kColours[i].stock;
    Read("b:\\Default\\theme.json");
    char chosen[MAX_PATH];
    AssetPath("b:\\theme.json", chosen);
    if (_stricmp(chosen, "b:\\Default\\theme.json"))
        Read(chosen);
}

void ThemeColoursForKeyboard(bool on) { s_keyboard = on; }

DWORD ThemeTextColour(DWORD sizeId, DWORD stock)
{
    switch (sizeId) {
    case 0x4e2d: return s_colours[kHeading];
    case 0x4e2e: return s_colours[kSubtitle];
    case 0x4e2f: return s_colours[kFreeSpace];
    case 0x4e30: return s_colours[kHelp];
    case 0x4e31: return s_colours[kStatus];
    case 0x4e32: return s_colours[kButtonHint];
    }
    if (s_keyboard) {
        return s_colours[sizeId == 0x4e28   ? kKeyboardKey
                         : sizeId == 0x4e29 ? kKeyboardButton
                                            : kKeyboardLabel];
    }
    switch (sizeId) {
    case 0x4e20:
    case 0x4e22: return s_colours[kListName];
    case 0x4e21: return s_colours[kListSize];
    case 0x4e23: return s_colours[kMenuItem];
    case 0x4e26: return s_colours[kDialogButton];
    case 0x4e2c: return s_colours[kDialogChoice];
    case 0x4e25:
    case 0x4e27:
    case 0x4e2a:
    case 0x4e2b: return s_colours[kDialogText];
    }
    return stock;
}

DWORD ThemeFrameColour(DWORD stock)
{
    switch (stock) {
    case colour::kOutline: return s_colours[s_keyboard ? kKeyboardOutline : kOutline];
    case colour::kHighlightStart: return s_colours[s_keyboard ? kKeyboardHighlightStart : kHighlightStart];
    case colour::kHighlightEnd: return s_colours[s_keyboard ? kKeyboardHighlightEnd : kHighlightEnd];
    }
    return stock;
}

DWORD ThemeValueColour(DWORD stock)
{
    switch (stock) {
    case colour::kText: return s_colours[kMenuValue];
    case colour::kWarningText: return s_colours[kMenuValueWarning];
    case colour::kLockedText: return s_colours[kMenuValueLocked];
    }
    return stock;
}

DWORD ThemeHelpColour(DWORD stock)
{
    switch (stock) {
    case colour::kText: return s_colours[kHelp];
    case colour::kErrorText: return s_colours[kHelpError];
    }
    return stock;
}

DWORD ThemePasscodeColour(DWORD stock)
{
    switch (stock) {
    case colour::kPasscodeButton: return s_colours[kPasscodeButton];
    case colour::kPasscodeX: return s_colours[kPasscodeX];
    case colour::kPasscodeY: return s_colours[kPasscodeY];
    }
    return stock;
}

DWORD ThemeSafeAreaColour(DWORD stock)
{
    return s_colours[stock == colour::kSafeAreaHdtv ? kSafeAreaHdtv : kSafeArea];
}

DWORD ThemeInputColour() { return s_colours[kKeyboardInput]; }
DWORD ThemeInputFullColour() { return s_colours[kKeyboardInputFull]; }

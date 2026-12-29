// The two pictures XShell draws that the console's does not: a preview of the
// theme under the cursor in the theme list, and a large icon of the selected
// game.
#pragma once

// Behind the menu: the selected game's icon, if the theme asks for one.
void DrawGamePicture(void* surface);

// Over the menu: preview.png of the theme the list is on.
void DrawThemePreview(void* surface);

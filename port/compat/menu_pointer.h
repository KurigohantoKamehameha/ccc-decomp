// The mouse, and later a finger, in the menus of the game. A menu only tells which list it shows. The rows follow from the symbol
// that marks the chosen one, and the way to the row under the pointer is made of presses up and down, so everything a menu
// does by itself while its cursor moves stays the same.
#ifndef PORT_MENU_POINTER_H
#define PORT_MENU_POINTER_H

struct Layout;
struct PadRepeat;

// Pictures side by side and below each other, all equally far apart
typedef struct MenuGrid {
    float left, top, width, height;
    int columns, rows;
    int hasPages;
    // The chosen one always stays in the same place, so only clicks count and pointing does not.
    int scrolls;
} MenuGrid;

#define MENU_POINTER_ROWS 16

typedef struct MenuRows {
    float left, right;
    float halfHeight;
    int count;
    float middles[MENU_POINTER_ROWS];
} MenuRows;

#ifdef __cplusplus
extern "C" {
#endif

// Called whenever a list waits for the player. The row is the place of the chosen entry among those that can be seen.
void MenuPointer_ReportList(const void *list, int chosen, int count, int row, int rows);
// Where the symbol of the chosen entry is, for this step.
void MenuPointer_ReportMark(float x, float y);
// Where the rows that can be seen are, for lists without that symbol or with gaps. The last one may be further away than the others.
void MenuPointer_ReportRows(const MenuRows *rows);
// Every row has a value that goes from this place to the right border. A click left or right of its middle changes it.
void MenuPointer_ReportSides(float left, float middle);
void MenuPointer_ReportIndicator(struct Layout *indicator);
// The same for a box in front of a menu, which may be drawn first.
void MenuPointer_ReportPopup(struct Layout *indicator);
// A place on the picture that stands for a button. If it is a choice, pointing presses the button and a click also confirms.
void MenuPointer_ReportSpot(float x, float y, float halfWidth, float halfHeight, int button, int isChoice);
// The same for a place of the display in a battle, which is further to the side in a wide picture.
void MenuPointer_ReportBattleSpot(float x, float y, float halfWidth, float halfHeight, int button, int isChoice);
// Called when the player may choose a picture. If there are pages, a click left or right of all of them turns them.
void MenuPointer_ReportGrid(const MenuGrid *shape, int column, int row);
// Called for every picture of a menu. Those that name a button, such as "□ > HELP", and the tabs can be clicked.
void MenuPointer_ReportPicture(int image, int alpha, float left, float top, float right, float bottom);
// Called for every step, after the buttons were read.
void MenuPointer_Update(struct PadRepeat *pad);

#ifdef __cplusplus
}
#endif

#endif

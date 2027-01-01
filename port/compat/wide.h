// Pictures wider or higher than the PSP's show more of the world.
#ifndef PORT_WIDE_H
#define PORT_WIDE_H

#include "label.h"

#include "../platform/platform.h"

// How much more than the PSP's view is seen, as a factor for each direction
void Wide_GetView(float *x, float *y);
// The same for what the game has to draw, which is a little more while the camera turns
void Wide_GetDrawnView(float *x, float *y);
// Whether that has just changed
bool Wide_HasChanged();
// Moves a corner that lies on an edge of the PSP's screen to that of the picture.
void Wide_ReachEdges(float *x, float *y);
// While one of these lives, the 2D things the game draws belong there.
class WidePlace {
public:
    explicit WidePlace(LabelPlace place);
    ~WidePlace();

private:
    LabelPlace before;
};
// In a page of the menu the pointer means what was moved to where it is.
void Wide_FollowMenu(PlatformPointer *pointer);
// The page that is shown now stays in the middle, whatever the menu draws behind it.
void Wide_ReportPage();
// A box in front of a menu stays in the middle.
LabelPlace Wide_FindPopupPlace();
// Moves a place at the sides of a battle's display to where it is drawn.
void Wide_MoveToSide(float *x, float *y);
// Whether what is drawn now belongs to that display
bool Wide_IsAtSides();
struct GfxCmd;
struct MobLayout;
struct RenderTask;
// Where a task of a script belongs: the dialogue with its portraits, the name of the place, or wherever the things around it go
LabelPlace Wide_FindPlace(const MobLayout *layout, const RenderTask *task);
// Whether text begins at the top of the screen, as in narration and the book of a chapter
bool Wide_IsNarrating();
// The game's 2D commands wait in a list. Each has room in front of it for its place.
const int WIDE_MARK_SIZE = 8;
void *Wide_Mark(void *room);
// Tells the renderer when the turn of a command has come. Returns false when it is hidden.
bool Wide_Place(const GfxCmd *command);
void Wide_EndPlaces();

#endif

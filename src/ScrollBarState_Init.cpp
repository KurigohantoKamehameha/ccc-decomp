#include "game/scroll_bar.h"

extern "C" ScrollBarState* ScrollBarState_Init(ScrollBarState* p0){ p0->x = 0.0f; p0->y = 0.0f; p0->height = 0.0f; p0->contentHeight = 0.0f; p0->step = 0.0f; p0->ratio = 1.0f; p0->maxOffset = 0.0f; p0->offset = 0.0f; p0->barColor = -1; p0->trackColor = 0xFF000000; p0->drawMode = 0; p0->layer = 0; p0->priority = 0; p0->visible = 0x1; p0->enabled = 0; return p0; }

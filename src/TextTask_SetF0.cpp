#include "game/render_task.h"
#include "game/text_scroll.h"
extern "C" void TextTask_SetF0(RenderTask* p0, int p1){ if (((TextScroll *)p0->font) != 0) { ((TextScroll *)p0->font)->f0 = p1; } else {  } return; }

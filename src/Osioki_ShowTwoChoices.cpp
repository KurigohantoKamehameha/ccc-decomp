#include "game/layout.h"

extern "C" int g_LayoutHidden;
extern "C" int Layout_ClearFlags(Layout *, int);
extern "C" int Layout_PlayMotion(Layout *, int, int, int);
extern "C" int Osioki_ShowTwoChoices(int p0){ Layout_ClearFlags((Layout *)(p0 + 368), g_LayoutHidden); Layout_ClearFlags((Layout *)(p0 + 176), g_LayoutHidden); Layout_ClearFlags((Layout *)(p0 + 272), g_LayoutHidden); Layout_PlayMotion((Layout *)(p0 + 368), 0xB, 0, 0); int r4 = Layout_PlayMotion((Layout *)(p0 + 176), 0x3, 0, 0); return r4; }

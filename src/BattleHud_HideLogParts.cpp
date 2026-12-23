#include "game/layout.h"

extern "C" char D_089B1780[];
extern "C" char D_089B178C[];
extern "C" char D_089B1798[];
extern "C" char D_089B17A4[];
extern "C" char D_089B17B0[];
extern "C" char D_089B17BC[];
extern "C" int Layout_ShowPartNamed(Layout *, void*, int);
extern "C" int BattleHud_HideLogParts(int p0){ Layout_ShowPartNamed((Layout *)(p0 + 1152), (&D_089B1780), 0); Layout_ShowPartNamed((Layout *)(p0 + 1152), (&D_089B178C), 0); Layout_ShowPartNamed((Layout *)(p0 + 1152), (&D_089B1798), 0); Layout_ShowPartNamed((Layout *)(p0 + 1152), (&D_089B17A4), 0); Layout_ShowPartNamed((Layout *)(p0 + 1152), (&D_089B17B0), 0); int r5 = Layout_ShowPartNamed((Layout *)(p0 + 1152), (&D_089B17BC), 0); return r5; }

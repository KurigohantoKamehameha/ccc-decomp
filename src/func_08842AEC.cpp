#include "game/unit_events.h"
extern "C" void func_08848B48(BattleUnit *, struct EffectInstance *, int, int, int); extern "C" int EffectSystem_IsAlive(struct EffectInstance *);
extern "C" void func_08842AEC(BattleUnit *s){ if (s->effectHandles.size()) { List<UnitEffectHandle>::iterator it = s->effectHandles.begin(); while (it != s->effectHandles.end()) { UnitEffectHandle e = *it; if ((unsigned int)e.flags & 2) func_08848B48(s, e.effect, e.c, -1, e.b); if (!EffectSystem_IsAlive(e.effect)) it = s->effectHandles.erase(it); else ++it; } } }

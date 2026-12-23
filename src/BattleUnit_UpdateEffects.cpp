#include "game/unit_events.h"
extern "C" void BattleUnit_PlaceEffect(BattleUnit *, struct EffectInstance *, int, int, int); extern "C" int EffectSystem_IsAlive(struct EffectInstance *);
extern "C" void BattleUnit_UpdateEffects(BattleUnit *s){ if (s->effectHandles.size()) { List<UnitEffectHandle>::iterator it = s->effectHandles.begin(); while (it != s->effectHandles.end()) { UnitEffectHandle e = *it; if ((unsigned int)e.flags & 2) BattleUnit_PlaceEffect(s, e.effect, e.c, -1, e.b); if (!EffectSystem_IsAlive(e.effect)) it = s->effectHandles.erase(it); else ++it; } } }

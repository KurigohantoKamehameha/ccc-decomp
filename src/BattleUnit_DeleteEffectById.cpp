#include "game/unit_events.h"
struct EffectInstance { char p[0x160]; int f160; };
extern "C" void Effect_Delete(struct EffectInstance *);
extern "C" void BattleUnit_DeleteEffectById(BattleUnit *s, int k){ if (s->effectHandles.size()) { List<UnitEffectHandle>::iterator it = s->effectHandles.begin(); while (it != s->effectHandles.end()) { UnitEffectHandle e = *it; if (e.effect && (e.effect)->f160 == k) { Effect_Delete(e.effect); it = s->effectHandles.erase(it); } else ++it; } } }

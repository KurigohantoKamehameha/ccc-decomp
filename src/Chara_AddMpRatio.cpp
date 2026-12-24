#include "game/actor_gauge.h"
#include "game/chara_funcs.h"

void Chara_AddMpRatio(Actor *actor, float ratio)
{
    if (!actor->data) {
        return;
    }
    switch (Chara_GetKind(actor)) {
    case 0: {
        ShortGauge *gauge = (ShortGauge *)actor->data;
        gauge->current = (short)(int)(gauge->current + gauge->maximum * ratio);
        gauge->current = ClampShort(gauge->current, 0, gauge->maximum);
        break;
    }
    case 1: {
        WideGauge *vitals = (WideGauge *)actor->data;
        int current = (int)(vitals->current + vitals->maximum * ratio);
        vitals->current = current;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    case 2: {
        WideGauge *vitals = (WideGauge *)actor->data;
        int current = (int)(vitals->current + vitals->maximum * ratio);
        vitals->current = current;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    }
}

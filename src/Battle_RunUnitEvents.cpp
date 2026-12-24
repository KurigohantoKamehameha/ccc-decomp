extern "C" {

#include "game/battle.h"

extern void BattleUnit_RunShotEvents(BattleUnit *);
extern void BattleUnit_RunShakeEvents(BattleUnit *);
extern void BattleUnit_RunShowEvents(BattleUnit *);
extern void BattleUnit_RunFreezeEvents(BattleUnit *);
extern void BattleUnit_RunSlowEvents(BattleUnit *);
extern void BattleUnit_RunRollEvents(BattleUnit *);
extern void BattleUnit_RunFovEvents(BattleUnit *);
extern void BattleUnit_RunNearEvents(BattleUnit *);
extern void BattleUnit_RunFarEvents(BattleUnit *);
extern void BattleUnit_RunHandEvents(BattleUnit *);
extern void BattleUnit_RunWeaponEvents(BattleUnit *);
extern void BattleUnit_RunFaceEvents(BattleUnit *);
extern void BattleUnit_RunBlinkEvents(BattleUnit *);
extern void BattleUnit_RunDamageNumberEvents(BattleUnit *);
extern void BattleUnit_RunFieldEvents(BattleUnit *);
extern void BattleUnit_RunScreenFadeEvents(BattleUnit *);
extern void BattleUnit_RunHoldEvents(BattleUnit *);
extern void BattleUnit_RunFieldFadeEvents(BattleUnit *);
extern void BattleUnit_RunFadeEvents(BattleUnit *);
extern void BattleUnit_RunActionVoiceEvents(BattleUnit *);
extern void BattleUnit_RunMoveEvents(BattleUnit *);
extern void BattleUnit_RunZoomEvents(BattleUnit *);
extern void BattleUnit_RunShiftEvents(BattleUnit *);
extern void BattleUnit_RunBloomEvents(BattleUnit *);
extern void BattleUnit_RunTextEvents(BattleUnit *);
extern void BattleUnit_RunPropShowEvents(BattleUnit *);
extern void BattleUnit_RunEffectEvents(BattleUnit *);

typedef struct UnitStep
{
    BattleUnit *unit;
    BattleUnit **slots;
    int index;
} UnitStep;

void Battle_RunUnitEvents(Battle *battle)
{
    int index = 0;
    unsigned short inRange = 1;
    BattleUnit **slots = battle->units;
    do {
        BattleUnit *unit = (index < 0 || !inRange) ? 0 : *slots;
        if (unit) {
            UnitStep saved;
            saved.index = index;
            saved.slots = slots;
            saved.unit = unit;
            BattleUnit_RunShotEvents(saved.unit);
            BattleUnit_RunShakeEvents(saved.unit);
            BattleUnit_RunShowEvents(saved.unit);
            BattleUnit_RunFreezeEvents(saved.unit);
            BattleUnit_RunSlowEvents(saved.unit);
            BattleUnit_RunEffectEvents(saved.unit);
            BattleUnit_RunRollEvents(saved.unit);
            BattleUnit_RunFovEvents(saved.unit);
            BattleUnit_RunNearEvents(saved.unit);
            BattleUnit_RunFarEvents(saved.unit);
            BattleUnit_RunHandEvents(saved.unit);
            BattleUnit_RunWeaponEvents(saved.unit);
            BattleUnit_RunFaceEvents(saved.unit);
            BattleUnit_RunBlinkEvents(saved.unit);
            BattleUnit_RunDamageNumberEvents(saved.unit);
            BattleUnit_RunFieldEvents((&saved)->unit);
            BattleUnit_RunScreenFadeEvents((&saved)->unit);
            BattleUnit_RunHoldEvents((&saved)->unit);
            BattleUnit_RunFieldFadeEvents((&saved)->unit);
            BattleUnit_RunFadeEvents((&saved)->unit);
            BattleUnit_RunActionVoiceEvents((&saved)->unit);
            BattleUnit_RunMoveEvents((&saved)->unit);
            BattleUnit_RunZoomEvents((&saved)->unit);
            BattleUnit_RunShiftEvents((&saved)->unit);
            BattleUnit_RunBloomEvents(saved.unit);
            UnitStep *savedPtr = &saved;
            BattleUnit_RunTextEvents((savedPtr)->unit);
            BattleUnit_RunPropShowEvents((&saved)->unit);
            slots = saved.slots;
            index = (&saved)->index;
        }
        index += 1;
        slots += 1;
        inRange = index < 4;
    } while (inRange);
}
}

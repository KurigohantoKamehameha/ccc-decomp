extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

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

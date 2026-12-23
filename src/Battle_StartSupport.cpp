#include "game/battle.h"

struct BattleActionInput {
    int type;
    int first;
    int second;
    int third;
};

struct BattleActionRequest {
    unsigned char mode;
    BattleActionInput input;
    int arg14;
    int arg18;
    int arg1C;
    unsigned char flags;
    int arg24;
    int arg28;
    int arg2C;
    int arg30;
    int arg34;
    int arg38;
    float duration;
    int arg40;
    BattleActionRequest();
};

extern "C" void BattleUnit_StartSupport(BattleUnit *, BattleActionRequest);
extern "C" void BattleUnit_UpdateScript(BattleUnit *);

inline BattleActionRequest::BattleActionRequest()
{
    mode = 0;
    arg18 = 0;
    arg14 = 0;
    arg1C = 0;
    flags = 0;
    arg40 = 0;
    arg38 = 0;
    arg34 = 0;
    arg30 = 0;
    arg2C = 0;
    arg28 = 0;
    arg24 = 0;
    duration = 0.0f;
}

extern "C" void Battle_StartSupport(Battle *battle, int index, BattleActionInput input)
{
    BattleActionRequest request;
    request.input = input;
    BattleUnit_StartSupport(Battle_UnitAt(battle->units, index), request);
    BattleUnit_UpdateScript(Battle_UnitAt(battle->units, index));
}

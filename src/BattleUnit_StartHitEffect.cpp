struct BattleUnit;
struct S1 {
    char pad0[0x8];
    int sound;
    int bone;
    int effect;
    char pad14[0x4];
    int action;
    char pad1C[0x15];
    unsigned char mode;
};

extern "C" int BattleUnit_CreateEffect(int, int, int, int, int, int);
extern "C" int BattleUnit_StartAction(int, int);

extern "C" void BattleUnit_StartHitEffect(BattleUnit *battleUnit, void *p1Arg)
{
    int state = (int)battleUnit;
    S1 *p1 = (S1 *)p1Arg;
    BattleUnit_CreateEffect(state, p1->effect, p1->bone, p1->sound, p1->mode, 0);
    if (p1->action == -1) {
        return;
    }
    BattleUnit_StartAction(state, p1->action);
}

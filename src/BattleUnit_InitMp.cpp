struct BattleUnit;
extern "C" {

typedef struct S1 S1;

struct S1 {
    int actor;
};

extern int Chara_RecalcMaxMp(int, int);

extern void BattleUnit_InitMp(BattleUnit *battleUnit)
{
    S1 *p0 = (S1 *)battleUnit;
    volatile int new_var;
    int new_var2;
    int result;
    result = (new_var = p0->actor);
    new_var2 = 0x0;
    Chara_RecalcMaxMp(result, new_var2);
}
}

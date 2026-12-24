extern "C" {

typedef struct S1 S1;

struct S1 {
    int actor;
};

extern int Chara_RecalcMaxMp(int, int);

extern int BattleUnit_InitMp(S1 *p0)
{
    volatile int new_var;
    int new_var2;
    int result;
    result = (new_var = p0->actor);
    new_var2 = 0x0;
    return Chara_RecalcMaxMp(result, new_var2);
}
}

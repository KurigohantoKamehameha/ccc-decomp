struct BattleUnit;
extern "C" {
struct O;
extern void *g_Camera;
void *Battle_Get(void);
int BattleUnit_CheckCond(struct O *, int);
void GameCamera_StartShake(void *, int, int, float, float);

int BattleUnit_StartShake(BattleUnit *unit, int mode, int duration, int cond, float c, float d)
{
    int r;
    if (!Battle_Get())
        return 0;
    r = BattleUnit_CheckCond((O *)unit, cond);
    if (r)
        GameCamera_StartShake(g_Camera, mode, duration, c, d);
    return r;
}
}

struct O;
extern void *g_Camera;
void *Battle_Get(void); int BattleUnit_CheckCond(struct O *, int); void GameCamera_StartShake(void *, int, int, float, float);
int BattleUnit_StartShake(struct O *o, int a, int b, int k, float x, float y)
{
    int r;
    if (!Battle_Get()) return 0;
    r = BattleUnit_CheckCond(o, k);
    if (r) GameCamera_StartShake(g_Camera, a, b, x, y);
    return r;
}

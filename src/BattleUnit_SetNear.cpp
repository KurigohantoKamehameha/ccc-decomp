extern "C" int g_Camera;
extern "C" int BattleUnit_CheckCond();
extern "C" int Camera_SetNear(void *, float);

extern "C" int BattleUnit_SetNear(float x0, int arg1, float arg2)
{
    int ret = 0;
    int r0 = BattleUnit_CheckCond();
    if (r0 != 0) {
        Camera_SetNear(((char *)g_Camera + 80), x0);
    }
    return ret;
}

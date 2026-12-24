struct BattleUnit;
extern "C" {
extern int g_Camera;
int GameCamera_SetFov(void *, float);
void GameCamera_StartFovStep(void *, int, float);
int BattleUnit_CheckCond(...);

unsigned int BattleUnit_StartFov(float fov, BattleUnit *unit, int fovFrames, int param_4)
{
    int iVar1;
    int new_var;
    new_var = 0;
    if (fovFrames < 0) {
        return 0;
    }
    iVar1 = BattleUnit_CheckCond(unit, param_4);
    if (iVar1 != 0) {
        if (fovFrames == 0) {
            GameCamera_SetFov((void *)g_Camera, fov);
        } else {
            GameCamera_StartFovStep((void *)g_Camera, fovFrames, fov);
        }
    }
    return new_var;
}
}

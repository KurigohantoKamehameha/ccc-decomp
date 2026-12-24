extern "C" int GameCamera_SetRoll();
extern "C" int GameCamera_StepRoll(int);
extern "C" int GameCamera_BuildView(int);
extern "C" int GameCamera_SetRollNow(int p0)
{
    GameCamera_SetRoll();
    GameCamera_StepRoll(p0);
    int result = GameCamera_BuildView(p0);
    return result;
}

extern "C" int GameCamera_SetRoll();
extern "C" int GameCamera_StepRoll(int);
extern "C" int GameCamera_BuildView(int);

extern "C" int GameCamera_SetRollNow(int camera)
{
    GameCamera_SetRoll();
    GameCamera_StepRoll(camera);
    int result = GameCamera_BuildView(camera);
    return result;
}

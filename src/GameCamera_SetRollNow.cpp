extern "C" int GameCamera_SetRoll();
extern "C" int GameCamera_StepRoll(int);
extern "C" int GameCamera_BuildView(int);

extern "C" void GameCamera_SetRollNow(int camera, float arg1)
{
    GameCamera_SetRoll();
    GameCamera_StepRoll(camera);
    GameCamera_BuildView(camera);
}

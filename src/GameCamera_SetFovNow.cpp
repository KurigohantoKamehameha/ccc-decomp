extern "C" int GameCamera_SetFov();
extern "C" int GameCamera_StepFov(int);
extern "C" int Camera_BuildProjection(int);

extern "C" void GameCamera_SetFovNow(int p0, float arg1)
{
    GameCamera_SetFov();
    GameCamera_StepFov(p0);
    Camera_BuildProjection((p0 + 80));
}

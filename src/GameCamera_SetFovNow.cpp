extern "C" int GameCamera_SetFov();
extern "C" int GameCamera_StepFov(int);
extern "C" int Camera_BuildProjection(int);

extern "C" int GameCamera_SetFovNow(int p0)
{
    GameCamera_SetFov();
    GameCamera_StepFov(p0);
    int result = Camera_BuildProjection((p0 + 80));
    return result;
}

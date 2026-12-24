extern "C" int Layout_PlayMotion(int, int, int, int);
extern "C" int MyRoom_SetPhase(int, int);

extern "C" int MyRoom_StartClose(int p0)
{
    Layout_PlayMotion((p0 + 80), 0x5, 0x1, 0);
    int r1 = MyRoom_SetPhase((p0 + 272), 0x2);
    return r1;
}

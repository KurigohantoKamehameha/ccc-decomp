extern "C" int Chara_GetLevel(int);
extern "C" int Actor_CompareLevel(int p0, int actor)
{
    int ret;
    int r0 = Chara_GetLevel(actor);
    int r1 = Chara_GetLevel(p0);
    if (((r0 - r1) < 4) == 0) {
        ret = 0;
    } else {
        if (((r0 - r1) < -1) != 0) {
            ret = 2;
        } else {
            ret = 1;
        }
    }
    return ret;
}

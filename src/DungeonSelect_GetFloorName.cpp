extern "C" int DungeonSelect_GetFloor();
extern "C" int strlen(int);

extern "C" int DungeonSelect_GetFloorName(void *arg0, int arg1)
{
    int r0 = DungeonSelect_GetFloor();
    if (r0 == 0) {
        return 0;
    }
    int r1 = strlen(r0);
    if (r1 <= 0) {
        return 0;
    }
    return r0;
}

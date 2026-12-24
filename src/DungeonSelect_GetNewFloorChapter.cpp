struct S {
    char pad[0x30];
    char v[4];
};

extern "C" S *DungeonSelect_FindNewFloor(int, int, int, int);

extern "C" void *DungeonSelect_GetNewFloorChapter(int a, int b, int c, int d)
{
    S *p = DungeonSelect_FindNewFloor(a, b, c, d);
    if (!p)
        return 0;
    return p->v;
}

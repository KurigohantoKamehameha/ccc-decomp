struct S {
    char pad[0x30];
    char v[4];
};

extern "C" S *DungeonSelect_FindNewFloor(int);

extern "C" void *DungeonSelect_GetNewFloorChapter(int a)
{
    S *p = DungeonSelect_FindNewFloor(a);
    if (!p)
        return 0;
    return p->v;
}

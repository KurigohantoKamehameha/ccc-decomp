extern "C" {
int DungeonSelect_CountOpenFloors(...);
int DungeonSelect_GetFloor(...);

int DungeonSelect_GetMaxChapter(int param_1)

{
    int iVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    iVar4 = -1;
    iVar1 = DungeonSelect_CountOpenFloors(param_1);
    iVar3 = 0;
    if (iVar3 < iVar1) {
        do {
            iVar2 = DungeonSelect_GetFloor(param_1, iVar3);
            if (iVar2 != 0) {
                if (iVar4 < *(int *)(iVar2 + 0x60)) {
                    iVar4 = *(int *)(iVar2 + 0x60);
                }
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < iVar1);
    }
    return iVar4;
}
}

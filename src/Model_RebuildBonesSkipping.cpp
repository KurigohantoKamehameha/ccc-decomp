extern "C" {

int Model_GetBoneById(...);
int Model_FindBoneByName(...);
int Model_RebuildBoneTreeSkipping(...);

void Model_RebuildBonesSkipping(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    int iVar1;
    if ((((*((int *)(param_1 + 4))) != 0) && ((iVar1 = Model_GetBoneById(param_1, param_2), iVar1 != 0))) &&
        ((iVar1 = Model_FindBoneByName(param_1, iVar1), ((-1) + 1) <= iVar1))) {
        Model_RebuildBoneTreeSkipping(param_1, param_2, param_3, param_4, 0);
    }
    return;
}
}

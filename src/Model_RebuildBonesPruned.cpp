#ifdef __cplusplus
extern "C" {
#endif
int Model_GetBoneById(void *, int);
int Model_FindBoneByName(void *, int);
int Model_RebuildBoneTreePruned(void *, int, int, int);

void Model_RebuildBonesPruned(void *arg0, int arg1, int arg2, int arg3)
{
    int temp_v0;

    if ((*(int *)((char *)arg0 + 4)) != 0) {
        temp_v0 = Model_GetBoneById(arg0, arg1);
        if ((temp_v0 != 0) && (Model_FindBoneByName(arg0, temp_v0) >= 0)) {
            Model_RebuildBoneTreePruned(arg0, arg1, arg2, arg3);
        }
    }
}

#ifdef __cplusplus
}
#endif

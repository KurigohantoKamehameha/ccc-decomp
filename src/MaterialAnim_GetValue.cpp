struct ModelTexture;
extern "C" {

typedef int code(...);

int MaterialAnim_FindKey(float, void *, int, void *);
int MaterialAnim_FindTrack(...);

unsigned int MaterialAnim_GetValue(float param_1, ModelTexture *modelTexture, ModelTexture *modelTexture2, unsigned int *param_4)
{
    int iVar1;
    int local_20;

    if ((*((int *)modelTexture) != 0) && (*(int *)(*((int *)modelTexture) + 0x10) != 0)) {
        local_20 = 0;
        iVar1 = MaterialAnim_FindTrack((int *)modelTexture, modelTexture2);
        if ((iVar1 != -1) && (iVar1 < *(int *)(*((int *)modelTexture) + 4))) {
            MaterialAnim_FindKey(param_1, (int *)modelTexture, iVar1, &local_20);
            if (local_20 != 0) {
                *param_4 = *(unsigned int *)(*(int *)(*((int *)modelTexture) + 0x10) + *(short *)(local_20 + 4) * 0x30 + 0x20);
                return 1;
            }
        }
    }
    return 0;
}
}

extern "C" {
typedef unsigned int undefined4;
int MovieVideo_GetFreeCount(...);

void MovieVideo_GetWriteBuffer(void *param_1, undefined4 *param_2)
{
    int iVar1;
    iVar1 = MovieVideo_GetFreeCount(param_1);
    if (!(iVar1 < 1)) {
        *param_2 = *((undefined4 *)((*((int *)(((int)param_1) + 8))) + ((*((int *)(((int)param_1) + 0x14))) * 4)));
    } else {
        *param_2 = 0;
        if (!param_2) {
        }
    }
    return;
}
}

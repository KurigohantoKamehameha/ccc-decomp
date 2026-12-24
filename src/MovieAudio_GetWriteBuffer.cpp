extern "C" {
typedef unsigned int undefined4;
int MovieAudio_GetFreeCount(...);

void MovieAudio_GetWriteBuffer(void *param_1, undefined4 *param_2)
{
    int iVar1;
    iVar1 = MovieAudio_GetFreeCount(param_1);
    if (!(iVar1 < 1)) {
        *param_2 = *((undefined4 *)((*((int *)(((int)param_1) + 4))) + ((*((int *)(((int)param_1) + 0xc))) * 4)));
    } else {
        goto dummy_label_317092;
    dummy_label_317092:;
        *param_2 = 0;
    }
    goto dummy_label_379181;
dummy_label_379181:;
    return;
}
}

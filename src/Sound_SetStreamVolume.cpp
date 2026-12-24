extern "C" {

int Sound_IsStreamPlaying(void *, int);
void Sound_ApplyStreamVolume(void *, int, int);

void Sound_SetStreamVolume(int arg0, int arg1, int arg2, int arg3)
{
    void *temp_a0;
    if ((Sound_IsStreamPlaying((void *)arg0, arg1) != 0) &&
        ((temp_a0 = (void *)(arg0 + (arg1 * 0x10)), (*((int *)(((signed char *)temp_a0) + 0x84))) == 2))) {
        if (1) {
        }
        if (!(arg2 != 0)) {
            Sound_ApplyStreamVolume((void *)arg0, arg1, arg3);
        } else {
            *((int *)(((signed char *)temp_a0) + 0x84)) = 3;
            *((float *)(((signed char *)temp_a0) + 0x88)) = 0.0f;
            *((float *)(((signed char *)temp_a0) + 0x8C)) = (float)(1.0f / ((float)arg2));
            *((int *)(((signed char *)temp_a0) + 0x90)) = (int)(((float)arg3) * 0.25f);
        }
    }
}
}

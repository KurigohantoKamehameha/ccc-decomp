extern "C" {

void Model_SetMeshVisible(void *, int, int);
int Model_BuildBindPose(void *);
extern int D_FF9B9B9B;

void Model_ResetPlayback(void *arg0)
{
    long new_var;
    if ((*((int *)(((signed char *)arg0) + 4))) != 0) {
        *((signed char *)(((signed char *)arg0) + 0x1C0)) = 0;
        *((float *)(((signed char *)arg0) + 0x10C)) = 0.0f;
        *((float *)(((signed char *)arg0) + 0x14C)) = 0.0f;
        *((float *)(((signed char *)arg0) + 0x1A4)) = 0.0f;
        *((float *)(((signed char *)arg0) + 0x1B4)) = 0.0f;
        *((signed char *)(((signed char *)arg0) + 0x1C1)) = 0;
        *((signed char *)(((signed char *)arg0) + 0x1C2)) = 0;
        *((signed char *)(((signed char *)arg0) + 0x1C3)) = 0;
        *((float *)(((signed char *)arg0) + 0x128)) = 0.0f;
        *((float *)(((signed char *)arg0) + 0x12C)) = 0.0f;
        *((int **)(((signed char *)arg0) + 0x1E0)) = &D_FF9B9B9B;
        new_var = 0xFF;
        *((signed char *)(((signed char *)arg0) + 0x144)) = new_var;
        *((int *)(((signed char *)arg0) + 0)) = (int)((*((int *)(((signed char *)arg0) + 0))) | 0x40);
        Model_SetMeshVisible(arg0, 0, 1);
        Model_BuildBindPose(arg0);
    }
}
}

struct A { int f0; int f4; int a[8]; int b[8]; };
extern struct A g_InfoMatrixFiles;
extern float g_InfoMatrixTextSize[2]; extern float g_DefaultTextSize;
void InfoMatrix_StaticInit(void)
{
    int i;
    g_InfoMatrixFiles.f0 = 0;
    g_InfoMatrixFiles.f4 = 0;
    for (i = 0; i < 8; i++) {
        g_InfoMatrixFiles.a[i] = 0;
        g_InfoMatrixFiles.b[i] = 0;
    }
    g_InfoMatrixTextSize[0] = g_DefaultTextSize;
    g_InfoMatrixTextSize[1] = g_DefaultTextSize;
}

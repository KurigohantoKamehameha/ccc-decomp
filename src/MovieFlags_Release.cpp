extern "C" {
int sceKernelDeleteMutex(int);

int MovieFlags_Release(int *m)
{
    int r = 0;
    if (m[0] > 0) {
        sceKernelDeleteMutex(m[0]);
        m[0] = 0;
    }
    m[1] = 0;
    return r;
}
}

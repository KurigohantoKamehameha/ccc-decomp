extern int D_08AF0CF4;
int sceKernelFreePartitionMemory(int);

void Crt_FreeHeap(void)
{
    if (D_08AF0CF4) {
        sceKernelFreePartitionMemory(D_08AF0CF4);
        D_08AF0CF4 = 0;
    }
}

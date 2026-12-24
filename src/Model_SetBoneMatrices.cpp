extern "C" {
struct O {
    char p[0x130];
    float (*bones)[16];
};

extern int *g_RenderQueue;
void sceVfpuMemcpy(void *, const void *, int);
void sceGuBoneMatrix(unsigned int, const float *);

void Model_SetBoneMatrices(void *o, unsigned char rec, int *idx, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        float *m = ((O *)o)->bones[idx[i]];
        if (rec) {
            int *c = (int *)*g_RenderQueue;
            c[0] = 0xB;
            c[1] = i;
            sceVfpuMemcpy(c + 4, m, 0x40);
            *g_RenderQueue += 0x50;
            *(int *)*g_RenderQueue = 0;
        } else
            sceGuBoneMatrix(i, m);
    }
}
}

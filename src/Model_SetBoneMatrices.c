struct O { char p[0x130]; float (*bones)[16]; };
extern int *D_08B64DE0;
void sceVfpuMemcpy(void *, const void *, int);
void sceGuBoneMatrix(unsigned int, const float *);
void Model_SetBoneMatrices(struct O *o, unsigned char rec, int *idx, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        float *m = o->bones[idx[i]];
        if (rec) { int *c = (int *)*D_08B64DE0; c[0] = 0xB; c[1] = i; sceVfpuMemcpy(c + 4, m, 0x40); *D_08B64DE0 += 0x50; *(int *)*D_08B64DE0 = 0; }
        else sceGuBoneMatrix(i, m);
    }
}

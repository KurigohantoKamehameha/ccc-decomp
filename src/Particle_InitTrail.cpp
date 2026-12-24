extern "C" {
typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef unsigned char byte;
int Trail_New(...);
int sceVfpuMemcpy(...);

void Particle_InitTrail(int param_1)
{
    undefined4 uVar1;
    int new_var;
    undefined1 auStack_20[12];
    new_var = 0x1e;
    *((byte *)(param_1 + 0x23c)) = (*((char *)(param_1 + 0x23c))) | 8;
    if (1) {
        sceVfpuMemcpy(auStack_20, param_1 + 0xb4, 0xc);
        uVar1 = Trail_New(new_var, auStack_20);
        *((int *)(param_1 + 0x1a4)) = uVar1;
        return;
    }
}
}

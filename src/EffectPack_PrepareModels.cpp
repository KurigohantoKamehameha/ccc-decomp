extern "C" {
typedef unsigned char byte;
typedef unsigned int uint;
int EffectModel_Prepare(...);

void EffectPack_PrepareModels(int param_1)
{
    byte bVar1;
    void *p0;
    int iVar2;
    int new_var;
    if (param_1 != 0) {
        bVar1 = *((byte *)(param_1 + 0x20));
        new_var = (new_var < ((int)((uint)bVar1))) * 0;
        new_var = new_var;
        iVar2 = new_var;
        if (new_var < bVar1) {
            do {
                p0 = *((void **)((*((int *)(param_1 + 0x10))) + iVar2));
                if (p0 != ((void *)0x0)) {
                    EffectModel_Prepare(p0);
                }
                new_var = new_var + 1;
                iVar2 = iVar2 + 4;
            } while (new_var < ((int)((uint)bVar1)));
        }
    }
    return;
}
}

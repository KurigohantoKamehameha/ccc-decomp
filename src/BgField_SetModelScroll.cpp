extern "C" {
typedef unsigned int uint;
void Model_SetUvAnimSpeed(void *, float);
void Model_SetColorAnimSpeed(void *, float);
void Model_SetMaterialAnimSpeed(void *, float);

void BgField_SetModelScroll(float param_1, int param_2, int param_3)
{
    uint *puVar1;
    uint *p0;
    puVar1 = (uint *)((*((int *)(param_2 + 8))) + (param_3 * 0x6c0));
    if ((puVar1 != ((uint *)0x0)) && ((p0, ((*puVar1) & 1) != 0))) {
        Model_SetUvAnimSpeed(puVar1 + 4, param_1);
        Model_SetColorAnimSpeed(puVar1 + 4, param_1);
        Model_SetMaterialAnimSpeed(puVar1 + 4, param_1);
    }
    return;
}
}

extern "C" {

void Model_SetUvAnimSpeed(void *, float);
void Model_SetColorAnimSpeed(void *, float);
void Model_SetMaterialAnimSpeed(void *, float);

void BgField_SetModelScroll(float param_1, int param_2, int param_3)
{
    unsigned int *puVar1;
    unsigned int *p0;
    puVar1 = (unsigned int *)((*((int *)(param_2 + 8))) + (param_3 * 0x6c0));
    if ((puVar1 != ((unsigned int *)0x0)) && ((p0, ((*puVar1) & 1) != 0))) {
        Model_SetUvAnimSpeed(puVar1 + 4, param_1);
        Model_SetColorAnimSpeed(puVar1 + 4, param_1);
        Model_SetMaterialAnimSpeed(puVar1 + 4, param_1);
    }
    return;
}
}

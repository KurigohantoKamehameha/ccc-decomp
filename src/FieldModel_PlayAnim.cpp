extern "C" {
int Model_AddMotion(...);
void Model_PlayMotion(
    float param_1, unsigned int *param_2, int param_3, int param_4, unsigned char param_5, char param_6);

void FieldModel_PlayAnim(int *param_1, int param_2, int param_3)

{
    unsigned int *puVar1;

    puVar1 = (unsigned int *)(*param_1 + param_2 * 0x240);
    Model_AddMotion((int)puVar1, param_1[0x19] + param_3 * 8);
    Model_PlayMotion(0.0, puVar1, 0, 0, 1, '\0');
    return;
}
}

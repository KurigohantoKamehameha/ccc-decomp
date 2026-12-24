typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char bool;
typedef int code();
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;
int Model_AddMotion();
void Model_PlayMotion(float param_1, uint *param_2, int param_3, int param_4, undefined1 param_5, char param_6);

void FieldModel_PlayAnim(int *param_1, int param_2, int param_3)

{
    uint *puVar1;

    puVar1 = (uint *)(*param_1 + param_2 * 0x240);
    Model_AddMotion((int)puVar1, param_1[0x19] + param_3 * 8);
    Model_PlayMotion(0.0, puVar1, 0, 0, 1, '\0');
    return;
}

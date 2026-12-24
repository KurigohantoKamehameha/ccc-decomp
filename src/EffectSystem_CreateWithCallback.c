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
int EffectName_FromId();
int EffectSystem_CreateByName();

void *EffectSystem_CreateWithCallback(uint param_1, int param_2, undefined *param_3)

{
    char *pcVar1;
    void *pvVar2;

    pcVar1 = (char *)EffectName_FromId(param_1);
    pvVar2 = EffectSystem_CreateByName(pcVar1, param_2);
    if (pvVar2 != (void *)0x0) {
        *(uint *)((int)pvVar2 + 0x160) = param_1;
    }
    if (param_3 != (undefined *)0x0) {
        (*(code *)param_3)(pvVar2);
    }
    return pvVar2;
}

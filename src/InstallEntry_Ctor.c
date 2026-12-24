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
int memset();
int memcpy();
int strlen();

void *InstallEntry_Ctor(void *param_1, char *param_2, unsigned char param_3)

{
    size_t sVar1;

    memset(param_1, 0, 0x10);
    if (param_2 != (char *)0x0) {
        sVar1 = strlen(param_2);
        if ((int)sVar1 > 0xc) {
            return param_1;
        }
        memcpy(param_1, param_2, 0xc);
    }
    *(bool *)((int)param_1 + 0xd) = param_3 != '\0';
    return param_1;
}

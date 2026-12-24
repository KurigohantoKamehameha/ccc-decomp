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
int Model_ResetPlayback();

int FieldModel_AcquireInstance(int *param_1)

{
    int iVar1;
    int iVar2;
    int iVar3;

    iVar1 = 0;
    if (iVar1 < param_1[0x125]) {
        iVar2 = *param_1;
        iVar3 = 0;
        do {
            iVar1 = iVar1 + 1;
            if (*(char *)(iVar2 + 0x230) == '\0') {
                *(undefined1 *)(iVar2 + 0x230) = 1;
                Model_ResetPlayback((void *)(*param_1 + iVar3));
                return *param_1 + iVar3;
            }
            iVar3 = iVar3 + 0x240;
            iVar2 = iVar2 + 0x240;
        } while (iVar1 < param_1[0x125]);
    }
    return 0;
}

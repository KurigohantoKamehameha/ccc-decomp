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
typedef unsigned short word;
typedef unsigned int dword;
int strcmp(char *, char *);

char *Model_FindMesh(int param_1, char *param_2)

{
    int iVar1;
    char *__s1;
    int iVar2;
    int iVar3;

    iVar1 = *(int *)(param_1 + 4);
    if (iVar1 != 0) {
        iVar3 = 0;
        iVar2 = 0;
        if (iVar3 < *(int *)(iVar1 + 0x18)) {
            do {
                __s1 = (char *)(*(int *)(iVar1 + 0x1c) + iVar2);
                iVar1 = strcmp(__s1, param_2);
                if (iVar1 == 0) {
                    return __s1;
                }
                iVar1 = *(int *)(param_1 + 4);
                iVar3 = iVar3 + 1;
                iVar2 = iVar2 + 0x38;
            } while (iVar3 < *(int *)(iVar1 + 0x18));
        }
    }
    return (char *)0x0;
}

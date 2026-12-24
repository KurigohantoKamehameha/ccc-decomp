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
extern int g_Choice;
char *strcpy(char *, char *);

void Choice_SetItem(int param_1, char *param_2, undefined1 param_3)

{
    if (g_Choice != 0) {
        strcpy((char *)(g_Choice + param_1 * 0x40 + 0xc0), param_2);
        *(undefined1 *)(g_Choice + param_1 + 0x280) = param_3;
    }
    return;
}

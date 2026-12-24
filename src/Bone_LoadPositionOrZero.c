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
int Bone_LoadPosition();
void *Vfpu_Vec3Set(void *p0, float p1, float p2, float p3);

undefined4 Bone_LoadPositionOrZero(void *param_1, int param_2, int param_3)

{
    Vfpu_Vec3Set(param_1, 0.0, 0.0, 0.0);
    Bone_LoadPosition((int)param_1, param_2, param_3);
    return 1;
}

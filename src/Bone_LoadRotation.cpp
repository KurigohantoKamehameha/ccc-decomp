extern "C" int Vfpu_Mat4Identity(int);
extern "C" int Bone_GetRotation(int, int, int);

extern "C" int Bone_LoadRotation(void *p0, int p1, int p2)
{
    Vfpu_Mat4Identity((int)p0);
    Bone_GetRotation(p1, (int)p0, p2);
    return 0x1;
}

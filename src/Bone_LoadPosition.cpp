extern "C" int Bone_GetPosition(int, int, int, int);

extern "C" int Bone_LoadPosition(int p0, int p1, int p2)
{
    Bone_GetPosition(p1, p0, p2, p0);
    return 0x1;
}

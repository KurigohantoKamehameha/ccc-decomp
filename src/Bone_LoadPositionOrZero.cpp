extern "C" {
int Bone_LoadPosition(...);
void *Vfpu_Vec3Set(void *p0, float p1, float p2, float p3);

unsigned int Bone_LoadPositionOrZero(void *param_1, int param_2, int param_3)

{
    Vfpu_Vec3Set(param_1, 0.0, 0.0, 0.0);
    Bone_LoadPosition((int)param_1, param_2, param_3);
    return 1;
}
}

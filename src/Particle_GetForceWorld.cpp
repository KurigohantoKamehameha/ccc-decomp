extern "C" int Vfpu_Vec3Scale(int, int, int);

extern "C" int Particle_GetForceWorld(int p0, int p1)
{
    int r0 = Vfpu_Vec3Scale(p1, (p0 + 376), (p0 + 376));
    return r0;
}

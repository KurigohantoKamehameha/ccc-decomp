struct Vec3;
extern "C" int Vfpu_Vec3Scale(int, int, int);

extern "C" void Particle_GetForceWorld(int p0, Vec3 *p1, float arg2)
{
    Vfpu_Vec3Scale((int)p1, (p0 + 376), (p0 + 376));
}

struct M { float m[16]; };
void sceVfpuMatrix4RotY(struct M *, struct M *, float); void sceVfpuMatrix4RotX(struct M *, struct M *, float); void sceVfpuMatrix4RotZ(struct M *, struct M *, float); void Vfpu_Mat4Mul(struct M *, struct M *, struct M *);
struct M *func_08947140(struct M *out, struct M *in, float x, float y, float z){ struct M mx, my, mz, t1, t2; sceVfpuMatrix4RotY(&my, 0, y); sceVfpuMatrix4RotX(&mx, 0, x); sceVfpuMatrix4RotZ(&mz, 0, z); Vfpu_Mat4Mul(&t1, &my, &mx); Vfpu_Mat4Mul(&t2, &t1, &mz); Vfpu_Mat4Mul(out, in, &t2); return out; }

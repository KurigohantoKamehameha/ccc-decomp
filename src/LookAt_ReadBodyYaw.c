struct O { int a; int f4; char p[0x6C - 8]; float f6C; float f70; };
int Model_FindBoneIndex(int, int); void Model_GetBoneWorldMatrix(int, int, float *); float Mat4_GetYaw(float *);
void LookAt_ReadBodyYaw(struct O *o){ float m[16]; int k = Model_FindBoneIndex(o->f4, 2); Model_GetBoneWorldMatrix(o->f4, k, m); o->f6C = Mat4_GetYaw(m) * 57.29578f; o->f70 = 0.0f; }

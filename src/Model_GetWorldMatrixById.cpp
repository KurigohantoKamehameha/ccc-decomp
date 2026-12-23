struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
struct E24 { int w[6]; };
struct E64 { int w[16]; };
struct O { unsigned int f0; Skel* f4; char pad8[0x30 - 8]; float f30; char pad34[0x134 - 0x34]; E64* f134; O* f138; unsigned char b13C; char p13d[3]; E24* f140; char pad144[0x210 - 0x144]; E16* f210; };
extern "C" int Model_FindBone(O*, int);
extern "C" void Model_GetBoneWorldMatrix(O*, int, int);
extern "C" void Model_GetWorldMatrixById(O* o, int id, int x){ if (o->f4) Model_GetBoneWorldMatrix(o, Model_FindBone(o, id), x); }

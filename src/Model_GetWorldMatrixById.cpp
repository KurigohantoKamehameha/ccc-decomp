#include "game/model.h"

struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
struct E24 { int w[6]; };
struct E64 { int w[16]; };

extern "C" int Model_FindBone(Model*, int);
extern "C" void Model_GetBoneWorldMatrix(Model*, int, int);
extern "C" void Model_GetWorldMatrixById(Model* o, int id, int x){ if (o->data) Model_GetBoneWorldMatrix(o, Model_FindBone(o, id), x); }

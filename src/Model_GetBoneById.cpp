#include "game/model.h"

struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
struct E24 { int w[6]; };
struct E64 { int w[16]; };

extern "C" int Model_FindBone(Model*, int);
extern "C" Bone* Model_GetBone(Model*, int);
extern "C" Bone* Model_GetBoneById(Model* o, int id){ return Model_GetBone(o, Model_FindBone(o, id)); }

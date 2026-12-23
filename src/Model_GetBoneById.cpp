#include "game/model.h"

struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
extern "C" int Model_FindBone(Model*, int);
extern "C" Bone* Model_GetBone(Model*, int);
extern "C" Bone* Model_GetBoneById(Model* o, int id){ return Model_GetBone(o, Model_FindBone(o, id)); }

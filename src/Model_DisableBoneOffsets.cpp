struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
struct E24 { int w[6]; };
struct E64 { int w[16]; };
struct O { unsigned int flags; Skel* data; char pad8[0x30 - 8]; float scale; char pad34[0x134 - 0x34]; E64* boneMatrices; O* baseModel; unsigned char useBoneOffsets; char p13d[3]; E24* textures; char pad144[0x210 - 0x144]; E16* materials; };
extern "C" void Model_DisableBoneOffsets(O* o){ o->useBoneOffsets = 0; }

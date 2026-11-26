/* 0x08986900 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
typedef unsigned long long u64;
#define BE32(p) (((p)[0] << 24) | ((p)[1] << 16) | ((p)[2] << 8) | (p)[3])
#define BE64(p) (((u64)(p)[0] << 56) | ((u64)(p)[1] << 48) | ((u64)(p)[2] << 40) | ((u64)(p)[3] << 32) | ((u64)(p)[4] << 24) | ((u64)(p)[5] << 16) | ((u64)(p)[6] << 8) | (u64)(p)[7])
struct T { char p[0x1C]; char* f1C; char* f20; };
struct V { unsigned char type; char pad[7]; union { unsigned char b; unsigned short h; unsigned int w; u64 l; struct { char* ptr; unsigned int size; } d; struct { u64 a, b; } q; float f; double dd; } v; };
void func_08986900(struct T* t, const unsigned char* p, int type, struct V* out){
 unsigned int off;
 out->type = type;
 switch (type){
 case 0: case 1: out->v.b = p[0]; break;
 case 2: case 3: out->v.h = (p[0] << 8) | p[1]; break;
 case 4: case 5: out->v.w = BE32(p); break;
 case 6: case 7: out->v.l = BE64(p); break;
 case 8: { union { unsigned int i; float f; } u; u.i = BE32(p); out->v.f = u.f; } break;
 case 9: { union { u64 i; double d; } u; u.i = BE64(p); out->v.dd = u.d; } break;
 case 10: off = BE32(p); if (off == 0) out->v.d.ptr = 0; else out->v.d.ptr = t->f1C + off; break;
 case 11: out->v.d.ptr = t->f20 + BE32(p); out->v.d.size = BE32(p + 4); break;
 case 12: out->v.q.a = BE64(p); out->v.q.b = BE64(p + 8); break;
 case 13: break;
 } }

/* 0x089986F8 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
typedef struct { float x, y; } V2; typedef struct { float x, y, z; } V3; typedef struct { float x, y, z, w; } V4;
V2* func_089986F8(V2* r, const V2* a, const V2* b, float t){ r->x = a->x + t * (b->x - a->x); r->y = a->y + t * (b->y - a->y); return r; }

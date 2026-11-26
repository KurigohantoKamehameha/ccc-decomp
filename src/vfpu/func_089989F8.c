/* 0x089989F8 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
typedef struct { float x, y; } V2; typedef struct { float x, y, z; } V3; typedef struct { float x, y, z, w; } V4;
V4* func_089989F8(V4* v, float x, float y, float z, float w){ v->x = x; v->y = y; v->z = z; v->w = w; return v; }

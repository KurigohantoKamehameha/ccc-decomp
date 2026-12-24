typedef struct { float x, y; } V2; typedef struct { float x, y, z; } V3; typedef struct { float x, y, z, w; } V4;
V4* Vfpu_Vec4Set(V4* v, float x, float y, float z, float w){ v->x = x; v->y = y; v->z = z; v->w = w; return v; }

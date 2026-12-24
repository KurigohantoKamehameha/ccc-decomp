typedef struct { float x, y; } V2; typedef struct { float x, y, z; } V3; typedef struct { float x, y, z, w; } V4;
V3* Vfpu_Vec3Set(V3* v, float x, float y, float z){ v->x = x; v->y = y; v->z = z; return v; }

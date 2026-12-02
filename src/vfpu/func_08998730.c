typedef struct { float x, y; } V2; typedef struct { float x, y, z; } V3; typedef struct { float x, y, z, w; } V4;
V2* func_08998730(V2* r, const V2* a, float t){ r->x = a->x * t; r->y = a->y * t; return r; }

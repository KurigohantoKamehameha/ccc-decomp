typedef struct { float x, y; } V2; typedef struct { float x, y, z; } V3; typedef struct { float x, y, z, w; } V4;
V2* func_089986A8(V2* r, const V2* a, const V2* b){ r->x = a->x + b->x; r->y = a->y + b->y; return r; }

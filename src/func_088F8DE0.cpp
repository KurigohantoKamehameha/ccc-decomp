struct Vec4 { float x, y, z; int w; };
struct Ring { Vec4 buf[32]; int idx; int pad[3]; int count; };
extern "C" void func_088F8DE0(Ring* r, const Vec4* v){ r->buf[r->idx] = *v; r->idx++; r->idx &= 0x1F; r->count++; if (r->count > 32) r->count = 32; }

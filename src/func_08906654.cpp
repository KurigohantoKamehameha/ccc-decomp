/* 0x08906654 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Signed distance of a point from a plane (n . p + d) / |n|. */
struct V { float x, y, z, w; };
extern "C" float sqrtf(float);
extern "C" float func_08906654(const V* p, const V* n){ return (n->x * p->x + n->y * p->y + n->z * p->z + n->w) / sqrtf(n->x * n->x + n->y * n->y + n->z * n->z); }

struct Vec3 {
    float x, y, z;
};
struct __attribute__((aligned(16))) Vec4 {
    float x, y, z, w;
};
struct Vert24 {
    float u, v;
    unsigned int col;
    float x, y, z;
};
void *sceGuGetMemory(int);
float func_08988E4C(float);
float func_08988F74(float);
void func_08998BD4(struct Vec4 *, void *, struct Vec4 *);
void sceGuDrawArray(int, int, int, void *, void *);
void func_088F8FE4(void *a0, struct Vec3 *a1, int segs, unsigned int centerCol, unsigned int edgeCol, float radius) {
    float theta = 0.0f;
    struct Vert24 *v = (struct Vert24 *)sceGuGetMemory((segs + 2) * sizeof(struct Vert24));
    float da;
    int i;
    v[0].col = centerCol;
    v[0].u = theta;
    v[0].v = theta;
    v[0].x = a1->x;
    v[0].y = a1->y;
    v[0].z = a1->z;
    da = 360.0f / (float)segs;
    for (i = segs + 1; i > 0; i--) {
        struct Vec4 pt;
        float rad = theta * 0.017453292f;
        pt.x = func_08988E4C(rad) * radius;
        pt.y = 0.0f;
        pt.z = func_08988F74(rad) * radius;
        pt.w = 1.0f;
        if (a0) {
            func_08998BD4(&pt, a0, &pt);
        }
        v[i].x = pt.x + a1->x;
        v[i].y = pt.y + a1->y;
        v[i].z = pt.z + a1->z;
        v[i].col = edgeCol;
        v[i].u = 0.0f;
        v[i].v = 0.0f;
        theta = da + theta;
    }
    sceGuDrawArray(5, 0x19F, segs + 2, 0, v);
}

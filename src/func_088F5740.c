struct Vec3 {
    float x, y, z;
};
struct __attribute__((aligned(16))) Vec4 {
    float x, y, z, w;
};
struct Plane {
    float a, b, c, d;
};
void func_088F5258(struct Vec4 *, void *, int);
int func_088F4E08(struct Vec4 *, struct Vec3 *, struct Vec4 *, struct Vec4 *, int, float);
int func_088F5740(struct Vec3 *a0, struct Plane *a1, void *a2, int a3, float f0) {
    float dists[6];
    struct Vec4 normal;
    struct Vec4 verts[4];
    struct Vec4 hit;
    int i, cnt;
    cnt = 0;
    if (a3) {
        for (i = 0; i < 6; i++) {
            dists[i] = a1[i].a * a0->x + a1[i].b * a0->y + a1[i].c * a0->z + a1[i].d;
            if (dists[i] >= 0.0f) {
                cnt++;
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            dists[i] = a1[i].a * a0->x + a1[i].b * a0->y + a1[i].c * a0->z + a1[i].d;
            if (dists[i] <= 0.0f) {
                cnt++;
            }
        }
    }
    if (cnt == 6) {
        for (i = 0; i < 6; i++) {
            if (dists[i] < f0) {
                return 2;
            }
        }
        return 1;
    }
    for (i = 0; i < 6; i++) {
        normal.x = a1[i].a;
        normal.y = a1[i].b;
        normal.z = a1[i].c;
        func_088F5258(verts, a2, i);
        if (func_088F4E08(&hit, a0, verts, &normal, 4, f0)) {
            return 3;
        }
    }
    return 0;
}

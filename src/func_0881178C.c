typedef struct { float x, y, z; } Vec;
extern float func_0890FCA0(float, float, float);
extern float func_0890FC7C(float, float, float);
void func_0881178C(int mode, const Vec *a, const Vec *b, int unused, float *out)
{
    switch (mode) {
    case 0:
        *out = func_0890FCA0(a->x - b->x, a->y - b->y, a->z - b->z);
        break;
    case 1:
        *out = func_0890FC7C(a->x - b->x, a->y - b->y, a->z - b->z);
        break;
    }
}

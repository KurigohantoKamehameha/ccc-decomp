typedef struct { float x,y,z,w; } Vec;
typedef struct { float m[16]; } Mat;
extern void func_088FC820(void *, Vec *, float *);
extern void func_088FCBF0(void *, void *, Mat *);
extern void func_088F3584(void *, Vec *, float);
void func_0882C85C(char *s, void *actor)
{
    Vec pos;
    Mat mat;
    float scale;
    void *dst = s + 0x50;
    func_088FC820(actor, &pos, &scale);
    scale *= 0.1f;
    pos.x *= 0.1f;
    pos.y *= 0.1f;
    pos.z *= 0.1f;
    func_088FCBF0(actor, 0, &mat);
    pos.x += mat.m[12];
    pos.y += mat.m[13];
    pos.z += mat.m[14];
    func_088F3584(dst, &pos, scale);
}

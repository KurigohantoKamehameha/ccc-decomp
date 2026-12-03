typedef struct O { char p[0x1B0]; void *anim; float t; float speed; float scale; char p1C0[3]; unsigned char stop; } O;
extern int D_089BE5A8;
extern float func_0890A884(void *);
extern int func_0890AAFC(void *, int);
void func_088FBE50(O *o)
{
    float len;
    if (o->anim && !o->stop) {
        o->t += o->speed * o->scale;
        len = func_0890A884(o->anim);
        if (len < o->t) {
            if (!func_0890AAFC(o->anim, D_089BE5A8)) len = 0.0f;
            o->t = len;
        }
    }
}

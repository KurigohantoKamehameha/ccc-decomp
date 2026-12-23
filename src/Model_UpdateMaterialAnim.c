typedef struct O { char p[0x1B0]; void *anim; float t; float speed; float scale; char p1C0[3]; unsigned char stop; } O;
extern int D_089BE5A8;
extern float MaterialAnim_GetLength(void *);
extern int MaterialAnim_HasFlag(void *, int);
void Model_UpdateMaterialAnim(O *o)
{
    float len;
    if (o->anim && !o->stop) {
        o->t += o->speed * o->scale;
        len = MaterialAnim_GetLength(o->anim);
        if (len < o->t) {
            if (!MaterialAnim_HasFlag(o->anim, D_089BE5A8)) len = 0.0f;
            o->t = len;
        }
    }
}

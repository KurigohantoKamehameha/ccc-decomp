typedef struct V3 { float x, y, z; } V3;
typedef struct Key { int t; float v; } Key;
typedef struct Track { int end; int n; Key *keys; } Track;
void func_088F1D30(V3 *out, Track *tr, float t)
{
    float v[3];
    Key *next = 0;
    int c;
    Track *p;
    float *o;
    v[2] = 0.0f;
    v[1] = 0.0f;
    v[0] = 0.0f;
    if (tr) {
        for (c = 0, p = tr, o = v; c < 3; c++, p++, o++) {
            float time = t;
            Key *prev = 0;
            int i;
            if ((float)p->end < time)
                time = (float)p->end;
            for (i = 0; i < p->n; i++) {
                if ((float)p->keys[i].t > time) {
                    next = &p->keys[i];
                    break;
                }
                prev = &p->keys[i];
            }
            if (!prev)
                prev = next;
            else if (!next)
                next = prev;
            if (prev && next) {
                float d = (float)(next->t - prev->t);
                if (d == 0.0f)
                    d = 1.0f;
                *o = prev->v + (next->v - prev->v) / d * (time - (float)prev->t);
            }
        }
    }
    out->x = v[0] * 0.01f;
    out->y = v[1] * 0.01f;
    out->z = v[2] * 0.01f;
}

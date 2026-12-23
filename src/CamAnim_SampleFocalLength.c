typedef struct P { int key; float val; } P;
typedef struct T { int max; int n; P *p; } T;
float CamAnim_SampleFocalLength(T *t, float x)
{
    P *lo = 0, *hi = 0;
    float r = 35.0f;
    int i;
    if (t) {
        if (t->max < x) x = t->max;
        for (i = 0; i < t->n; i++) {
            if (!(t->p[i].key <= x)) { hi = &t->p[i]; break; }
            lo = &t->p[i];
        }
        if (!lo) lo = hi;
        else if (!hi) hi = lo;
        if (lo && hi) {
            float d = hi->key - lo->key;
            if (d == 0.0f) d = 1.0f;
            r = lo->val + (hi->val - lo->val) / d * (x - lo->key);
        }
    }
    return r;
}

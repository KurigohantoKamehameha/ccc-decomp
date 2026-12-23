typedef struct O { char p[0xB0]; float inStart; float inRate; float outEnd; float outRate; char q[0x14]; signed char flags; } O;
void Emitter_ApplyDepthFade(O *o, float t, unsigned char *a)
{
    signed char f = o->flags;
    if ((f & 0x40) && t <= 0.0f && t > o->inStart) {
        float k = 1.0f - (t - o->inStart) * o->inRate;
        if (k <= 0.0f) k = 0.0f;
        *a = *a * k;
    } else if ((f & 0x80) && t < o->outEnd) {
        float k = 1.0f - (o->outEnd - t) * o->outRate;
        if (k <= 0.0f) k = 0.0f;
        *a = *a * k;
    }
}

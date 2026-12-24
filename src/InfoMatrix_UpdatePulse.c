struct O { char p[0x214]; float f214; float f218; };
void InfoMatrix_UpdatePulse(struct O *o)
{
    float v;
    o->f214 += o->f218;
    v = o->f214;
    if (!(v < 255.0f)) {
        o->f218 = -o->f218;
        o->f214 = 255.0f;
    } else if (v <= 0.0f) {
        o->f218 = -o->f218;
        o->f214 = 0.0f;
    }
}

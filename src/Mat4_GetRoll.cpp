struct V4 {
    float v[4];

    const float &x() const { return v[0]; }

    const float &y() const { return v[1]; }

    const float &z() const { return v[2]; }
};

struct M {
    V4 r[4];

    const V4 &row(int i) const { return r[i]; }
};

extern "C" float sceVfpuScalarAtan2(float, float);

extern "C" float Mat4_GetRoll(void *m)
{
    float v = ((M *)m)->row(1).z() * ((M *)m)->row(2).y();
    if (v != 1.0f && v != -1.0f) {
        const float &a = ((M *)m)->row(0).y();
        return sceVfpuScalarAtan2(a, ((M *)m)->row(1).y());
    }
    return 0.0f;
}

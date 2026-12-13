struct V4 { float v[4]; const float &x() const { return v[0]; } const float &y() const { return v[1]; } const float &z() const { return v[2]; } };
struct M { V4 r[4]; const V4 &row(int i) const { return r[i]; } };
extern "C" float sceVfpuScalarAtan2(float, float);
extern "C" float func_08999498(float);
extern "C" float func_089194FC(M *m)
{
    float r;
    float v = m->row(1).z() * m->row(2).y();
    if (v != 1.0f && v != -1.0f)
        r = sceVfpuScalarAtan2(-m->row(2).y(), func_08999498(m->row(2).x() * m->row(2).x() + m->row(2).z() * m->row(2).z()));
    else
        r = m->row(2).y() * -1.5707964f;
    return r;
}

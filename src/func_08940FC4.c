struct V { float x, y, z; };
float func_08946C30(void); float func_089469F0(float); float func_08999448(float); float func_08999470(float);
void func_08940FC4(struct V *out, float *len){ float r = func_089469F0(func_08946C30() * 360.0f); out->x = func_08999448(r) * *len; out->y = 0.0f; out->z = func_08999470(r) * *len; }

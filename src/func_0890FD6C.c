struct V3 { float x, y, z; };
float func_0890FAAC(void); float func_08988E4C(float); float func_08988F74(float);
void func_0890FD6C(struct V3 *out, struct V3 *in){ struct V3 r; float a = func_0890FAAC(); r.x = in->x * func_08988E4C(a) + in->z * func_08988F74(a); r.y = in->y; r.z = in->z * func_08988E4C(a) - in->x * func_08988F74(a); *out = r; }

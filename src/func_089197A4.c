struct V { float x, y, z; };
float func_08999448(float); float func_08999470(float);
void func_089197A4(struct V *o, struct V *v, float a){ o->x = v->x; o->y = v->y * func_08999448(a) - v->z * func_08999470(a); o->z = v->y * func_08999470(a) + v->z * func_08999448(a); }

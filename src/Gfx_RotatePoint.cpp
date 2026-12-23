extern "C" float func_08999448(float);
extern "C" float func_08999470(float);
extern "C" void Gfx_RotatePoint(float* x, float* y, float t){ float c = func_08999448(t); float s = func_08999470(t); float nx = *x * c - *y * s; float ny = *x * s + *y * c; *x = nx; *y = ny; }

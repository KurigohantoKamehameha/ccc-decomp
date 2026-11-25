/* 0x0890FC7C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Angle in degrees from func_089896DC (atan2) of the first and third arguments. */
extern "C" float func_089896DC(float, float);
extern "C" float func_0890FAC0(float);
extern "C" float func_0890FC7C(float a, float b, float c){ return func_0890FAC0(func_089896DC(a, c)); }

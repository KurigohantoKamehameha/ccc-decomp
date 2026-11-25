/* 0x0890FB48 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Absolute shortest difference of two angles in degrees. */
extern "C" float __builtin_allegrex_abs_s(float);
extern "C" float func_0890FAD4(float, float);
extern "C" float func_0890FB48(float a, float b){ return __builtin_allegrex_abs_s(func_0890FAD4(a, b)); }

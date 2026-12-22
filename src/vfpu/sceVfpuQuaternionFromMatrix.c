#define Root(v) __builtin_sqrtf(v)
void* sceVfpuQuaternionFromMatrix(float* q, const float* m){
 float x, y, z, w, t, s;
 t = m[0] + m[5] + m[10] + 1.0f;
 if (t > 0.01f) { w = Root(t) * 0.5f; s = 0.25f / w; x = (m[6] - m[9]) * s; y = (m[8] - m[2]) * s; z = (m[1] - m[4]) * s; }
 else if (m[0] > m[5]) { if (m[0] > m[10]) { x = Root(m[0] + 1.0f - m[5] - m[10]) * 0.5f; s = 0.25f / x; y = (m[4] + m[1]) * s; z = (m[8] + m[2]) * s; w = (m[6] - m[9]) * s; } else { z = Root(m[10] + 1.0f - m[0] - m[5]) * 0.5f; s = 0.25f / z; x = (m[8] + m[2]) * s; y = (m[9] + m[6]) * s; w = (m[1] - m[4]) * s; } }
 else { if (m[5] > m[10]) { y = Root(m[5] + 1.0f - m[10] - m[0]) * 0.5f; s = 0.25f / y; x = (m[4] + m[1]) * s; z = (m[9] + m[6]) * s; w = (m[8] - m[2]) * s; } else { z = Root(m[10] + 1.0f - m[0] - m[5]) * 0.5f; s = 0.25f / z; x = (m[8] + m[2]) * s; y = (m[9] + m[6]) * s; w = (m[1] - m[4]) * s; } }
 q[0] = x; q[1] = y; q[2] = z; q[3] = w;
 return q; }

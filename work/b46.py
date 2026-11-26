X = 'extern "C" '
ANG = X + 'float D_08A29A58;\n'
A = X + 'float __builtin_allegrex_abs_s(float);\n' + 'static inline float Abs(float x){ return __builtin_allegrex_abs_s(x); }\n'
CANDS = {
 'func_0890FAD4': [ANG + A + X + v for v in ['float func_0890FAD4(float a, float b){ float d = (D_08A29A58 + a) - (D_08A29A58 + b); float p = d + 360.0f; float m = d - 360.0f; float ad = Abs(d); float ap = Abs(p); float am = Abs(m); if (ad < ap && ad < am) return d; return ap < am ? p : m; }', 'float func_0890FAD4(float a, float b){ float d = (D_08A29A58 + a) - (D_08A29A58 + b); float p = d + 360.0f; float m = d - 360.0f; float ad = Abs(d); float ap = Abs(p); float am = Abs(m); if (ad < ap && ad < am) return d; if (!(ap < am)) return m; return p; }', 'float func_0890FAD4(float a, float b){ float d = (D_08A29A58 + a) - (D_08A29A58 + b); float p = d + 360.0f; float m = d - 360.0f; float ad = Abs(d); float ap = Abs(p); float am = Abs(m); if (ad < ap && ad < am) return d; if (ap < am) { return p; } else { return m; } }', 'float func_0890FAD4(float a, float b){ float d = (D_08A29A58 + a) - (D_08A29A58 + b); float p = d + 360.0f; float m = d - 360.0f; float ad = Abs(d); float ap = Abs(p); float am = Abs(m); if (ad < ap && ad < am) return d; { float r = m; if (ap < am) r = p; return r; } }']],

}

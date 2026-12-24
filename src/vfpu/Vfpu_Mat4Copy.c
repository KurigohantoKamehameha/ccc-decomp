typedef struct { float m[16]; } M4;
M4* Vfpu_Mat4Copy(M4* d, const M4* s){ *d = *s; return d; }

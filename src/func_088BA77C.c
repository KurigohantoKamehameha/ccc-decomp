struct Rc { int x, y, w, h; };
void func_088E7A68(struct Rc *, int, int, float, float);
void func_088BA77C(int a, int b, float x, float y, float h, float w){ struct Rc r; r.x = 0; r.y = 0; r.w = (int)w; r.h = (int)h; func_088E7A68(&r, a, b, x, y); }

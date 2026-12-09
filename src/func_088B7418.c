struct V { float x, y, z, w; };
extern int D_08A29360;
void func_088B7278(int, int, struct V *); void func_088B75CC(int, int, int);
void func_088B7418(int a, int b){ struct V v; v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; func_088B7278(a, b, &v); func_088B75CC(a, b, D_08A29360); }

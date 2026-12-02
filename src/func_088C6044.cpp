struct Q { int a; unsigned char b; unsigned char c; char p[2]; };
extern "C" void func_088C6044(struct Q *q){ for (int i = 0; i < 16; i++, q++) { q->a = -1; q->b = 0; q->c = 0; } }

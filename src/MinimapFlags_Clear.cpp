struct Q { int a; unsigned char b; unsigned char c; char p[2]; };
extern "C" void MinimapFlags_Clear(struct Q *q){ for (int i = 0; i < 16; i++, q++) { q->a = -1; q->b = 0; q->c = 0; } }

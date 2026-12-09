struct Q { float x, y; int z, w; };
extern char D_089BD554[1];
void func_088D4B40(struct Q *, int, char *);
void func_088D4BBC(struct Q *out, int a){ struct Q q; func_088D4B40(&q, a, D_089BD554); *out = q; }

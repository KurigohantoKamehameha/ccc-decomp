struct Q { float x, y; int z, w; };
extern char D_089BD554[1];
void Poem_GetPartPos(struct Q *, int, char *);
void Poem_GetLightPos(struct Q *out, int a){ struct Q q; Poem_GetPartPos(&q, a, D_089BD554); *out = q; }

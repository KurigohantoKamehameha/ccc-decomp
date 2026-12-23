struct L { int n; int off[1]; };
struct O { char p[0x58]; struct L *l; char q[0xC4 - 0x5C]; char *str; };
int strcmp(const char *, const char *);
int FieldScene_FindPoint(struct O *o, char *name){ struct L *l = o->l; int i, n; if (!l) return 0; n = l->n; for (i = 0; i < n; i++) { int k = l->off[i]; if (strcmp(name, o->str + k) == 0) return i; } return -1; }

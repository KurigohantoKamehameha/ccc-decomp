struct S { char p[0x18]; int cs; }; void criCs_Enter(int); void criCs_Leave(int); int func_08984E18(struct S*, int);
int func_08984DC8(struct S* s, int a){ int r; criCs_Enter(s->cs); r = func_08984E18(s, a); criCs_Leave(s->cs); return r; }

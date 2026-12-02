struct S { int cs; }; void criCs_Enter(int); void criCs_Leave(int); void func_089773C4(struct S*, int);
void func_0897737C(struct S* s, int a){ criCs_Enter(s->cs); func_089773C4(s, a); criCs_Leave(s->cs); }

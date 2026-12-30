struct T { char pad[0x18]; int f18; char pad2[4]; };
void func_0896E918(int, struct T*); int func_08974D40(int);
int func_089700CC(void){ struct T t; func_0896E918(0, &t); return func_08974D40(t.f18); }

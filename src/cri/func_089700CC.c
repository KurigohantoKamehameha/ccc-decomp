struct T { char pad[0x18]; int f18; char pad2[4]; };
void func_0896E918(int, struct T*); void func_08974D40(int);
void func_089700CC(void){ struct T t; func_0896E918(0, &t); func_08974D40(t.f18); }

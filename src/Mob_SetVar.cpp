struct T { int a, b, c, d, e; int* tab; };
extern "C" void Mob_SetVar(T* t, int i, int v){ if (t->tab) t->tab[i] = v; }

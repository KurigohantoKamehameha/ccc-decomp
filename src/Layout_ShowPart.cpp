struct U { unsigned f; };
extern "C" struct U *func_088B89C8(void *, void *);
extern "C" bool Layout_ShowPart(void *a, void *b, bool on){ struct U *u = func_088B89C8(a, b); if (!u) return false; if (on == true) u->f &= ~4; else u->f |= 4; return true; }

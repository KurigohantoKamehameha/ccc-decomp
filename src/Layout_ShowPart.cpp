struct U { unsigned f; };
extern "C" struct U *Layout_GetPart(void *, void *);
extern "C" bool Layout_ShowPart(void *a, void *b, bool on){ struct U *u = Layout_GetPart(a, b); if (!u) return false; if (on == true) u->f &= ~4; else u->f |= 4; return true; }

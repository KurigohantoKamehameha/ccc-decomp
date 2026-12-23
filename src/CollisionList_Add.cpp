extern "C" char D_08B6CDD0[];
extern "C" int CollisionGroup_Add(int, void*, int, int);
extern "C" int CollisionList_Add(int p0, int p1, int p2){ int r0 = CollisionGroup_Add(p0, (&D_08B6CDD0), 0, p2); return r0; }

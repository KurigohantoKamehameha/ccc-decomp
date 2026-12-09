struct V { float x, y, z; };
float func_08946E0C(struct V *);
float func_08946E54(struct V *a, struct V *b){ struct V d; d.x = b->x - a->x; d.y = b->y - a->y; d.z = b->z - a->z; return func_08946E0C(&d); }

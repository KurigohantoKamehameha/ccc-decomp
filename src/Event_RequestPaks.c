struct E { char d[0x88]; };
struct O { struct E e[15]; char p[0xFF0 - 15 * 0x88]; struct E name[15]; };
unsigned int strlen(const char *); void func_088D721C(struct O *, struct E *, char *); void Pak_Request(void *, int, int, int, void *); void func_088D71E0(struct O *, char *);
void Event_RequestPaks(struct O *o){ int i; for (i = 0; i < 15; i++) { if (strlen(o->name[i].d)) { func_088D721C(o, &o->e[i], o->name[i].d); Pak_Request(&o->e[i], 0, -1, 0, 0); func_088D71E0(o, o->name[i].d); } } }

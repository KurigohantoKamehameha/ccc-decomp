extern "C" {

struct E { int id; unsigned char v; unsigned char on; char pad[2]; };
bool MinimapFlags_Get(E *e, int id, unsigned char *out){ int i; for (i = 0; i < 16; i++) { if (e[i].on == 1 && e[i].id == id) { *out = e[i].v; return 1; } } return 0; }

}

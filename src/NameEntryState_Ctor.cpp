struct PMF { int a; int b; };
extern "C" void *memset(void *, int, unsigned int);
struct O { struct PMF current; struct PMF previous; int phase; int index; char givenName[12]; char familyName[12]; char nickName[12]; unsigned char tableColumn, tableRow; };
extern "C" struct PMF D_089B84C0;
extern "C" struct O *NameEntryState_Ctor(struct O *s){ s->current = D_089B84C0; s->previous = D_089B84C0; s->phase = 0; s->index = 0; memset(s->givenName, 0, sizeof(s->givenName)); memset(s->familyName, 0, sizeof(s->familyName)); memset(s->nickName, 0, sizeof(s->nickName)); s->tableColumn = 0; s->tableRow = 0; return s; }

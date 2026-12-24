extern "C" int memcmp(const void *, const void *, unsigned);
struct S { char pad[0x2BC]; char b[0x40]; };
extern "C" char *g_NameEntryBlankNick;
extern "C" bool NameEntry_HasNick(struct S *s){ char *p = s->b; return memcmp(p + 28, g_NameEntryBlankNick, 8) != 0; }

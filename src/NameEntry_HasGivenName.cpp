extern "C" int memcmp(const void *, const void *, unsigned);
struct S { char pad[0x2BC]; char b[0x40]; };
extern "C" char *g_NameEntryBlankName;
extern "C" bool NameEntry_HasGivenName(struct S *s){ char *p = s->b; return memcmp(p + 4, g_NameEntryBlankName, 8) != 0; }

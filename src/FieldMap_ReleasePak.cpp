struct S { char pad[0x78]; int x; };
extern "C" char D_089B10E4[1];
extern "C" int sprintf(char *, const char *, ...);
extern "C" void Pak_ReleaseByName(char *);
extern "C" void Pak_Release(char *);
extern "C" void FieldMap_ReleasePak(struct S *s){ char buf[256]; sprintf(buf, D_089B10E4, s->x); Pak_ReleaseByName(buf); Pak_Release(buf); }

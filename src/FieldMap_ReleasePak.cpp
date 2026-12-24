#include "game/funcs.h"
struct S { char pad[0x78]; int x; };
extern "C" char s_pack_field_map_03d_pak[1];
extern "C" int sprintf(char *, const char *, ...);
extern "C" void Pak_ReleaseByName(char *);
extern "C" void FieldMap_ReleasePak(struct S *s){ char buf[256]; sprintf(buf, s_pack_field_map_03d_pak, s->x); Pak_ReleaseByName(buf); Pak_Release((int)(buf)); }

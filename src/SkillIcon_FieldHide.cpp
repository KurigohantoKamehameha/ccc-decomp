struct S { char pad[0xC8]; unsigned int v; };
extern "C" void SkillIcon_FieldHide(S* s){ s->v |= 0x40; }

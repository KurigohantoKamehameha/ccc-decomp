struct S { char pad[0xC8]; unsigned int v; };
extern "C" void SkillIcon_ScriptShow(S* s){ s->v |= 0x8; }

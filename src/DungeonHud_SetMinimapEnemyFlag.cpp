struct S { char pad[0x150]; int m; };
extern "C" void Minimap_SetEnemyFlag(void *, int, unsigned char);
extern "C" void DungeonHud_SetMinimapEnemyFlag(struct S *s, int a, unsigned char b){ Minimap_SetEnemyFlag(&s->m, a, b); }

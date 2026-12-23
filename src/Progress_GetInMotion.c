struct S { char pad[0xC8]; int fC8; };

int Progress_GetInMotion(struct S *s){ switch (s->fC8) { case 0: return 0; case 1: return 0; case 2: return 0; case 3: return 0; case 4: return 2; case 5: return 1; case 6: return 1; case 7: return 10; } return 0; }

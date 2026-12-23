extern "C" {

typedef struct V2 V2;
typedef struct V V;
struct V2
{
  char pad[0x34];
  int f;
  char p[0x50 - 0x38];
};
struct V
{
  char pad[0xB0];
  struct V2 e[5];
};
extern int D_089BB8A4;
extern void EquipMenu_HideIcons(struct V *s)
{
  for (int i = 0; i < 5; i++)
  {
    (*(s->e - (-i))).f |= D_089BB8A4;
  }

}

}

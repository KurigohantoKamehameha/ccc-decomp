typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Model;
struct LayoutData { int pad; Model *model; };
struct Layout { LayoutData *data; };
struct Vec { float x; float y; } __attribute__((aligned(16)));
extern "C" void *g_GameState;
extern "C" char D_089BCD18[1];
extern "C" void func_088E6D64(LayoutData *);
extern "C" void func_0891FF2C(Model *);
extern "C" void func_088E48E4(Model *, int, int *, int *);
extern "C" void MenuIndicator_Update(Layout *);
extern "C" int Mob_FindPart(Model *, const char *);
extern "C" Color Mob_GetPartColor(Model *, int);
extern "C" void func_088E4D58(Model *, int, Vec *);
extern "C" void Layout_SetPartAlpha(Layout *, int, Color);
struct Card;
extern "C" void func_088CD0A8(Card *);
struct Card { char pad[0x48]; Layout frame; char pad1[4]; Layout layout; char pad2[0x74 - 0x54]; int iconCount; char pad3[0x90 - 0x78]; Vec pos; void tint(Color c) { for (int i = 0; i < iconCount; i++) { Layout_SetPartAlpha(&layout, i, c); } } };
extern "C" void func_088CCA8C(Card *card)
{
    Vec pos;
    Vec at;
    if (g_GameState) {
        return;
    }
    func_088CD0A8(card);
    func_088E6D64(card->frame.data);
    func_0891FF2C(card->frame.data->model);
    func_088E48E4(card->frame.data->model, 0, 0, 0);
    MenuIndicator_Update(&card->layout);
    int part = Mob_FindPart(card->frame.data->model, D_089BCD18);
    if (part == -1) {
        return;
    }
    Color color = Mob_GetPartColor(card->frame.data->model, part);
    card->tint(color);
    func_088E4D58(card->frame.data->model, part, &pos);
    at.x = pos.x;
    at.y = pos.y;
    card->pos = at;
}

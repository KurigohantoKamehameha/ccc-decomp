typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Model;
struct LayoutData { int pad; Model *model; };
struct Layout { LayoutData *data; };
struct Vec { float x; float y; } __attribute__((aligned(16)));
extern "C" char D_089B7EDC[1];
extern "C" void Layout_SetPartAlpha(Layout *, int, Color);
extern "C" int Mob_FindPart(Model *, const char *);
extern "C" Color Mob_GetPartColor(Model *, int);
extern "C" void func_088E4D58(Model *, int, Vec *);
extern "C" const char *Chunk_Find(void *, int);
extern "C" void Text_Draw(float, float, int, int, const char *, int, unsigned int, float, float, int, unsigned int, int, int, int, int);
struct Card { char pad[0x48]; Layout frame; char pad1[4]; Layout layout; char pad2[0x74 - 0x54]; int iconCount; char pad3[0xB0 - 0x78]; char chunk[0x1F4 - 0xB0]; int textId; void tint(Color c) { for (int i = 0; i < iconCount; i++) { Layout_SetPartAlpha(&layout, i, c); } } };
extern "C" void func_0888E058(Card *card)
{
    int part = Mob_FindPart(card->frame.data->model, D_089B7EDC);
    if (part == -1) {
        return;
    }
    Color color = Mob_GetPartColor(card->frame.data->model, part);
    card->tint(color);
    Vec pos;
    func_088E4D58(card->frame.data->model, part, &pos);
    float x = pos.x;
    float y = pos.y;
    const float scale = 1.0f;
    Text_Draw(x, y, 15, 0x12, Chunk_Find(card->chunk, card->textId), 0, color.word, scale, scale, 0, 0x200000, 0, 0xB, 0, 0);
}

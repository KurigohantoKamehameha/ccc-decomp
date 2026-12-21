typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Model;
struct LayoutData { int pad; Model *model; };
struct Layout { LayoutData *data; };
struct Vec { float x; float y; } __attribute__((aligned(16)));
extern "C" char D_089BBAE8[1];
extern "C" void func_088E6D64(LayoutData *);
extern "C" void func_088E48E4(Model *, int, int *, int *);
extern "C" void MenuIndicator_Update(Layout *);
extern "C" int Mob_FindPart(Model *, const char *);
extern "C" Color Mob_GetPartColor(Model *, int);
extern "C" void func_088E4D58(Model *, int, Vec *);
extern "C" void Layout_SetPartAlpha(Layout *, int, Color);
struct Card;
extern "C" void func_088BE7DC(Card *);
struct Card { char pad[0x48]; Layout frame; char pad1[4]; Layout layout; char pad2[0x74 - 0x54]; int iconCount; char pad3[0x90 - 0x78]; Vec pos;
    char gap[0x1C];
    int mode;
    char gap2[0x14];
    int first;
    char gap3[0x1C];
    int second;
    char gap4[8];
    char label[4];
    void tint(Color c) { for (int i = 0; i < iconCount; i++) { Layout_SetPartAlpha(&layout, i, c); } } };
extern "C" char D_089BBABC[1];
extern "C" void func_0889CC00(void *);
extern "C" void func_0889CD60(void *, unsigned char);
extern "C" void func_0889CD2C(void *, const Vec *);

extern "C" void func_088BDF88(Card *card)
{
    func_088BE7DC(card);
    MenuIndicator_Update(&card->layout);
    int part;
    if ((part = Mob_FindPart(card->frame.data->model, D_089BBAE8)) != -1) {
        int row = 0;
        switch (card->mode) {
        case 1:
            row = card->first;
            break;
        case 2:
            row = card->second;
            break;
        }
        Color color = Mob_GetPartColor(card->frame.data->model, part);
        card->tint(color);
        Vec pos, at;
        func_088E4D58(card->frame.data->model, part, &pos);
        at.x = pos.x;
        at.y = pos.y + 21 * row;
        card->pos = at;
    }
    func_088E6D64(card->frame.data);
    func_088E48E4(card->frame.data->model, 0, 0, 0);
    func_0889CC00(card->label);
    part = Mob_FindPart(card->frame.data->model, D_089BBABC);
    if (part != -1) {
        Vec pos, at;
        Color labelColor = Mob_GetPartColor(card->frame.data->model, part);
        func_088E4D58(card->frame.data->model, part, &pos);
        func_0889CD60(card->label, labelColor.rgba[3]);
        at.x = pos.x + 353.0f;
        at.y = pos.y + 1.0f;
        func_0889CD2C(card->label, &at);
    }
}

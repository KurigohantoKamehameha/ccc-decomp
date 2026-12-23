typedef struct Ch { char p[0x10]; int note; char p14[4]; int h; int fade; float t; float step; unsigned char busy; char q[7]; unsigned char vol; unsigned char dst; unsigned char src; char r; } Ch;
extern char *D_08A29A98;
int func_089115C0(int);
int sceSsNoteOff(int, int, int);
int func_0899B6F8(int);
#define CH(o) ((Ch *)(D_08A29A98 + (o)))
void Sound_StopNote(int id, int n)
{
    int i = func_089115C0(id);
    Ch *c;
    if (i == -1) return;
    i *= 0x2C;
    c = CH(i);
    if (n > 0) {
        c->dst = 0; c->src = c->vol;
        c->fade = n | (n > 0 ? 0x40000 : 0x80000);
        c->t = 0.0f;
        c->step = n > 0 ? 1.0f / n : 0.0f;
    } else {
        int r = sceSsNoteOff(0, c->note, id);
        if (r == 0) r = func_0899B6F8(CH(i)->h);
        if (r) CH(i)->busy = 0;
    }
}

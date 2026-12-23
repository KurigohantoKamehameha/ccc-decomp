extern "C" {
struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) F4 { float x, y, z, w; };
struct Cam { int a[4]; };
struct Img { int f0, f4, f8; int w, h; };
struct Game { char pad[0x50]; Cam cam; };
struct Save { char pad[0xEB4]; short level; };
extern Game *D_08A27468;
extern Save g_Save;
extern const char D_089BBE90[1];
F4 *Camera_GetView(Cam *);
void func_08998BD4(F4 *, F4 *, F4 *);
float func_088F2E00(Cam *);
void func_08919840(V *, V *, float);
void func_088F3328(Cam *, V *, V *);
Img *TexBank_GetImage(int);
int Gfx_DrawSprite(int, int, int, int, int, int, float, float, float, float, float);
int sprintf(char *, const char *, ...);
#define Mix(a, c) ((a) << 24 | ((c) >> 16 & 0xFF) << 16 | ((c) >> 8 & 0xFF) << 8 | ((c) & 0xFF))
void func_088C3678(int a, V *pos, int c, int d, int e, int f, int num, int alpha, float range) {
    V tmp, p, v;
    int back[3];
    int fore[3];
    char buf[4];
    int dig[10];
    V scr;
    F4 out, in;
    back[0] = 0xFF2D00E9; back[1] = 0xFF00E1E9; back[2] = 0xFFE9A000;
    Cam *cam = &D_08A27468->cam;
    fore[0] = 0xFF3E008B; fore[1] = 0xFF004659; fore[2] = 0xFF3E008B;
    F4 *view = Camera_GetView(cam);
    in.x = pos->x; in.y = pos->y; in.z = pos->z; in.w = 1.0f;
    func_08998BD4(&out, view, &in);
    if (out.w != 0.0f) { scr.x = out.x / out.w; scr.y = out.y / out.w; scr.z = out.z / out.w; }
    else { scr.x = out.x; scr.y = out.y; scr.z = out.z; }
    range -= scr.z;
    if (range < 0.0f) return;
    int diff = num - g_Save.level;
    int lv = 0;
    if (diff < 4) lv = diff < -1 ? 2 : 1;
    v.x = 0.35f; v.y = 0.0f; v.z = 0.0f;
    func_08919840(&tmp, &v, -func_088F2E00(cam)); v = tmp;
    p.x = pos->x + v.x; p.y = pos->y + 1.7f; p.z = pos->z + v.z;
    func_088F3328(cam, &p, &p);
    Img *t = TexBank_GetImage(0x19006F);
    if (t) { float x = p.x + t->w; float y = p.y + t->h; Gfx_DrawSprite(Mix(alpha, back[lv]), 0x100, 0, 0x19006F, 0, 5, x, y, 1.0f, 1.0f, 0.0f); }
    t = TexBank_GetImage(0x19006E);
    if (t) { float x = p.x + t->w + 3.0f; float y = p.y + t->h + 10.0f; Gfx_DrawSprite(Mix(alpha, fore[lv]), 0, 0, 0x19006E, 0, 5, x, y, 1.0f, 1.0f, 0.0f); }
    t = TexBank_GetImage(0x190070);
    if (t) { float x = p.x + t->w + 10.0f; float y = p.y + t->h + 14.0f; Gfx_DrawSprite(Mix(alpha, fore[lv]), 0, 0, 0x190070, 0, 5, x, y, 1.0f, 1.0f, 0.0f); }
    dig[0] = 0x190071; dig[1] = 0x190072; dig[2] = 0x190073; dig[3] = 0x190074; dig[4] = 0x190075;
    dig[5] = 0x190076; dig[6] = 0x190077; dig[7] = 0x190078; dig[8] = 0x190079; dig[9] = 0x19007A;
    int n = sprintf(buf, D_089BBE90, num);
    for (int i = 0; i < n; i++) {
        float ox = n == 1 ? 27.0f : (float)(21 + i * 12);
        float x = ox + p.x + 8.0f; float y = 8.0f; y = y + p.y + 8.0f;
        Gfx_DrawSprite(Mix(alpha, fore[lv]), 0, 0, dig[buf[i] - '0'], 0, 5, x, y, 1.0f, 1.0f, 0.0f);
    }
}
}

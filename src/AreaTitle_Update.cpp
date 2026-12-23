#ifdef __cplusplus
extern "C" {
#endif
typedef struct Layout { char p[0x60]; } Layout;
typedef struct Obj { char pad00[0x50]; Layout layout; int state; int idx; char name[0x40]; } Obj;
extern const char D_089BBF88[1], D_089BBF98[1], D_089BBFAC[1], D_089BBFCC[1];
int sprintf(char *, const char *, ...);
int LayoutRes_Load(const char *, int, int);
int ResTable_Add(const char *, int);
int TexBank_Load(const char *, int, int);
void Layout_Update(Layout *);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_PlayMotion(Layout *, int, int, int);
int Layout_IsMotionStop(Layout *);
void AreaTitle_Close(void);
void AreaTitle_Update(Obj *o) {
    switch (o->state) {
    case 0:
        sprintf(o->name, D_089BBF88, D_089BBF98, o->idx + 1);
        if (!LayoutRes_Load(D_089BBFAC, 0x3C, 1) || !ResTable_Add(D_089BBFCC, 0x15) || !TexBank_Load(o->name, 0x115, 0)) {
            o->state = 2;
            break;
        }
        Layout_Setup(&o->layout, 0x3C, 0x15, 0x115, 1, 1);
        Layout_PlayMotion(&o->layout, 0, 1, 0);
        o->state++;
        break;
    case 1:
        if (Layout_IsMotionStop(&o->layout)) o->state++;
        break;
    case 2:
        AreaTitle_Close();
        return;
    }
    Layout_Update(&o->layout);
}
#ifdef __cplusplus
}
#endif

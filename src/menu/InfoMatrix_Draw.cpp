#include "game/force_inline.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/surface_funcs.h"
#include "game/chunk_funcs.h"
#include "game/text_funcs.h"
#include "game/surface_globals.h"
#include "game/text_globals.h"
#include "game/vec_copy.h"
#include "game/menu_indicator_funcs.h"

struct Color {
    unsigned char r, g, b, a;

    Color() {}

    Color(int v) { *(int *)this = v; }

    void Set(int x, int y, int z)
    {
        r = x;
        g = y;
        b = z;
    }

    int Pos2() const { return *(const int *)this; }
};

struct Base {
    char p[0x44];
    virtual void v0();
    virtual void v1();
};

struct Surf : Base {
    char q[8];
};

struct Sf {
    char p[0x34];
    int flags;
    char q[0x18];
};

struct Pic {
    int f0;
    char big[16][0x1800];
    char small[16][0x44];
};

struct Sel {
    int id, f4, slot;
};

struct S {
    char p00[0x50];
    Layout l50, lB0, l110, l170;
    Surf f1D0[8], f450[8], f6D0[5], f860[8], fAE0[13], surfacesEF0[3], surfacesFE0[3];
    char f10D0[0x50];
    Surf f1120[3];
    char seq[0x14];
    Sel sel;
    char p1230[0x10];
    Layout f1240, f12A0;
    int f1300, tab, viewMode, f130C, f1310;
    char textRef[0xC];
    char rules[0xE4];
    char text[10][0x80];
    char p1904[8];
    Pic *pics[8];
    char current[0x810];
};

extern "C" {
extern const ScreenStateFunc InfoMatrix_UpdateOpen_method;
extern const ScreenStateFunc InfoMatrix_UpdateMain_method;
extern const ScreenStateFunc InfoMatrix_UpdateClose_method;
extern const char s_mtx_a03[1], s_mtx_a04[1], s_mtx_a05[1], s_mtx_a01[1], s_mtx_a02[1];
extern const char *g_InfoMatrixFont07Part, *g_InfoMatrixFont08Part, *g_InfoMatrixFont09Part, *g_InfoMatrixFont10Part,
    *g_InfoMatrixFont11Part, *g_InfoMatrixFont12Part, *g_InfoMatrixFont00Part, *g_InfoMatrixFont01Part,
    *g_InfoMatrixMtxWiseup08Part, *g_InfoMatrixMtxWiseup09Part, *g_InfoMatrixMtxWiseup10Part,
    *g_InfoMatrixMtxWiseup11Part, *g_InfoMatrixMtxWiseup12Part;
bool InfoMatrix_IsState(void *, ScreenStateFunc);
int InfoMatrix_CheckRule(void *, int, int);
void InfoMatrix_DrawEntry(S *, char *, char *, const char *, const char *, const char *, const Pos2 &, const Pos2 &,
    const Pos2 &, int, Surf *, int, bool);
void InfoMatrix_DrawHeader(S *, char *, char *, const char *, const char *);
int InfoMatrix_GetEntryState(S *, int);
int Layout_GetPartColorNamed(void *, const char *);
void Layout_SetPartColorNamed(void *, const char *, int);
void Layout_Draw(void *);
}

inline void GetCol4(Color &c, void *lay, const char *name)
{
    c = Layout_GetPartColorNamed(lay, name);
}

FORCE_INLINE void DrawLayoutsAndSurfaces(InfoMatrix *s)
{
    Layout_Draw(&((S *)s)->l110);
    Layout_Draw(&((S *)s)->l50);
    Layout_Draw(&((S *)s)->lB0);
    Layout_Draw(&((S *)s)->l170);
    MenuIndicator_Draw(&((S *)s)->f1240);
    MenuIndicator_Draw(&((S *)s)->f12A0);
    for (int i = 0; i < 8; i++)
        ((S *)s)->f1D0[i].v1();
    for (int i = 0; i < 8; i++)
        ((S *)s)->f450[i].v1();
    for (int i = 0; i < 5; i++)
        ((S *)s)->f6D0[i].v1();
    for (int i = 0; i < 8; i++)
        ((S *)s)->f860[i].v1();
    for (int i = 0; i < 13; i++)
        ((S *)s)->fAE0[i].v1();
    for (int i = 0; i < 3; i++)
        ((S *)s)->surfacesEF0[i].v1();
    for (int i = 0; i < 3; i++)
        ((S *)s)->surfacesFE0[i].v1();
    Surface_Draw((Surface *)(((S *)s)->f10D0));
    for (int i = 0; i < 3; i++)
        ((S *)s)->f1120[i].v1();
}

extern "C" void InfoMatrix_Draw(InfoMatrix *s)
{
    if (InfoMatrix_IsState(((S *)s)->seq, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState(((S *)s)->seq, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState(((S *)s)->seq, InfoMatrix_UpdateClose_method)) {
        if (((S *)s)->f1300 == 2) {
            Pos2 z(0.0f, 0.0f);
            Pos2 one(1.0f, 1.0f);
            Pos2 sc(0.9f, 0.9f);
            Pos2 sz(g_DefaultTextSize, g_DefaultTextSize + 4.0f);
            Pos2 sm(sz.x * sc.x, sz.y);
            Pos2 lg(g_DefaultTextSize, g_DefaultTextSize + 12.0f);
            for (int i = 0; i < 3; i++)
                ((Sf *)&((S *)s)->surfacesEF0[i])->flags |= g_SurfaceHidden;
            Sel *sel = &((S *)s)->sel;
            int slot = sel->slot;
            if (((S *)s)->tab == 1) {
                int id = sel->id;
                Sel &q = ((S *)s)->sel;
                int h6 = InfoMatrix_CheckRule(((S *)s)->rules, 6, id);
                int h7 = InfoMatrix_CheckRule(((S *)s)->rules, 7, id);
                if (h6) {
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[0];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[4], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup10Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), 0,
                            &((S *)s)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 6, q.id), slot == 0);
                    } else if (((S *)s)->viewMode == 1) {
                        if (q.slot == 0) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader(((S *)s), ((S *)s)->text[0], ((S *)s)->pics[id]->big[4],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (h7) {
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[1];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[5], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup10Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), 0,
                            &((S *)s)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 7, q.id), slot == 0);
                    } else if (((S *)s)->viewMode == 1) {
                        if (q.slot == 0) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader(((S *)s), ((S *)s)->text[1], ((S *)s)->pics[id]->big[5],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)s)->rules, 8, q.id)) {
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[2];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[0], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup11Part, Pos2(0.0f, 55.0f), Pos2(0.0f, 55.0f), Pos2(0.0f, 0.0f), 1,
                            &((S *)s)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 8, q.id), slot == 1);
                    } else if (((S *)s)->viewMode == 1) {
                        if (q.slot == 1) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader(((S *)s), ((S *)s)->text[2], ((S *)s)->pics[id]->big[0],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)s)->rules, 9, q.id)) {
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[3];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[1], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup11Part, Pos2(0.0f, 55.0f), Pos2(0.0f, 55.0f), Pos2(0.0f, 0.0f), 1,
                            &((S *)s)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 9, q.id), slot == 1);
                    } else if (((S *)s)->viewMode == 1) {
                        if (q.slot == 1) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader(((S *)s), ((S *)s)->text[3], ((S *)s)->pics[id]->big[1],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)s)->rules, 10, q.id)) {
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[4];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[2], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup12Part, Pos2(0.0f, 110.0f), Pos2(0.0f, 110.0f), Pos2(0.0f, 0.0f), 2,
                            &((S *)s)->surfacesEF0[2],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 10, q.id), slot == 2);
                    } else if (((S *)s)->viewMode == 1) {
                        if (q.slot == 2) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader(((S *)s), ((S *)s)->text[4], ((S *)s)->pics[id]->big[2],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)s)->rules, 11, q.id)) {
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[5];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[3], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup12Part, Pos2(0.0f, 110.0f), Pos2(0.0f, 110.0f), Pos2(0.0f, 0.0f), 2,
                            &((S *)s)->surfacesEF0[2],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 11, q.id), slot == 2);
                    } else if (((S *)s)->viewMode == 1) {
                        if (q.slot == 2) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader(((S *)s), ((S *)s)->text[5], ((S *)s)->pics[id]->big[3],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                const char *name = 0;
                switch (slot) {
                case 0:
                    name = s_mtx_a03;
                    break;
                case 1:
                    name = s_mtx_a04;
                    break;
                case 2:
                    name = s_mtx_a05;
                    break;
                }
                if (name) {
                    Color c;
                    GetCol4(c, &((S *)s)->lB0, name);
                    c.r = 13;
                    c.g = 0x30;
                    c.b = 0x48;
                    Layout_SetPartColorNamed(&((S *)s)->lB0, name, c.Pos2());
                }
            } else if (((S *)s)->tab == 3) {
                int id = sel->id;
                if (InfoMatrix_CheckRule(((S *)s)->rules, 12, sel->id)) {
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[6];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont07Part : g_InfoMatrixFont08Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[12], n0, g_InfoMatrixFont09Part,
                            g_InfoMatrixMtxWiseup08Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), 0,
                            &((S *)s)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 12, sel->id),
                            slot == 0);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 0) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader((S *)s, ((S *)s)->text[6], ((S *)s)->pics[id]->big[12],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)s)->rules, 13, sel->id)) {
                    int id = sel->id;
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[7];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont07Part : g_InfoMatrixFont08Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[13], n0, g_InfoMatrixFont09Part,
                            g_InfoMatrixMtxWiseup08Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), 0,
                            &((S *)s)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 13, sel->id),
                            slot == 0);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 0) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader((S *)s, ((S *)s)->text[7], ((S *)s)->pics[id]->big[13],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)s)->rules, 14, sel->id)) {
                    int id = sel->id;
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[8];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont07Part : g_InfoMatrixFont08Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[14], n0, g_InfoMatrixFont09Part,
                            g_InfoMatrixMtxWiseup09Part, Pos2(0.0f, 71.0f), Pos2(0.0f, 71.0f), Pos2(0.0f, 0.0f), 1,
                            &((S *)s)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 14, sel->id),
                            slot == 1);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 1) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader((S *)s, ((S *)s)->text[8], ((S *)s)->pics[id]->big[14],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)s)->rules, 15, sel->id)) {
                    int id = sel->id;
                    if (((S *)s)->viewMode == 0) {
                        char *t = ((S *)s)->text[9];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont07Part : g_InfoMatrixFont08Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[15], n0, g_InfoMatrixFont09Part,
                            g_InfoMatrixMtxWiseup09Part, Pos2(0.0f, 71.0f), Pos2(0.0f, 71.0f), Pos2(0.0f, 0.0f), 1,
                            &((S *)s)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 15, sel->id),
                            slot == 1);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 1) {
                            if (((S *)s)->pics) {
                                InfoMatrix_DrawHeader((S *)s, ((S *)s)->text[9], ((S *)s)->pics[id]->big[15],
                                    g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                const char *name = 0;
                switch (slot) {
                case 0:
                    name = s_mtx_a01;
                    break;
                case 1:
                    name = s_mtx_a02;
                    break;
                }
                if (name) {
                    Color c;
                    GetCol4(c, &((S *)s)->lB0, name);
                    c.r = 13;
                    c.g = 0x30;
                    c.b = 0x48;
                    Layout_SetPartColorNamed(&((S *)s)->lB0, name, c.Pos2());
                }
            } else if (((S *)s)->tab == 2) {
                int id = sel->id;
                if (InfoMatrix_CheckRule(((S *)s)->rules, 21, sel->id)) {
                    if (((S *)s)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)s, 0);
                        char *t = (char *)Chunk_Find(((S *)s)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[6], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup10Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), 0,
                            &((S *)s)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 21, sel->id),
                            slot == 0);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 0) {
                            if (((S *)s)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)s, 0);
                                InfoMatrix_DrawHeader((S *)s, (char *)Chunk_Find(((S *)s)->textRef, h + 1000),
                                    ((S *)s)->pics[id]->big[6], g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)s)->rules, 22, sel->id)) {
                    if (((S *)s)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)s, 0);
                        char *t = (char *)Chunk_Find(((S *)s)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[7], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup10Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f), 0,
                            &((S *)s)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 22, sel->id),
                            slot == 0);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 0) {
                            if (((S *)s)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)s, 0);
                                InfoMatrix_DrawHeader((S *)s, (char *)Chunk_Find(((S *)s)->textRef, h + 1000),
                                    ((S *)s)->pics[id]->big[7], g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)s)->rules, 23, sel->id)) {
                    if (((S *)s)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)s, 1);
                        char *t = (char *)Chunk_Find(((S *)s)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[8], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup11Part, Pos2(0.0f, 55.0f), Pos2(0.0f, 55.0f), Pos2(0.0f, 0.0f), 1,
                            &((S *)s)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 23, sel->id),
                            slot == 1);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 1) {
                            if (((S *)s)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)s, 1);
                                InfoMatrix_DrawHeader((S *)s, (char *)Chunk_Find(((S *)s)->textRef, h + 1000),
                                    ((S *)s)->pics[id]->big[8], g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)s)->rules, 24, sel->id)) {
                    if (((S *)s)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)s, 1);
                        char *t = (char *)Chunk_Find(((S *)s)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[9], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup11Part, Pos2(0.0f, 55.0f), Pos2(0.0f, 55.0f), Pos2(0.0f, 0.0f), 1,
                            &((S *)s)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 24, sel->id),
                            slot == 1);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 1) {
                            if (((S *)s)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)s, 1);
                                InfoMatrix_DrawHeader((S *)s, (char *)Chunk_Find(((S *)s)->textRef, h + 1000),
                                    ((S *)s)->pics[id]->big[9], g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)s)->rules, 25, sel->id)) {
                    if (((S *)s)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)s, 2);
                        char *t = (char *)Chunk_Find(((S *)s)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[10], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup12Part, Pos2(0.0f, 110.0f), Pos2(0.0f, 110.0f), Pos2(0.0f, 0.0f), 2,
                            &((S *)s)->surfacesEF0[2],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 25, sel->id),
                            slot == 2);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 2) {
                            if (((S *)s)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)s, 2);
                                InfoMatrix_DrawHeader((S *)s, (char *)Chunk_Find(((S *)s)->textRef, h + 1000),
                                    ((S *)s)->pics[id]->big[10], g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)s)->rules, 26, sel->id)) {
                    if (((S *)s)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)s, 2);
                        char *t = (char *)Chunk_Find(((S *)s)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)s, t, ((S *)s)->pics[id]->small[11], n0, g_InfoMatrixFont12Part,
                            g_InfoMatrixMtxWiseup12Part, Pos2(0.0f, 110.0f), Pos2(0.0f, 110.0f), Pos2(0.0f, 0.0f), 2,
                            &((S *)s)->surfacesEF0[2],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)s)->current), 26, sel->id),
                            slot == 2);
                    } else if (((S *)s)->viewMode == 1) {
                        if (sel->slot == 2) {
                            if (((S *)s)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)s, 2);
                                InfoMatrix_DrawHeader((S *)s, (char *)Chunk_Find(((S *)s)->textRef, h + 1000),
                                    ((S *)s)->pics[id]->big[11], g_InfoMatrixFont00Part, g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                const char *name = 0;
                switch (slot) {
                case 0:
                    name = s_mtx_a03;
                    break;
                case 1:
                    name = s_mtx_a04;
                    break;
                case 2:
                    name = s_mtx_a05;
                    break;
                }
                if (name) {
                    Color c;
                    GetCol4(c, &((S *)s)->lB0, name);
                    c.r = 13;
                    c.g = 0x30;
                    c.b = 0x48;
                    Layout_SetPartColorNamed(&((S *)s)->lB0, name, c.Pos2());
                }
            }
        }
        DrawLayoutsAndSurfaces(s);
    }
}

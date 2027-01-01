#include "game/byte_order.h"
#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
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
    RGBA_BYTES;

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
    VTABLE
    VIRTUAL(1, void, v0, (), (void *), (self));
    VIRTUAL(2, void, v1, (), (void *), (self));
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
    REF(Pic) pics[8];
    char current[0x810];
};

extern "C" {
extern const ScreenStateFunc InfoMatrix_UpdateOpen_method;
extern const ScreenStateFunc InfoMatrix_UpdateMain_method;
extern const ScreenStateFunc InfoMatrix_UpdateClose_method;
extern const char s_mtx_a03[UNSIZED], s_mtx_a04[UNSIZED], s_mtx_a05[UNSIZED], s_mtx_a01[UNSIZED], s_mtx_a02[UNSIZED];
extern REF(const char) g_InfoMatrixFont07Part;
extern REF(const char) g_InfoMatrixFont08Part;
extern REF(const char) g_InfoMatrixFont09Part;
extern REF(const char) g_InfoMatrixFont10Part;
extern REF(const char) g_InfoMatrixFont11Part;
extern REF(const char) g_InfoMatrixFont12Part;
extern REF(const char) g_InfoMatrixFont00Part;
extern REF(const char) g_InfoMatrixFont01Part;
extern REF(const char) g_InfoMatrixMtxWiseup08Part;
extern REF(const char) g_InfoMatrixMtxWiseup09Part;
extern REF(const char) g_InfoMatrixMtxWiseup10Part;
extern REF(const char) g_InfoMatrixMtxWiseup11Part;
extern REF(const char) g_InfoMatrixMtxWiseup12Part;
bool InfoMatrix_IsState(void *, ScreenStateFunc);
int InfoMatrix_CheckRule(void *, int, Addr);
void InfoMatrix_DrawEntry(S *, char *, char *, const char *, const char *, const char *, const Pos2 &, const Pos2 &,
#ifdef CCC_PORT
    // The size of the function's own argument, which matters on Apple's processors.
    const Pos2 &, int, Surf *, bool, bool);
#else
    const Pos2 &, int, Surf *, int, bool);
#endif
void InfoMatrix_DrawHeader(S *, char *, char *, const char *, const char *);
int InfoMatrix_GetEntryState(S *, int);
#ifndef CCC_PORT
int Layout_GetPartColorNamed(void *, const char *);
#endif
#ifndef CCC_BIG_ENDIAN
void Layout_SetPartColorNamed(void *, const char *, int);
#endif
void Layout_Draw(void *);
}

#ifdef CCC_PORT
#include "game/mob.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

extern "C" LayoutColor Layout_GetPartColorNamed(void *, const char *);
#endif

#ifdef CCC_BIG_ENDIAN
// PowerPC passes a union in another way than a number.
extern "C" void Layout_SetPartColorNamed(void *, const char *, LayoutColor);

static inline void Layout_SetPartColorNamed(void *layout, const char *name, int rgba)
{
    LayoutColor color;
    color.word = rgba;
    Layout_SetPartColorNamed(layout, name, color);
}
#endif

inline void GetCol4(Color &c, void *lay, const char *name)
{
#ifdef CCC_PORT
    // A union comes back in another way than an int outside the PSP.
    c = Layout_GetPartColorNamed(lay, name).word;
#else
    c = Layout_GetPartColorNamed(lay, name);
#endif
}

FORCE_INLINE void DrawLayoutsAndSurfaces(InfoMatrix *infoMatrix)
{
    Layout_Draw(&((S *)infoMatrix)->l110);
    Layout_Draw(&((S *)infoMatrix)->l50);
    Layout_Draw(&((S *)infoMatrix)->lB0);
    Layout_Draw(&((S *)infoMatrix)->l170);
    MenuIndicator_Draw(&((S *)infoMatrix)->f1240);
    MenuIndicator_Draw(&((S *)infoMatrix)->f12A0);
    for (int i = 0; i < 8; i++)
        ((S *)infoMatrix)->f1D0[i].v1();
    for (int i = 0; i < 8; i++)
        ((S *)infoMatrix)->f450[i].v1();
    for (int i = 0; i < 5; i++)
        ((S *)infoMatrix)->f6D0[i].v1();
    for (int i = 0; i < 8; i++)
        ((S *)infoMatrix)->f860[i].v1();
    for (int i = 0; i < 13; i++)
        ((S *)infoMatrix)->fAE0[i].v1();
    for (int i = 0; i < 3; i++)
        ((S *)infoMatrix)->surfacesEF0[i].v1();
    for (int i = 0; i < 3; i++)
        ((S *)infoMatrix)->surfacesFE0[i].v1();
    Surface_Draw((Surface *)(((S *)infoMatrix)->f10D0));
    for (int i = 0; i < 3; i++)
        ((S *)infoMatrix)->f1120[i].v1();
}

extern "C" void InfoMatrix_Draw(InfoMatrix *infoMatrix)
{
#ifdef CCC_PORT
    Wide_ReportPage();
#endif
    if (InfoMatrix_IsState(((S *)infoMatrix)->seq, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState(((S *)infoMatrix)->seq, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState(((S *)infoMatrix)->seq, InfoMatrix_UpdateClose_method)) {
        if (((S *)infoMatrix)->f1300 == 2) {
            Pos2 z(0.0f, 0.0f);
            Pos2 one(1.0f, 1.0f);
            Pos2 sc(0.9f, 0.9f);
            Pos2 sz(g_DefaultTextSize, g_DefaultTextSize + 4.0f);
            Pos2 sm(sz.x * sc.x, sz.y);
            Pos2 lg(g_DefaultTextSize, g_DefaultTextSize + 12.0f);
            for (int i = 0; i < 3; i++)
                ((Sf *)&((S *)infoMatrix)->surfacesEF0[i])->flags |= g_SurfaceHidden;
            Sel *sel = &((S *)infoMatrix)->sel;
            int slot = sel->slot;
            if (((S *)infoMatrix)->tab == 1) {
                int id = sel->id;
                Sel &q = ((S *)infoMatrix)->sel;
                int h6 = InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 6, id);
                int h7 = InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 7, id);
                if (h6) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[0];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[4], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup10Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f),
                            Pos2(0.0f, 0.0f), 0, &((S *)infoMatrix)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 6, q.id),
                            slot == 0);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (q.slot == 0) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader(((S *)infoMatrix), ((S *)infoMatrix)->text[0],
                                    ((S *)infoMatrix)->pics[id]->big[4], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (h7) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[1];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[5], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup10Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f),
                            Pos2(0.0f, 0.0f), 0, &((S *)infoMatrix)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 7, q.id),
                            slot == 0);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (q.slot == 0) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader(((S *)infoMatrix), ((S *)infoMatrix)->text[1],
                                    ((S *)infoMatrix)->pics[id]->big[5], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 8, q.id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[2];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[0], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup11Part, Pos2(0.0f, 55.0f), Pos2(0.0f, 55.0f),
                            Pos2(0.0f, 0.0f), 1, &((S *)infoMatrix)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 8, q.id),
                            slot == 1);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (q.slot == 1) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader(((S *)infoMatrix), ((S *)infoMatrix)->text[2],
                                    ((S *)infoMatrix)->pics[id]->big[0], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 9, q.id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[3];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[1], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup11Part, Pos2(0.0f, 55.0f), Pos2(0.0f, 55.0f),
                            Pos2(0.0f, 0.0f), 1, &((S *)infoMatrix)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 9, q.id),
                            slot == 1);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (q.slot == 1) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader(((S *)infoMatrix), ((S *)infoMatrix)->text[3],
                                    ((S *)infoMatrix)->pics[id]->big[1], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 10, q.id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[4];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[2], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup12Part, Pos2(0.0f, 110.0f), Pos2(0.0f, 110.0f),
                            Pos2(0.0f, 0.0f), 2, &((S *)infoMatrix)->surfacesEF0[2],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 10, q.id),
                            slot == 2);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (q.slot == 2) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader(((S *)infoMatrix), ((S *)infoMatrix)->text[4],
                                    ((S *)infoMatrix)->pics[id]->big[2], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 11, q.id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[5];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[3], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup12Part, Pos2(0.0f, 110.0f), Pos2(0.0f, 110.0f),
                            Pos2(0.0f, 0.0f), 2, &((S *)infoMatrix)->surfacesEF0[2],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 11, q.id),
                            slot == 2);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (q.slot == 2) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader(((S *)infoMatrix), ((S *)infoMatrix)->text[5],
                                    ((S *)infoMatrix)->pics[id]->big[3], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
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
                    GetCol4(c, &((S *)infoMatrix)->lB0, name);
                    c.r = 13;
                    c.g = 0x30;
                    c.b = 0x48;
                    Layout_SetPartColorNamed(&((S *)infoMatrix)->lB0, name, c.Pos2());
                }
            } else if (((S *)infoMatrix)->tab == 3) {
                int id = sel->id;
                if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 12, sel->id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[6];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont07Part : g_InfoMatrixFont08Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[12], n0,
                            g_InfoMatrixFont09Part, g_InfoMatrixMtxWiseup08Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f),
                            Pos2(0.0f, 0.0f), 0, &((S *)infoMatrix)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 12, sel->id),
                            slot == 0);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 0) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader((S *)infoMatrix, ((S *)infoMatrix)->text[6],
                                    ((S *)infoMatrix)->pics[id]->big[12], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 13, sel->id)) {
                    int id = sel->id;
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[7];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont07Part : g_InfoMatrixFont08Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[13], n0,
                            g_InfoMatrixFont09Part, g_InfoMatrixMtxWiseup08Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f),
                            Pos2(0.0f, 0.0f), 0, &((S *)infoMatrix)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 13, sel->id),
                            slot == 0);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 0) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader((S *)infoMatrix, ((S *)infoMatrix)->text[7],
                                    ((S *)infoMatrix)->pics[id]->big[13], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 14, sel->id)) {
                    int id = sel->id;
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[8];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont07Part : g_InfoMatrixFont08Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[14], n0,
                            g_InfoMatrixFont09Part, g_InfoMatrixMtxWiseup09Part, Pos2(0.0f, 71.0f), Pos2(0.0f, 71.0f),
                            Pos2(0.0f, 0.0f), 1, &((S *)infoMatrix)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 14, sel->id),
                            slot == 1);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 1) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader((S *)infoMatrix, ((S *)infoMatrix)->text[8],
                                    ((S *)infoMatrix)->pics[id]->big[14], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 15, sel->id)) {
                    int id = sel->id;
                    if (((S *)infoMatrix)->viewMode == 0) {
                        char *t = ((S *)infoMatrix)->text[9];
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont07Part : g_InfoMatrixFont08Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[15], n0,
                            g_InfoMatrixFont09Part, g_InfoMatrixMtxWiseup09Part, Pos2(0.0f, 71.0f), Pos2(0.0f, 71.0f),
                            Pos2(0.0f, 0.0f), 1, &((S *)infoMatrix)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 15, sel->id),
                            slot == 1);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 1) {
                            if (((S *)infoMatrix)->pics) {
                                InfoMatrix_DrawHeader((S *)infoMatrix, ((S *)infoMatrix)->text[9],
                                    ((S *)infoMatrix)->pics[id]->big[15], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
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
                    GetCol4(c, &((S *)infoMatrix)->lB0, name);
                    c.r = 13;
                    c.g = 0x30;
                    c.b = 0x48;
                    Layout_SetPartColorNamed(&((S *)infoMatrix)->lB0, name, c.Pos2());
                }
            } else if (((S *)infoMatrix)->tab == 2) {
                int id = sel->id;
                if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 21, sel->id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)infoMatrix, 0);
                        char *t = (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[6], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup10Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f),
                            Pos2(0.0f, 0.0f), 0, &((S *)infoMatrix)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 21, sel->id),
                            slot == 0);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 0) {
                            if (((S *)infoMatrix)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)infoMatrix, 0);
                                InfoMatrix_DrawHeader((S *)infoMatrix,
                                    (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000),
                                    ((S *)infoMatrix)->pics[id]->big[6], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 22, sel->id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)infoMatrix, 0);
                        char *t = (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[7], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup10Part, Pos2(0.0f, 0.0f), Pos2(0.0f, 0.0f),
                            Pos2(0.0f, 0.0f), 0, &((S *)infoMatrix)->surfacesEF0[0],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 22, sel->id),
                            slot == 0);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 0) {
                            if (((S *)infoMatrix)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)infoMatrix, 0);
                                InfoMatrix_DrawHeader((S *)infoMatrix,
                                    (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000),
                                    ((S *)infoMatrix)->pics[id]->big[7], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 23, sel->id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)infoMatrix, 1);
                        char *t = (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[8], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup11Part, Pos2(0.0f, 55.0f), Pos2(0.0f, 55.0f),
                            Pos2(0.0f, 0.0f), 1, &((S *)infoMatrix)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 23, sel->id),
                            slot == 1);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 1) {
                            if (((S *)infoMatrix)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)infoMatrix, 1);
                                InfoMatrix_DrawHeader((S *)infoMatrix,
                                    (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000),
                                    ((S *)infoMatrix)->pics[id]->big[8], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 24, sel->id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)infoMatrix, 1);
                        char *t = (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[9], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup11Part, Pos2(0.0f, 55.0f), Pos2(0.0f, 55.0f),
                            Pos2(0.0f, 0.0f), 1, &((S *)infoMatrix)->surfacesEF0[1],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 24, sel->id),
                            slot == 1);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 1) {
                            if (((S *)infoMatrix)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)infoMatrix, 1);
                                InfoMatrix_DrawHeader((S *)infoMatrix,
                                    (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000),
                                    ((S *)infoMatrix)->pics[id]->big[9], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                }
                if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 25, sel->id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)infoMatrix, 2);
                        char *t = (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[10], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup12Part, Pos2(0.0f, 110.0f), Pos2(0.0f, 110.0f),
                            Pos2(0.0f, 0.0f), 2, &((S *)infoMatrix)->surfacesEF0[2],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 25, sel->id),
                            slot == 2);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 2) {
                            if (((S *)infoMatrix)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)infoMatrix, 2);
                                InfoMatrix_DrawHeader((S *)infoMatrix,
                                    (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000),
                                    ((S *)infoMatrix)->pics[id]->big[10], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
                            }
                        }
                    }
                } else if (InfoMatrix_CheckRule(((S *)infoMatrix)->rules, 26, sel->id)) {
                    if (((S *)infoMatrix)->viewMode == 0) {
                        int h = InfoMatrix_GetEntryState((S *)infoMatrix, 2);
                        char *t = (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000);
                        const char *n0 = Text_HasRuby(t) ? g_InfoMatrixFont10Part : g_InfoMatrixFont11Part;
                        InfoMatrix_DrawEntry((S *)infoMatrix, t, ((S *)infoMatrix)->pics[id]->small[11], n0,
                            g_InfoMatrixFont12Part, g_InfoMatrixMtxWiseup12Part, Pos2(0.0f, 110.0f), Pos2(0.0f, 110.0f),
                            Pos2(0.0f, 0.0f), 2, &((S *)infoMatrix)->surfacesEF0[2],
                            InfoMatrixEx_SelectAvailableGroup((MenuGroups *)(((S *)infoMatrix)->current), 26, sel->id),
                            slot == 2);
                    } else if (((S *)infoMatrix)->viewMode == 1) {
                        if (sel->slot == 2) {
                            if (((S *)infoMatrix)->pics) {
                                int h = InfoMatrix_GetEntryState((S *)infoMatrix, 2);
                                InfoMatrix_DrawHeader((S *)infoMatrix,
                                    (char *)Chunk_Find(((S *)infoMatrix)->textRef, h + 1000),
                                    ((S *)infoMatrix)->pics[id]->big[11], g_InfoMatrixFont00Part,
                                    g_InfoMatrixFont01Part);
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
                    GetCol4(c, &((S *)infoMatrix)->lB0, name);
                    c.r = 13;
                    c.g = 0x30;
                    c.b = 0x48;
                    Layout_SetPartColorNamed(&((S *)infoMatrix)->lB0, name, c.Pos2());
                }
            }
        }
        DrawLayoutsAndSurfaces(infoMatrix);
    }
}

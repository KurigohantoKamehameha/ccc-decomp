struct Analyzer { int state; int pad4[7]; int owner[2]; int header[22]; int hasTocCrc; int pad84; int hasItocCrc; int pad8C[15]; int toc[3]; int itoc[18]; int etoc[17]; long long position; int pad168; int lock[3]; int work[8]; int hasWork; int mode; int pad1A0; int stopped; int needsGroups; };
extern int func_08984348(void *, int);
extern int func_08976220(struct Analyzer *);
extern int func_08976228(struct Analyzer *);
extern void *func_08974858(struct Analyzer *, int, int);
extern int func_089744FC(struct Analyzer *, void *, long long);
extern void func_089848EC(int, const char *);
extern int func_08974710(struct Analyzer *);
extern void *func_08974904(struct Analyzer *, int);
extern int func_0898365C(void *, void *, void *, void *);
extern void func_089748D0(struct Analyzer *, int);
extern int func_08983CD4(void) __attribute__((pure));
extern long long func_089834A8(void *);
extern long long func_08983588(void *);
extern long long func_089835A0(void *);
extern int func_08975100(struct Analyzer *, int, int);
extern int func_089835B4(void *, void *, void *, void *);
extern int func_08983604(void *, void *, void *, void *, void *);
extern int func_089835DC(void *, void *, void *, void *);
extern void func_0897504C(struct Analyzer *);
extern int func_0897642C(struct Analyzer *, int);
extern int func_089765B8(struct Analyzer *, int);
extern void func_089763C0(struct Analyzer *);
extern void func_089745EC(struct Analyzer *, int);
extern const char D_08A22664[], D_08A226EC[], D_08A22740[], D_08A22794[], D_08A227FC[], D_08A2288C[], D_08A228B8[];

int func_0897524C(struct Analyzer *analyzer)
{
    int again = 0;
    int state = analyzer->state;
    int status;
    void *buffer;
    if (func_08984348(analyzer->lock, 1) != 0)
        return 0;
    switch (state) {
    case 0:
    case 0x12:
        break;
    case 1:
        state = func_08976220(analyzer);
        break;
    case 2:
        state = func_08976228(analyzer);
        break;
    case 3:
        analyzer->position = 0;
        buffer = func_08974858(analyzer, 0, 0x800);
        if (buffer == 0) {
            func_089848EC(0, D_08A22664);
            state = -1;
        } else {
            state = func_089744FC(analyzer, buffer, 0x800) == -1 ? -1 : 4;
        }
        break;
    case 4:
        if (func_08974710(analyzer) != 2)
            break;
        status = func_0898365C(analyzer->owner, analyzer->header, func_08974904(analyzer, 0), analyzer->work);
        if (status != 0) {
            if (status == 2) {
                func_089848EC(0, D_08A226EC);
            } else if (status == 3) {
                if (analyzer->hasWork != 0)
                    func_089848EC(0, D_08A22794);
                else
                    func_089848EC(0, D_08A227FC);
            } else {
                func_089848EC(0, D_08A22740);
            }
            state = -1;
            break;
        }
        func_089748D0(analyzer, 0);
        if (analyzer->mode == 1) {
            state = 0x12;
            break;
        }
        if (analyzer->needsGroups == 0) {
            analyzer->stopped = 0;
        } else {
            status = func_08983CD4();
            analyzer->stopped = 0;
            if (status != 0) {
                if (func_089834A8(analyzer->header) != 0) {
                    state = 0xB;
                } else {
                    if (func_08983588(analyzer->header) != 0) {
                        state = 0xF;
                        again = 1;
                        break;
                    }
                }
                again = 1;
                break;
            }
        }
        state = 0x11;
        again = 1;
        break;
    case 5:
        state = func_08975100(analyzer, state, 0);
        break;
    case 6:
        if (func_08974710(analyzer) != 2)
            break;
        if (func_089835B4(analyzer->header, analyzer->toc, func_08974904(analyzer, 0), analyzer->work) != 1) {
            if (analyzer->hasTocCrc != 0)
                func_089848EC(0, D_08A2288C);
            else
                func_0897504C(analyzer);
            state = -1;
        } else if (func_08983588(analyzer->header) != 0) {
            state = 9;
            again = 1;
        } else if (func_089835A0(analyzer->header) != 0) {
            state = 7;
            again = 1;
        } else {
            state = 0x12;
        }
        break;
    case 7:
    readGroups:
        state = func_08975100(analyzer, state, 1);
        break;
    case 8:
        if (func_08974710(analyzer) != 2)
            break;
        if (func_08983604(analyzer->header, analyzer->itoc, func_08974904(analyzer, 1), analyzer->work, analyzer->toc) != 1) {
            if (analyzer->hasItocCrc != 0)
                func_089848EC(0, D_08A228B8);
            else
                func_0897504C(analyzer);
            state = -1;
        } else {
            state = 0x12;
        }
        break;
    case 9:
        state = func_08975100(analyzer, state, 2);
        break;
    case 0xA:
        if (func_08974710(analyzer) != 2)
            break;
        if (func_089835DC(analyzer->header, analyzer->etoc, func_08974904(analyzer, 2), analyzer->work) != 1) {
            func_0897504C(analyzer);
            state = -1;
        } else {
            state = 0x12;
            if (func_089835A0(analyzer->header) != 0) {
                state = 7;
                goto readGroups;
            }
        }
        break;
    case 0xB:
        if (func_0897642C(analyzer, 0) == 3) {
            state = 0x11;
            again = 1;
        } else {
            state = 0xC;
        }
        break;
    case 0xC:
        status = func_089765B8(analyzer, 0);
        if (status == 3) {
            state = 0x11;
            again = 1;
        } else if (status == 2) {
            if (analyzer->stopped != 0)
                state = 0x11;
            else if (func_08983588(analyzer->header) != 0)
                state = 0xF;
            else
                state = func_089835A0(analyzer->header) != 0 ? 0xD : 0x11;
            again = 1;
        }
        break;
    case 0xD:
        if (func_0897642C(analyzer, 2) == 3) {
            state = 0x11;
            again = 1;
        } else {
            state = 0xE;
        }
        break;
    case 0xE:
        status = func_089765B8(analyzer, 2);
        if (status == 3) {
            state = 0x11;
            again = 1;
        } else if (status == 2) {
            state = 0x11;
        }
        break;
    case 0xF:
        if (func_0897642C(analyzer, 1) == 3) {
            state = 0x11;
            again = 1;
        } else {
            state = 0x10;
        }
        break;
    case 0x10:
        status = func_089765B8(analyzer, 1);
        if (status == 3) {
            state = 0x11;
            again = 1;
        } else if (status == 2) {
            if (analyzer->stopped != 0)
                state = 0x11;
            else
                state = func_089835A0(analyzer->header) != 0 ? 0xD : 0x11;
            again = 1;
        }
        break;
    case 0x11:
        func_089763C0(analyzer);
        if (func_089834A8(analyzer->header) != 0)
            state = 5;
        else if (func_08983588(analyzer->header) != 0)
            state = 9;
        again = 1;
        break;
    default:
        func_089745EC(analyzer, 0);
        break;
    }
    if (state == -1) {
        analyzer->state = -1;
    } else {
        if (func_08974710(analyzer) == 3)
            state = -1;
        analyzer->state = state;
    }
    func_08984348(analyzer->lock, 0);
    return again;
}

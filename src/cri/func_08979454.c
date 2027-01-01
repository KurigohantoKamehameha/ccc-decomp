#include "game/addr.h"
#include "game/ref.h"

struct File { int fd; int f04; int device; REF(const char) path; int flags; int mode; long long size; long long requested; long long received; int pad30[2]; int isBroken; int isClosed; };
typedef int (*DecryptOpen)(Addr, const char *);
typedef int (*AuthOpen)(Addr, const char *, Addr, Addr);
extern void func_089848EC(int, const char *);
extern DecryptOpen func_0897A0E8(void);
extern int func_0897A0F4(const char *);
extern AuthOpen func_0897A284(void);
extern int func_0897A290(const char *);
extern void func_0897A4D4(int);
extern int func_0897A4E0(int, int);
extern int func_08979A9C(void);
extern int func_08979F5C(void);
extern int func_08979F88(void);
extern int func_08979C6C(const char *, int, int);
extern int func_08979A58(void);
extern int func_08979C94(int);
extern long long func_08979CBC(int, long long, int);
extern int func_08979CE4(int, void *, unsigned);
extern void func_0897A314(int);
extern int D_08A2B670;
extern const char D_08A23588[], D_08A235AC[], D_08A23564[], D_08A23540[], D_08A2351C[], D_08A234F8[], D_08A234A4[], D_08A234C8[];

int func_08979454(struct File *file, long long offset, long long length, void *buffer, long long capacity)
{
    int begin, end, received;
    long long position, count;
    DecryptOpen decrypt;
    AuthOpen authorize;
    file->received = -1;
    file->requested = 0;
    if (file->isBroken == 1)
        return -1;
    count = capacity;
    if (count >= length)
        count = length;
    if (file->size < offset || file->size < offset + length)
        return -1;
    if (file->device == 2) {
        func_0897A4D4(1);
        if (func_0897A4E0(0, 0) == 1) {
            func_08979A9C();
            func_0897A4D4(0);
            return -2;
        }
        if (file->isClosed == 1) {
            begin = func_08979F5C();
            file->fd = func_08979C6C(file->path, file->flags, file->mode);
            end = func_08979F88();
            if (file->fd >= 0)
                file->isClosed = 0;
            if (func_0897A4E0(begin, end) == 1) {
                func_08979A9C();
                func_0897A4D4(0);
                return -2;
            }
            if (file->fd < 0) {
                D_08A2B670 = file->fd;
                func_0897A4D4(0);
                file->isBroken = 1;
                if (file->fd == 0x80010002) {
                    func_089848EC(1, D_08A235AC);
                    return -11;
                }
                func_089848EC(1, D_08A23588);
                return -1;
            }
            decrypt = func_0897A0E8();
            if (decrypt != 0 && func_0897A0F4(file->path) == 1 && decrypt(file->fd, file->path) != 0) {
                if (func_08979C94(file->fd) != 0)
                    func_089848EC(1, D_08A23564);
                file->isClosed = 1;
                file->isBroken = 1;
                func_0897A4D4(0);
                return -1;
            }
            authorize = func_0897A284();
            if (authorize != 0 && func_0897A290(file->path) == 1 && authorize(file->fd, file->path, 0, 0) != 0) {
                if (func_08979C94(file->fd) != 0)
                    func_089848EC(1, D_08A23540);
                file->isClosed = 1;
                file->isBroken = 1;
                func_0897A4D4(0);
                return -1;
            }
            begin = func_08979F5C();
            position = func_08979CBC(file->fd, 0, 2);
            end = func_08979F88();
            if (func_0897A4E0(begin, end) == 1) {
                func_08979A9C();
                func_0897A4D4(0);
                return -2;
            }
            if (position < 0 || file->size != position) {
                D_08A2B670 = position;
                func_089848EC(1, D_08A2351C);
                file->isBroken = 1;
                func_0897A4D4(0);
                return -1;
            }
        }
    }
    begin = func_08979F5C();
    position = func_08979CBC(file->fd, offset, 0);
    end = func_08979F88();
    if (file->device == 2) {
        if (func_0897A4E0(begin, end) == 1) {
            func_08979A9C();
            func_0897A4D4(0);
            return -2;
        }
        if (position < 0) {
            D_08A2B670 = position;
            func_089848EC(1, D_08A234F8);
            file->isBroken = 1;
            func_0897A4D4(0);
            return -1;
        }
    } else if (position < 0) {
        return func_08979A58();
    }
    begin = func_08979F5C();
    received = func_08979CE4(file->fd, buffer, count);
    end = func_08979F88();
    if (file->device == 2) {
        if (func_0897A4E0(begin, end) == 1) {
            func_08979A9C();
            func_0897A4D4(0);
            return -2;
        }
        if (received < 0) {
            D_08A2B670 = received;
            file->isBroken = 1;
            func_0897A4D4(0);
            if (received == 0x80510207) {
                func_089848EC(1, D_08A234C8);
                return -12;
            }
            func_089848EC(1, D_08A234A4);
            return -1;
        }
        func_0897A4D4(0);
    } else {
        if (received < 0)
            return func_08979A58();
        func_0897A314(0);
    }
    file->requested = count;
    file->received = received;
    return 0;
}

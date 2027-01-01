// What the program calls the computer it runs on.
#ifndef PORT_MACHINE_H
#define PORT_MACHINE_H

// Texts that name it exist twice, because the tools that look for translations read them as they stand.
#ifdef __APPLE__
#define MACHINE_TEXT(pc, mac) mac
#else
#define MACHINE_TEXT(pc, mac) pc
#endif

#endif

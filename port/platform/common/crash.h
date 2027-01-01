// Crashes are always printed. On Linux they can go into an open file as well.
#ifndef PORT_CRASH_H
#define PORT_CRASH_H

#ifndef _WIN32
void Crash_SetFile(int file);
#endif

#endif

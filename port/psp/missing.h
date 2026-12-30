#ifndef PORT_MISSING_H
#define PORT_MISSING_H

#ifdef __cplusplus
extern "C"
#endif
    // Called by a system call nobody has written yet. Logs its name once and returns 0.
    int Psp_Missing(const char *name, int *seen);

#endif

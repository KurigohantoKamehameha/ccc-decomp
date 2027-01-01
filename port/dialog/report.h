// The file a player can add to a report about a problem.
#ifndef PORT_REPORT_H
#define PORT_REPORT_H

#ifdef __cplusplus
extern "C" {
#endif

// Writes the file, shows it in its folder and opens the page for reports. Returns 0 when the file could not be written.
int Report_Make(void);

#ifdef __cplusplus
}
#endif

#endif

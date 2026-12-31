// Reads JSON where it lies in memory. A value is a pointer to its first letter, and 0 when there is none, which every function accepts.
#ifndef PORT_JSON_H
#define PORT_JSON_H

#include <stdint.h>

const char *Json_Find(const char *object, const char *key);
// The elements of a list
const char *Json_First(const char *list);
const char *Json_Next(const char *value);
int64_t Json_GetNumber(const char *value);
// Returns the length, or 0 when this is no text or it does not fit.
int Json_GetText(const char *value, char *out, int size);

#endif

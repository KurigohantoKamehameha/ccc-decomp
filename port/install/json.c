#include "json.h"

#include <stdlib.h>
#include <string.h>

#define MOST_KEY 64

static const char *SkipSpace(const char *p)
{
    return p + strspn(p, " \t\r\n");
}

static const char *SkipText(const char *p)
{
    for (p++; *p && *p != '"'; p++) {
        if (*p == '\\' && p[1])
            p++;
    }
    return *p ? p + 1 : p;
}

static const char *SkipValue(const char *p)
{
    int depth = 0;
    p = SkipSpace(p);
    do {
        if (*p == '"') {
            p = SkipText(p);
        } else if (*p == '{' || *p == '[') {
            depth++;
            p++;
        } else if (*p == '}' || *p == ']') {
            depth--;
            p++;
        } else if (depth) {
            p += *p != 0;
        } else {
            p += strcspn(p, ",]} \t\r\n");
        }
    } while (depth > 0 && *p);
    return p;
}

const char *Json_First(const char *list)
{
    if (!list || (*list != '[' && *list != '{'))
        return 0;
    list = SkipSpace(list + 1);
    return *list && *list != ']' && *list != '}' ? list : 0;
}

const char *Json_Next(const char *value)
{
    value = value ? SkipSpace(SkipValue(value)) : 0;
    return value && *value == ',' ? SkipSpace(value + 1) : 0;
}

const char *Json_Find(const char *object, const char *key)
{
    const char *p = object && *object == '{' ? Json_First(object) : 0;
    while (p && *p == '"') {
        char name[MOST_KEY];
        const int length = Json_GetText(p, name, sizeof(name));
        p = SkipSpace(SkipText(p));
        if (*p != ':')
            return 0;
        p = SkipSpace(p + 1);
        if (length && !strcmp(name, key))
            return p;
        p = Json_Next(p);
    }
    return 0;
}

int64_t Json_GetNumber(const char *value)
{
    return value ? strtoll(value, 0, 10) : 0;
}

int Json_GetText(const char *value, char *out, int size)
{
    static const char letters[] = "nrtbf", meanings[] = "\n\r\t\b\f";
    int length = 0;
    if (!value || *value != '"')
        return 0;
    for (value++; *value && *value != '"'; value++) {
        char letter = *value;
        if (letter == '\\') {
            const char *found = *++value ? strchr(letters, *value) : 0;
            // Letters written as numbers are in no text that is needed here.
            if (!*value || *value == 'u')
                return 0;
            letter = found ? meanings[found - letters] : *value;
        }
        if (length + 1 >= size)
            return 0;
        out[length++] = letter;
    }
    out[length] = 0;
    return *value ? length : 0;
}

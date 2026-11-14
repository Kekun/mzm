#include <assert.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "tiled_string.h"

bool tiledHasSuffix(const char* string, const char* suffix)
{
    int stringLength, suffixLength;

    assert(string != NULL);
    assert(suffix != NULL);

    stringLength = strlen(string);
    suffixLength = strlen(suffix);

    if (stringLength < suffixLength)
        return false;

    return strcmp(&string[stringLength - suffixLength], suffix) == 0;
}

char* tiledStripSuffix(const char* string, const char* suffix)
{
    int stringLength, suffixLength, strippedLength;
    char* stripped;

    assert(string != NULL);
    assert(suffix != NULL);

    stringLength = strlen(string);
    suffixLength = strlen(suffix);
    strippedLength = stringLength - suffixLength;

    if (strippedLength < 0)
        return NULL;

    if (strcmp(&string[strippedLength], suffix) != 0)
        return NULL;

    stripped = malloc(strippedLength + 1);
    strncpy(stripped, string, strippedLength);
    stripped[strippedLength] = '\0';

    return stripped;
}

char* tiledStrlwr(char* str)
{
    for (char* p = str; *p; p++)
    {
        *p = tolower(*p);
    }

    return str;
}

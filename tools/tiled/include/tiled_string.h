#ifndef TILED_STRING_H
#define TILED_STRING_H

#include <stdbool.h>

bool tiledHasSuffix(const char* string, const char* suffix);
char* tiledStripSuffix(const char* string, const char* suffix);
char* tiledStrlwr(char* str);

#endif /* TILED_STRING_H */

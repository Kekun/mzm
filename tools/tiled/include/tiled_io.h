#ifndef TILED_IO_H
#define TILED_IO_H

#include <dirent.h>
#include <stdbool.h>
#include <stdio.h>
#include "tiled_autocleanup.h"

TILED_AUTO_DEFINE(DIR, closedir)
TILED_AUTO_DEFINE(FILE, fclose)

#ifdef _WIN32
#define TILED_DIR_SEPARATOR_CHAR '\\'
#define TILED_DIR_SEPARATOR "\\"
#else
#define TILED_DIR_SEPARATOR_CHAR '/'
#define TILED_DIR_SEPARATOR "/"
#endif

#define TILED_DIR "tiled"
#define BACKGROUNDS_DIR TILED_DIR TILED_DIR_SEPARATOR "backgrounds"
#define ROOMS_DIR TILED_DIR TILED_DIR_SEPARATOR "rooms"
#define TILESETS_DIR TILED_DIR TILED_DIR_SEPARATOR "tilesets"

typedef bool (*TiledDirForeachFunc)(const char* dirPath, const char* childName, void* userData);

bool tiledDirForeach(const char* dirPath, const char* suffix, TiledDirForeachFunc func, void* userData);
char* tiledFileReadAll(const char* path);
char* tiledJoinPath(const char* head, const char* tail);

#endif /* TILED_IO_H */

#include <assert.h>
#include <stdlib.h>
#include "tiled_io.h"
#include "tiled_string.h"

bool tiledDirForeach(const char* dirPath, const char* suffix, TiledDirForeachFunc func, void* userData)
{
    TILED_AUTO(DIR) directory = NULL;
    struct dirent *entry;

    assert(dirPath != NULL);
    assert(func != NULL);

    directory = opendir(dirPath);
    if (directory == NULL)
    {
        fprintf(stderr, "Could not open backgrounds directory");
        return false;
    }

    while ((entry = readdir(directory)) != NULL)
    {
        if (suffix != NULL && !tiledHasSuffix(entry->d_name, suffix))
            continue;

        if (!func(dirPath, entry->d_name, userData))
            break;
    }

    return true;
}

char* tiledFileReadAll(const char* path)
{
    TILED_AUTO(FILE) file;
    long length;
    char *content;

    file = fopen(path, "rb");

    fseek(file, 0, SEEK_END);
    length = ftell(file);

    content = malloc(length + 1);
    fseek(file, 0, SEEK_SET);
    fread(content, length, 1, file);
    content[length] = 0;

    return content;
}

char* tiledJoinPath(const char* head, const char* tail)
{
    char* path = NULL;

    assert(head != NULL);
    assert(tail != NULL);

    asprintf(&path, "%s%s%s", head, TILED_DIR_SEPARATOR, tail);

    return path;
}

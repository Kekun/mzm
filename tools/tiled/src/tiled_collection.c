#include <assert.h>
#include <stdlib.h>
#include "tiled_collection.h"

struct _TiledIntArray {
    int capacity;
    int length;
    int* data;
};

TiledIntArray* tiledIntArrayNew()
{
    TiledIntArray* array = calloc(1, sizeof(TiledIntArray));
    array->capacity = 32;
    array->data = malloc(array->capacity * sizeof(int));
    return array;
}

void tiledIntArrayFree(TiledIntArray* array)
{
    free(array->data);
    free(array);
}

int tiledIntArrayLength(TiledIntArray* array)
{
    return array->length;
}

int tiledIntArrayGet(TiledIntArray* array, int index)
{
    assert(index < array->length);

    return array->data[index];
}

void tiledIntArrayAdd(TiledIntArray* array, int value)
{
    if (array->length == array->capacity) {
        array->capacity *= 2;
        array->data = realloc(array->data, array->capacity * sizeof(int));
    }

    array->data[array->length] = value;
    array->length += 1;
}

typedef struct {
    int key;
    void* value;
} TiledIntPtrKeyValue;

struct _TiledIntPtrDict {
    int capacity;
    int length;
    TiledIntPtrKeyValue* data;
    TiledCollectionFreeFunc valueFreeFunc;
};

TiledIntPtrDict* tiledIntPtrDictNew(TiledCollectionFreeFunc valueFreeFunc)
{
    TiledIntPtrDict* dict = calloc(1, sizeof(TiledIntPtrDict));
    dict->capacity = 32;
    dict->data = malloc(dict->capacity * sizeof(dict->data[0]));
    dict->valueFreeFunc = valueFreeFunc;
    return dict;
}

void tiledIntPtrDictFree(TiledIntPtrDict* dict)
{
    if (dict->valueFreeFunc)
        for (int i = 0; i < dict->length; i++)
            dict->valueFreeFunc(dict->data[i].value);
    free(dict->data);
    free(dict);
}

void* tiledIntPtrDictGet(TiledIntPtrDict* dict, int key)
{
    for (int i = 0; i < dict->length; i++)
        if (dict->data[i].key == key)
            return dict->data[i].value;

    return NULL;
}

void tiledIntPtrDictAdd(TiledIntPtrDict* dict, int key, void* value)
{
    for (int i = 0; i < dict->length; i++)
        if (dict->data[i].key == key)
        {
            if (dict->valueFreeFunc != NULL)
                dict->valueFreeFunc(dict->data[i].value);
            dict->data[i].value = value;
            return;
        }

    if (dict->length == dict->capacity) {
        dict->capacity *= 2;
        dict->data = realloc(dict->data, dict->capacity * sizeof(TiledIntPtrKeyValue));
    }

    dict->data[dict->length].key = key;
    dict->data[dict->length].value = value;
    dict->length += 1;
}

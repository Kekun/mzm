#ifndef TILED_COLLECTION_H
#define TILED_COLLECTION_H

typedef void (*TiledCollectionFreeFunc)(void* item);

typedef struct _TiledIntArray TiledIntArray;

TiledIntArray* tiledIntArrayNew();
void tiledIntArrayFree(TiledIntArray* array);
int tiledIntArrayLength(TiledIntArray* array);
int tiledIntArrayGet(TiledIntArray* array, int index);
void tiledIntArrayAdd(TiledIntArray* array, int value);

typedef struct _TiledIntPtrDict TiledIntPtrDict;

TiledIntPtrDict* tiledIntPtrDictNew(TiledCollectionFreeFunc valueFreeFunc);
void tiledIntPtrDictFree(TiledIntPtrDict* dict);
void* tiledIntPtrDictGet(TiledIntPtrDict* dict, int key);
void tiledIntPtrDictAdd(TiledIntPtrDict* dict, int key, void* value);

#endif /* TILED_COLLECTION_H */

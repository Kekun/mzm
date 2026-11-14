#ifndef TILED_AUTOCLEANUP_H
#define TILED_AUTOCLEANUP_H

extern void free (void*);

static inline void
_tiledAutoFree (void* pp)
{
    void** ptr = (void**)pp;
    if (*ptr) free(*ptr);
}

#define TILED_AUTOFREE __attribute__((cleanup(_tiledAutoFree)))

#define TILED_AUTO(TypeName) \
    __attribute__((cleanup(_tiledAutoCleanup ## TypeName))) \
    _tiledAuto ## TypeName

#define TILED_AUTO_DEFINE(TypeName, freeFunc) \
    typedef TypeName *_tiledAuto ## TypeName; \
    static inline void _tiledAutoCleanup ## TypeName (TypeName** pp) \
    { if (*pp) (freeFunc)(*pp); }

static inline void*
tiledStealPtr(void* pp)
{
    void** ptr = (void**)pp;
    void* ref = *ptr;
    *ptr = (void*)0;
    return ref;
}

#define tiledStealPtr(pp) ((typeof(*pp)) tiledStealPtr(pp))

#endif /* TILED_AUTOCLEANUP_H */

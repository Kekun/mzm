#ifndef TC_AUTOCLEANUP_H
#define TC_AUTOCLEANUP_H

extern void free (void*);

static inline void
_tcAutoFree (void* pp)
{
    void** ptr = (void**)pp;
    if (*ptr) free(*ptr);
}

#define TC_AUTOFREE __attribute__((cleanup(_tcAutoFree)))

#define TC_AUTO(TypeName) \
    __attribute__((cleanup(_tcAutoCleanup ## TypeName))) \
    _tcAuto ## TypeName

#define TC_AUTO_DEFINE(TypeName, freeFunc) \
    typedef TypeName *_tcAuto ## TypeName; \
    static inline void _tcAutoCleanup ## TypeName (TypeName** pp) \
    { if (*pp) (freeFunc)(*pp); }

static inline void*
tcStealPtr(void* pp)
{
    void** ptr = (void**)pp;
    void* ref = *ptr;
    *ptr = (void*)0;
    return ref;
}

#define tcStealPtr(pp) ((typeof(*pp)) tcStealPtr(pp))

#endif /* TC_AUTOCLEANUP_H */

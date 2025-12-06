/* stddef.h stub for IntelliSense */
#ifndef _STDDEF_H
#define _STDDEF_H

/* Standard types */
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef int wchar_t;
typedef wchar_t wint_t;

/* NULL pointer */
#ifndef NULL
#define NULL ((void *)0)
#endif

/* Offset of structure member */
#ifndef offsetof
#define offsetof(type, member) ((size_t) &((type *)0)->member)
#endif

#endif /* _STDDEF_H */


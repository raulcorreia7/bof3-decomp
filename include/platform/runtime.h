#ifndef PLATFORM_RUNTIME_H
#define PLATFORM_RUNTIME_H

#include "platform/config.h"
/* The build selects PsyQ 3.7, the generated SDK, or a port's runtime.
 * PsyQ string.h includes strings.h and memory.h. */
#include <stdio.h>
#include <string.h>

/* Text buffers use u8. PsyQ sprintf takes char pointers. GCC 2.7.2 predates
 * standard variadic macros. Calls without arguments use TEXT_FormatLiteral. */
#if PSX_ABI
  #define TEXT_Format(dest, fmt, args...) sprintf((char*)(dest), (char*)(fmt), args)
  #define TEXT_FormatLiteral(dest, fmt)   sprintf((char*)(dest), (char*)(fmt))
#else
  #include "platform/attributes.h"
  #include <stdarg.h>
  #if defined(_MSC_VER)
    #define BOF3_RUNTIME_INLINE static __inline
  #else
    #define BOF3_RUNTIME_INLINE static __inline__
  #endif
PORT_HELPER BOF3_RUNTIME_INLINE int bof3_text_format(void* dest, const void* fmt, ...) {
    va_list args;
    int     rc;
    va_start(args, fmt);
    rc = vsprintf((char*)dest, (const char*)fmt, args);
    va_end(args);
    return rc;
}

  #define TEXT_Format(dest, fmt, ...)   bof3_text_format((dest), (fmt), __VA_ARGS__)
  #define TEXT_FormatLiteral(dest, fmt) strcpy((char*)(dest), (const char*)(fmt))
#endif

/* PsyQ declares both read-only arguments as char pointers. */
#define TEXT_CompareN(left, right, count) strncmp((char*)(left), (char*)(right), (count))

#endif

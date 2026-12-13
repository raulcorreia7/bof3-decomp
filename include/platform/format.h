#ifndef PLATFORM_FORMAT_H
#define PLATFORM_FORMAT_H

#include "platform/config.h"
#include <stdio.h>

/* Text buffers use u8. PsyQ sprintf takes char pointers. GCC 2.7.2 predates
 * standard variadic macros. Calls without arguments use TEXT_FormatLiteral. */
#if DECOMP_PSX_ABI
#define TEXT_Format(dest, fmt, args...) sprintf((char*)(dest), (char*)(fmt), args)
#else
#define TEXT_Format(dest, fmt, ...) sprintf((char*)(dest), (char*)(fmt), __VA_ARGS__)
#endif
#define TEXT_FormatLiteral(dest, fmt) sprintf((char*)(dest), (char*)(fmt))

#endif

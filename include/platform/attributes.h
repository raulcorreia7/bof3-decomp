#ifndef PLATFORM_ATTRIBUTES_H
#define PLATFORM_ATTRIBUTES_H

#include "platform/config.h"

/* Legacy suffix alignment for PS1 data-section declarations (GCC/Clang). */
#if defined(__GNUC__) || defined(__clang__)
  #define ALIGNED(n) __attribute__((aligned(n)))
#else
  #define ALIGNED(n)
#endif

/* Strict-aliasing exemption for LO/HI width views on modern GCC/Clang hosts;
 * GCC 2.7.2 predates __may_alias__ and uses plain integer types. */
#if !PSX_ABI && (defined(__GNUC__) || defined(__clang__))
  #define MAY_ALIAS __attribute__((__may_alias__))
#else
  #define MAY_ALIAS
#endif

/*
 * Non-retail function provenance qualifiers (zero-cost markers mirroring MATCH):
 *   PORT_HELPER: 64-bit/host portability seam helper (not original PS1 retail code).
 *   FIX_HELPER:  non-retail bugfix helper active only when !MATCHING.
 *   SEAM_HELPER: host presentation/viewport/text seam helper (not retail code).
 *   MOD_HELPER:  modding/hook ABI helper (not retail code).
 */
#define PORT_HELPER
#define FIX_HELPER
#define SEAM_HELPER
#define MOD_HELPER

#endif

/* SPDX-License-Identifier: LicenseRef-Pinscope-Device-1.0
 * Copyright (c) 2026 Pinscope. See LICENSE: for use with the Pinscope service only. */
/*
 * Configuration of mlkem-native (src/mlkem, Apache-2.0 OR ISC OR MIT) for the
 * post-quantum handshake: ML-KEM-768, portable C only, and only the two
 * operations a device does (make a key pair, decapsulate). The large working
 * buffers come from the heap for the moment of the handshake, so the task
 * stack and the idle RAM stay as they are.
 */
#ifndef PS_MLKEM_CONFIG_H
#define PS_MLKEM_CONFIG_H

#define MLK_CONFIG_PARAMETER_SET 768
#define MLK_CONFIG_NAMESPACE_PREFIX ps_mlkem
#define MLK_CONFIG_NO_ASM
#define MLK_CONFIG_NO_ENCAPS_API
#define MLK_CONFIG_INTERNAL_API_QUALIFIER static

#if !defined(__ASSEMBLER__)
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

void ps_port_random(void *buf, size_t len);

#define MLK_CONFIG_CUSTOM_RANDOMBYTES
static inline int mlk_randombytes(uint8_t *out, size_t len)
{
    ps_port_random(out, len);
    return 0;
}

/* Secrets wiped through a volatile pointer, so the compiler cannot drop it. */
#define MLK_CONFIG_CUSTOM_ZEROIZE
static inline void mlk_zeroize(void *ptr, size_t len)
{
    volatile uint8_t *p = (volatile uint8_t *)ptr;
    while (len--) {
        *p++ = 0;
    }
}

#define MLK_CONFIG_CUSTOM_ALLOC_FREE
#define MLK_CUSTOM_ALLOC(v, T, N) T *(v) = (T *)malloc(sizeof(T) * (N))
#define MLK_CUSTOM_FREE(v, T, N) free(v)
#endif

#endif

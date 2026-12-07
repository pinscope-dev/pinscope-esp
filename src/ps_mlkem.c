/* SPDX-License-Identifier: LicenseRef-Pinscope-Device-1.0
 * Copyright (c) 2026 Pinscope. See LICENSE: for use with the Pinscope service only. */
/*
 * ML-KEM-768 (FIPS 203) for the post-quantum handshake, built from
 * mlkem-native as one translation unit (see ps_mlkem_config.h). Nothing else
 * refers to this file, so the linker leaves it out unless the firmware calls
 * pinscope_use_post_quantum().
 */
#include "pinscope.h"
#include "ps_crypto.h"

#define MLK_CONFIG_FILE "ps_mlkem_config.h"
#include "../mlkem/mlkem_native.c" /* outside src/, so Arduino and PlatformIO do not build its files one by one */

static int keypair(uint8_t pk[PS_KEM_PUB], uint8_t sk[PS_KEM_SECRET])
{
    return ps_mlkem_keypair(pk, sk) == 0 ? 0 : -1;
}

static int dec(uint8_t ss[32], const uint8_t ct[PS_KEM_CT], const uint8_t sk[PS_KEM_SECRET])
{
    return ps_mlkem_dec(ss, ct, sk) == 0 ? 0 : -1;
}

void pinscope_use_post_quantum(void)
{
    static const ps_kem_t kem = { keypair, dec };
    ps_kem = &kem;
}

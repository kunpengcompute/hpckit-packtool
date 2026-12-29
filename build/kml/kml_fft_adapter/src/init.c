/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2022-2026. All rights reserved.
 *
 * Description: Constructor/destructor for automatic KML FFT platform
 *              initialization and finalization.
 */

#include "platform_check.h"

__attribute__((constructor)) static void fft_platform_ctor(void)
{
    FFTPlatformInit();
}

__attribute__((destructor)) static void fft_platform_dtor(void)
{
    FFTPlatformFini();
}

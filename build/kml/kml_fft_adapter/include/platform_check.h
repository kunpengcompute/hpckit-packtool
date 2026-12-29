/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2022-2026. All rights reserved.
 *
 * Description: Platform detection and CPU-specific library path
 *              resolution for the KML KFFT adapter.
 */

#ifndef __PLATFORM_CHECK_H__
#define __PLATFORM_CHECK_H__

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    CPU_UNKNOWN = 0,
    CPU_KUNPENG_920,   /* 0xD01 - 920    -> neon */
    CPU_KUNPENG_920B,  /* 0xD02 - 920B   -> sve  */
    CPU_KUNPENG_920C,  /* 0xD03 - 920C   -> sve  */
    CPU_KUNPENG_920F,  /* 0xD22 - 920F   -> sve512 */
    CPU_KUNPENG_920G,  /* 0xD06 - 920G   -> sve  */
} CPU_TYPE;

#define MIDR_PART_KUNPENG_920  0xD01
#define MIDR_PART_KUNPENG_920B 0xD02
#define MIDR_PART_KUNPENG_920C 0xD03
#define MIDR_PART_KUNPENG_920F 0xD22
#define MIDR_PART_KUNPENG_920G 0xD06

CPU_TYPE KunpengDetectCpu(void);

const char* KunpengGetPlatformDir(CPU_TYPE cpu);

int GetOwnLibPath(char *buf, size_t size);

int FindSoFiles(const char *dir, char results[][1024], int max_count);

int FFTPlatformInit(void);

void FFTPlatformFini(void);

#ifdef __cplusplus
}
#endif

#endif /* __PLATFORM_CHECK_H__ */

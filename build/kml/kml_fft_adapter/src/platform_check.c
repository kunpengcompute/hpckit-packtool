/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2022-2026. All rights reserved.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#include <dirent.h>
#include <link.h>
#include <errno.h>
#include "kml_dispatch.h"
#include "platform_check.h"
#define MAX_SO_HANDLES 64
#define MAX_SO_FILES 128
#define PATH_BUF_SIZE 1024
#define MIDR_PART_NUM_SHIFT 4U
#define SO_EXT_LEN 3U

static void *g_so_handles[MAX_SO_HANDLES];
static int g_so_handle_count = 0;

CPU_TYPE KunpengDetectCpu(void)
{
    unsigned long midr;
    unsigned long part;

    __asm__ volatile("mrs %0, MIDR_EL1" : "=r"(midr));

    part = (midr >> MIDR_PART_NUM_SHIFT) & 0xFFF;

    switch (part) {
        case MIDR_PART_KUNPENG_920:
            return CPU_KUNPENG_920;
        case MIDR_PART_KUNPENG_920B:
            return CPU_KUNPENG_920B;
        case MIDR_PART_KUNPENG_920C:
            return CPU_KUNPENG_920C;
        case MIDR_PART_KUNPENG_920F:
            return CPU_KUNPENG_920F;
        case MIDR_PART_KUNPENG_920G:
            return CPU_KUNPENG_920G;
        default:
            fprintf(stderr,
                    "[KML FFT] WARNING: Unknown CPU part 0x%03lX, "
                    "defaulting to NEON path\n",
                    part);
            return CPU_UNKNOWN;
    }
}

const char *KunpengGetPlatformDir(CPU_TYPE cpu)
{
    switch (cpu) {
        case CPU_KUNPENG_920:
            return "neon";
        case CPU_KUNPENG_920B:
            return "sve";
        case CPU_KUNPENG_920C:
            return "sve";
        case CPU_KUNPENG_920F:
            return "sve512";
        case CPU_KUNPENG_920G:
            return "sve_no_f64mm";
        case CPU_UNKNOWN:
        default:
            return "neon";
    }
}

int GetOwnLibPath(char *buf, size_t size)
{
    Dl_info info;
    int ret;
    char *slash;

    if (buf == NULL || size == 0) {
        return -1;
    }

    if (!dladdr((void *)GetOwnLibPath, &info)) {
        return -1;
    }

    if (info.dli_fname == NULL) {
        return -1;
    }

    ret = snprintf(buf, size, "%s", info.dli_fname);
    if (ret < 0 || (size_t)ret >= size) {
        return -1;
    }

    slash = strrchr(buf, '/');
    if (slash == NULL) {
        return -1;
    }

    *slash = '\0';

    return 0;
}

int FindSoFiles(const char *dir, char results[][1024], int max_count)
{
    DIR *dp;
    struct dirent *entry;
    int count = 0;
    char full_path[PATH_BUF_SIZE];

    if (dir == NULL || results == NULL || max_count <= 0) {
        return -1;
    }

    dp = opendir(dir);
    if (dp == NULL) {
        return -1;
    }

    while ((entry = readdir(dp)) != NULL && count < max_count) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        int n = snprintf(full_path, sizeof(full_path), "%s/%s", dir, entry->d_name);
        if (n < 0 || (size_t)n >= sizeof(full_path)) {
            continue;
        }

        if (entry->d_type == DT_DIR) {
            int sub = FindSoFiles(full_path, results + count, max_count - count);
            if (sub > 0) {
                count += sub;
            }
        } else if (entry->d_type == DT_REG || entry->d_type == DT_LNK) {
            size_t len = strlen(entry->d_name);
            if (len > SO_EXT_LEN && strcmp(entry->d_name + len - SO_EXT_LEN, ".so") == 0) {
                snprintf(results[count], sizeof(results[count]), "%s", full_path);
                count++;
            }
        }
    }

    closedir(dp);
    return count;
}

int FFTPlatformInit(void)
{
    CPU_TYPE cpu;
    const char *platform_dir;
    char own_path[PATH_BUF_SIZE];
    char lib_dir[PATH_BUF_SIZE];
    char search_dir[PATH_BUF_SIZE];
    void *handle;
    char *err;

    cpu = KunpengDetectCpu();
    platform_dir = KunpengGetPlatformDir(cpu);

    if (GetOwnLibPath(own_path, sizeof(own_path)) != 0) {
        fprintf(stderr, "[KML FFT] ERROR: Cannot determine own library path\n");
        return -1;
    }

    snprintf(lib_dir, sizeof(lib_dir), "%s", own_path);

    {
        char *last_slash = strrchr(lib_dir, '/');
        if (last_slash && strcmp(last_slash + 1, "noarch") == 0) {
            *last_slash = '\0';
        }
    }

    {
        char *last_slash = strrchr(lib_dir, '/');
        if (last_slash && strcmp(last_slash + 1, "lib") == 0) {
        }
    }

    int ret = snprintf(search_dir, sizeof(search_dir), "%s/%s", lib_dir, platform_dir);
    if (ret < 0 || (size_t)ret >= sizeof(search_dir)) {
        fprintf(stderr, "[KML FFT] ERROR: Path too long\n");
        return -1;
    }
    /* Runtime CPU detection has already picked the per-ISA directory
     * (search_dir).  The adapter is compiled for exactly one precision, so
     * the KML library filename is fixed: FP64 -> libkfft.so, FP32 ->
     * libkfftf.so.  Load only that one file and never scan the directory:
     * trying every .so would dlopen unrelated KML libraries (solver,
     * scalapack, mpi, ...) and flood stderr with their missing-dependency
     * errors, and it would make the double/float choice depend on the
     * directory's filename ordering instead of an explicit guarantee. */
    {
        char kfft_path[PATH_BUF_SIZE];
#if defined(FFT_FP32)
        const char *kfft_name = "libkfftf.so";
#else
        const char *kfft_name = "libkfft.so";
#endif
        int plen = snprintf(kfft_path, sizeof(kfft_path), "%s/%s", search_dir, kfft_name);
        if (plen < 0 || (size_t)plen >= sizeof(kfft_path)) {
            fprintf(stderr, "[KML FFT] ERROR: Path too long\n");
            return -1;
        }

        handle = dlopen(kfft_path, RTLD_NOW | RTLD_GLOBAL);
        if (handle == NULL) {
            err = dlerror();
            fprintf(stderr, "[KML FFT] ERROR: dlopen(%s) failed: %s\n", kfft_path, err ? err : "unknown error");
            return -1;
        }

        g_so_handles[g_so_handle_count++] = handle;

        /* Resolve every KML symbol into g_kml_api before any fftw_* entry
         * point can be reached by the caller. */
        if (KMLDispatchLoad(handle) != 0) {
            fprintf(stderr,
                    "[KML FFT] ERROR: %s loaded but the dispatch"
                    " table is incomplete\n",
                    kfft_path);
            return -1;
        }
    }
    return 0;
}

void FFTPlatformFini(void)
{
    int i;
    for (i = 0; i < g_so_handle_count; i++) {
        if (g_so_handles[i]) {
            dlclose(g_so_handles[i]);
            g_so_handles[i] = NULL;
        }
    }
    g_so_handle_count = 0;
}

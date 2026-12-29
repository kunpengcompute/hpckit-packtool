/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2022-2026. All rights reserved.
 *
 * Description: kml_dispatch.c - runtime dispatch table and forwarding
 *              wrappers for KML KFFT.
 * This translation unit is the only place that knows the concrete libkfft
 * symbol addresses.  Everything the adapter needs is stood up in one pass:
 *
 *   1. g_kml_api               - the function pointer table (see kml_dispatch.h)
 *   2. KMLDispatchLoad(handle) - dlsym() every symbol out of the dlopen'ed
 *                                per-CPU libkfft.so into g_kml_api
 *   3. forwarding wrappers     - kml_fft_plan_dft(...) etc. that just bounce to
 *                                g_kml_api.xx; generated from the same list so
 *                                every existing KML(name)(...) call site in the
 *                                adapter keeps compiling and working unchanged.
 *
 * Because every symbol is resolved at runtime and only referenced through
 * function pointers, the built libfftw3.so has NO NEEDED dependency on
 * libkfft.so.1 (ldd no longer reports "not found") and the correct ISA
 * variant (neon / sve / sve512) is chosen per CPU on the target machine.
 */
#include <stdio.h>
#include <dlfcn.h>
#include "kml_dispatch.h"

/* Two-level stringification: expand KML(name) first, then turn it into a
 * literal so the dlsym key matches the real exported symbol name
 * ("kml_fft_plan_dft" for double, "kml_fftf_plan_dft" for float). */
#define KML_STR2(x) #x
#define KML_STR(x)  KML_STR2(x)

/* Shared library handle currently bound to g_kml_api (diagnostic only). */
void *g_kml_handle = NULL;

/* The one-and-only dispatch table, consumed by the wrappers below. */
kml_api_t g_kml_api = { 0 };

int KMLDispatchLoad(void *handle)
{
    int rc = 0;

    if (handle == NULL) {
        return -1;
    }

#define KML_API_LOAD(name, ret, params, args)                                \
    do {                                                                     \
        g_kml_api.name = (ret (*) params)dlsym(handle, KML_STR(KML(name)));  \
        if (g_kml_api.name == NULL) {                                        \
            fprintf(stderr, "[KML FFT] ERROR: dlsym(%s) failed: %s\n",       \
                    KML_STR(KML(name)), dlerror());                          \
            rc = -1;                                                         \
        }                                                                    \
    } while (0);

    KML_API_LIST(KML_API_LOAD)
#undef KML_API_LOAD

    if (rc == 0)
        g_kml_handle = handle;
    return rc;
}

/* ------------------------------------------------------------------ *
 * Forwarding wrappers.
 *
 * Each one is a tiny, visibility-hidden function whose name IS the KML symbol
 * (kml_fft_plan_dft ...).  The existing call sites (c2c.c, c2r.c, execute.c,
 * fortran_wrapper.c, ...) call these by name exactly as before; the body just
 * redirects to the runtime-resolved real implementation.
 *
 * hidden visibility guarantees the linker never emits an undefined-symbol
 * reference to libkfft and that these glue functions cannot be interposed by
 * the dlopen'ed (RTLD_GLOBAL) libkfft.
 * ------------------------------------------------------------------ */
#define KML_API_HIDDEN __attribute__((visibility("hidden")))

#define KML_API_WRAP(name, ret, params, args)                                \
    KML_API_HIDDEN ret KML(name) params { return g_kml_api.name args; }

KML_API_LIST(KML_API_WRAP)
#undef KML_API_WRAP
#undef KML_API_HIDDEN

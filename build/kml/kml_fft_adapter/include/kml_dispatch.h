/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2022-2026. All rights reserved.
 *
 * Description: kml_dispatch.h - runtime dispatch of the KML KFFT library
 * through dlsym.

 * The FFTW-compatible adapter (libfftw3.so / libfftw3f.so) must NOT be
 * linked against libkfft.so at build time, otherwise ldd would show a
 * hard "libkfft.so.1 => not found" dependency and loading would fail even
 * though platform_check dlopens the correct per-CPU library at runtime.
 *
 * Instead every kml_fft_* call inside this adapter goes through a function
 * pointer table (g_kml_api) that is populated by KMLDispatchLoad() right
 * after the per-CPU libkfft.so has been dlopen'ed.  The master symbol table
 * below (KML_API_LIST) is written once with the X-macro trick and drives:
 *   1. the function-pointer struct fields / typedefs,
 *   2. the dlsym() binding code,
 *   3. the thin forwarding wrappers (kml_fft_plan_dft(...) etc.) so that the
 *      existing KML(name)(...) call sites inside the adapter need no change.
 *
 * All three are generated from the SAME list, so there is a single source of
 * truth for the API surface and no way for a declaration and its dlsym
 * binding to drift apart.
 */
#ifndef KML_DISPATCH_H
#define KML_DISPATCH_H

#include <stddef.h>
#include "kfft.h"
#include "fft_type.h"

/* ------------------------------------------------------------------ *
 * Master symbol table.
 *
 * The X-macro list is replayed with KML_API_*() consumer macros.  Each row
 * carries:
 *   name   - plain token, e.g. plan_dft  (KML(name) -> kml_fft_plan_dft /
 *            kml_fftf_plan_dft, FP -> double/float),
 *   ret    - return type,
 *   params - full parameter list (for typedefs and wrapper definitions),
 *   args   - argument list forwarded to the real libkfft function.
 * ------------------------------------------------------------------ */
#define KML_API_LIST(X)                                                     \
    /* complex-to-complex plans */                                          \
    X(plan_dft,        KML(plan),                                           \
      (int rank, const int *n, KML(complex) *in, KML(complex) *out,         \
       int sign, unsigned flags),                                           \
      (rank, n, in, out, sign, flags))                                      \
    X(plan_dft_1d,     KML(plan),                                           \
      (int n, KML(complex) *in, KML(complex) *out,                          \
       int sign, unsigned flags),                                           \
      (n, in, out, sign, flags))                                            \
    X(plan_dft_2d,     KML(plan),                                           \
      (int n0, int n1, KML(complex) *in, KML(complex) *out,                 \
       int sign, unsigned flags),                                           \
      (n0, n1, in, out, sign, flags))                                       \
    X(plan_dft_3d,     KML(plan),                                           \
      (int n0, int n1, int n2, KML(complex) *in, KML(complex) *out,         \
       int sign, unsigned flags),                                           \
      (n0, n1, n2, in, out, sign, flags))                                   \
    X(plan_many_dft,   KML(plan),                                           \
      (int rank, const int *n, int howmany, KML(complex) *in,               \
       const int *inembed, int istride, int idist, KML(complex) *out,       \
       const int *onembed, int ostride, int odist, int sign, unsigned flags), \
      (rank, n, howmany, in, inembed, istride, idist, out, onembed,         \
       ostride, odist, sign, flags))                                        \
    /* real-to-complex plans */                                             \
    X(plan_dft_r2c,    KML(plan),                                           \
      (int rank, const int *n, FP *in, KML(complex) *out, unsigned flags),  \
      (rank, n, in, out, flags))                                            \
    X(plan_dft_r2c_1d, KML(plan),                                           \
      (int n, FP *in, KML(complex) *out, unsigned flags), (n, in, out, flags)) \
    X(plan_dft_r2c_2d, KML(plan),                                           \
      (int n0, int n1, FP *in, KML(complex) *out, unsigned flags),          \
      (n0, n1, in, out, flags))                                             \
    X(plan_dft_r2c_3d, KML(plan),                                           \
      (int n0, int n1, int n2, FP *in, KML(complex) *out, unsigned flags),  \
      (n0, n1, n2, in, out, flags))                                         \
    X(plan_many_dft_r2c, KML(plan),                                         \
      (int rank, const int *n, int howmany, FP *in, const int *inembed,     \
       int istride, int idist, KML(complex) *out, const int *onembed,       \
       int ostride, int odist, unsigned flags),                             \
      (rank, n, howmany, in, inembed, istride, idist, out, onembed,         \
       ostride, odist, flags))                                              \
    /* complex-to-real plans */                                             \
    X(plan_dft_c2r,    KML(plan),                                           \
      (int rank, const int *n, KML(complex) *in, FP *out, unsigned flags),  \
      (rank, n, in, out, flags))                                            \
    X(plan_dft_c2r_1d, KML(plan),                                           \
      (int n, KML(complex) *in, FP *out, unsigned flags), (n, in, out, flags)) \
    X(plan_dft_c2r_2d, KML(plan),                                           \
      (int n0, int n1, KML(complex) *in, FP *out, unsigned flags),          \
      (n0, n1, in, out, flags))                                             \
    X(plan_dft_c2r_3d, KML(plan),                                           \
      (int n0, int n1, int n2, KML(complex) *in, FP *out, unsigned flags),  \
      (n0, n1, n2, in, out, flags))                                         \
    X(plan_many_dft_c2r, KML(plan),                                         \
      (int rank, const int *n, int howmany, KML(complex) *in,               \
       const int *inembed, int istride, int idist, FP *out,                 \
       const int *onembed, int ostride, int odist, unsigned flags),         \
      (rank, n, howmany, in, inembed, istride, idist, out, onembed,         \
       ostride, odist, flags))                                              \
    /* real-to-real plans */                                                \
    X(plan_r2r,        KML(plan),                                           \
      (int rank, const int *n, FP *in, FP *out, const KML(r2r_kind) *kind,  \
       unsigned flags),                                                     \
      (rank, n, in, out, kind, flags))                                      \
    X(plan_r2r_1d,     KML(plan),                                           \
      (int n, FP *in, FP *out, KML(r2r_kind) kind, unsigned flags),         \
      (n, in, out, kind, flags))                                            \
    X(plan_r2r_2d,     KML(plan),                                           \
      (int n0, int n1, FP *in, FP *out, KML(r2r_kind) kind0,                \
       KML(r2r_kind) kind1, unsigned flags),                                \
      (n0, n1, in, out, kind0, kind1, flags))                               \
    X(plan_r2r_3d,     KML(plan),                                           \
      (int n0, int n1, int n2, FP *in, FP *out, KML(r2r_kind) kind0,        \
       KML(r2r_kind) kind1, KML(r2r_kind) kind2, unsigned flags),           \
      (n0, n1, n2, in, out, kind0, kind1, kind2, flags))                    \
    X(plan_many_r2r,   KML(plan),                                           \
      (int rank, const int *n, int howmany, FP *in, const int *inembed,     \
       int istride, int idist, FP *out, const int *onembed, int ostride,    \
       int odist, const KML(r2r_kind) *kind, unsigned flags),               \
      (rank, n, howmany, in, inembed, istride, idist, out, onembed,         \
       ostride, odist, kind, flags))                                        \
    /* guru plans (iodim) */                                                \
    X(plan_guru_dft,   KML(plan),                                           \
      (int rank, const KML(iodim) *dims, int howmany_rank,                  \
       const KML(iodim) *howmany_dims, KML(complex) *in, KML(complex) *out, \
       int sign, unsigned flags),                                           \
      (rank, dims, howmany_rank, howmany_dims, in, out, sign, flags))       \
    X(plan_guru_split_dft, KML(plan),                                       \
      (int rank, const KML(iodim) *dims, int howmany_rank,                  \
       const KML(iodim) *howmany_dims, FP *ri, FP *ii, FP *ro, FP *io,      \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, ri, ii, ro, io, flags))      \
    X(plan_guru_dft_r2c, KML(plan),                                         \
      (int rank, const KML(iodim) *dims, int howmany_rank,                  \
       const KML(iodim) *howmany_dims, FP *in, KML(complex) *out,           \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, in, out, flags))             \
    X(plan_guru_split_dft_r2c, KML(plan),                                   \
      (int rank, const KML(iodim) *dims, int howmany_rank,                  \
       const KML(iodim) *howmany_dims, FP *in, FP *ro, FP *io,              \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, in, ro, io, flags))          \
    X(plan_guru_dft_c2r, KML(plan),                                         \
      (int rank, const KML(iodim) *dims, int howmany_rank,                  \
       const KML(iodim) *howmany_dims, KML(complex) *in, FP *out,           \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, in, out, flags))             \
    X(plan_guru_split_dft_c2r, KML(plan),                                   \
      (int rank, const KML(iodim) *dims, int howmany_rank,                  \
       const KML(iodim) *howmany_dims, FP *ri, FP *ii, FP *out,             \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, ri, ii, out, flags))         \
    X(plan_guru_r2r,   KML(plan),                                           \
      (int rank, const KML(iodim) *dims, int howmany_rank,                  \
       const KML(iodim) *howmany_dims, FP *in, FP *out,                     \
       const KML(r2r_kind) *kind, unsigned flags),                          \
      (rank, dims, howmany_rank, howmany_dims, in, out, kind, flags))       \
    /* guru64 plans (iodim64) */                                            \
    X(plan_guru64_dft, KML(plan),                                           \
      (int rank, const KML(iodim64) *dims, int howmany_rank,                \
       const KML(iodim64) *howmany_dims, KML(complex) *in, KML(complex) *out, \
       int sign, unsigned flags),                                           \
      (rank, dims, howmany_rank, howmany_dims, in, out, sign, flags))       \
    X(plan_guru64_split_dft, KML(plan),                                     \
      (int rank, const KML(iodim64) *dims, int howmany_rank,                \
       const KML(iodim64) *howmany_dims, FP *ri, FP *ii, FP *ro, FP *io,    \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, ri, ii, ro, io, flags))      \
    X(plan_guru64_dft_r2c, KML(plan),                                       \
      (int rank, const KML(iodim64) *dims, int howmany_rank,                \
       const KML(iodim64) *howmany_dims, FP *in, KML(complex) *out,         \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, in, out, flags))             \
    X(plan_guru64_split_dft_r2c, KML(plan),                                 \
      (int rank, const KML(iodim64) *dims, int howmany_rank,                \
       const KML(iodim64) *howmany_dims, FP *in, FP *ro, FP *io,            \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, in, ro, io, flags))          \
    X(plan_guru64_dft_c2r, KML(plan),                                       \
      (int rank, const KML(iodim64) *dims, int howmany_rank,                \
       const KML(iodim64) *howmany_dims, KML(complex) *in, FP *out,         \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, in, out, flags))             \
    X(plan_guru64_split_dft_c2r, KML(plan),                                 \
      (int rank, const KML(iodim64) *dims, int howmany_rank,                \
       const KML(iodim64) *howmany_dims, FP *ri, FP *ii, FP *out,           \
       unsigned flags),                                                     \
      (rank, dims, howmany_rank, howmany_dims, ri, ii, out, flags))         \
    X(plan_guru64_r2r, KML(plan),                                           \
      (int rank, const KML(iodim64) *dims, int howmany_rank,                \
       const KML(iodim64) *howmany_dims, FP *in, FP *out,                   \
       const KML(r2r_kind) *kind, unsigned flags),                          \
      (rank, dims, howmany_rank, howmany_dims, in, out, kind, flags))       \
    /* execution */                                                         \
    X(execute,           void, (const KML(plan) p), (p))                    \
    X(execute_dft,       void, (const KML(plan) p, KML(complex) *in,        \
                                KML(complex) *out), (p, in, out))           \
    X(execute_dft_r2c,   void, (const KML(plan) p, FP *in, KML(complex) *out), \
      (p, in, out))                                                         \
    X(execute_dft_c2r,   void, (const KML(plan) p, KML(complex) *in, FP *out), \
      (p, in, out))                                                         \
    X(execute_r2r,       void, (const KML(plan) p, FP *in, FP *out), (p, in, out)) \
    X(execute_split_dft, void, (const KML(plan) p, FP *ri, FP *ii,          \
                                FP *ro, FP *io), (p, ri, ii, ro, io))       \
    X(execute_split_dft_r2c, void, (const KML(plan) p, FP *in, FP *ro,      \
                                    FP *io), (p, in, ro, io))               \
    X(execute_split_dft_c2r, void, (const KML(plan) p, FP *ri, FP *ii,      \
                                    FP *out), (p, ri, ii, out))             \
    /* lifecycle / threading / memory */                                    \
    X(destroy_plan,      void, (KML(plan) p), (p))                          \
    X(plan_with_nthreads, void, (int nthreads), (nthreads))                 \
    X(init_threads,      int,  (void), ())                                   \
    X(cleanup_threads,   void, (void), ())                                   \
    X(malloc,            void *, (size_t n), (n))                            \
    X(free,              void,  (void *p), (p))

/* ------------------------------------------------------------------ *
 * Function-pointer table.  Replay the list once to declare one member per
 * symbol; the typedef is the exact prototype so the pointer type always
 * matches the real libkfft function signature.
 * ------------------------------------------------------------------ */
typedef struct kml_api {
#define KML_API_PTR(name, ret, params, args) ret (*(name)) params;
    KML_API_LIST(KML_API_PTR)
#undef KML_API_PTR
} kml_api_t;

/* The single runtime dispatch table used by the generated wrappers. */
extern kml_api_t g_kml_api;

/*
 * Populate g_kml_api from an already-dlopen'ed libkfft handle.
 * Returns 0 on success, or -1 (printing a diagnostic for the first missing
 * symbol) if any required symbol is absent.
 */
int KMLDispatchLoad(void *handle);

#endif /* KML_DISPATCH_H */

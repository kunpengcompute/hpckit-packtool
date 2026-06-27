/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 */
#ifndef HYPRE_HEADER
#define HYPRE_HEADER

#include <math.h>
#include "mpi.h"
#include "kml_scaiss.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int HYPRE_BigInt;  // KML暂不支持int64
typedef int HYPRE_Int;

#if defined(HYPRE_SINGLE)
typedef float HYPRE_Complex;
typedef float HYPRE_Real;
#define SUFFIX SI
#define DT S
#else
typedef double HYPRE_Complex;
typedef double HYPRE_Real;
#define SUFFIX DI
#define DT D
#endif

#define mjoin2(a, b) a##b
#define MJOIN2(a, b) mjoin2(a, b)
#define mjoin3(a, b, c) a##b##c
#define MJOIN3(a, b, c) mjoin3(a, b, c)

#define HYPRE_PARCSR 5555

typedef struct {
    HYPRE_Int globalSize;
    HYPRE_Int ilower;
    HYPRE_Int iupper;
    HYPRE_Int jlower;
    HYPRE_Int jupper;
    HYPRE_Int nrows;
    HYPRE_Int nnz;
    HYPRE_Int matrixType;
    HYPRE_Int *rowOffsets;
    HYPRE_Int *colIndices;
    HYPRE_Complex *values;
    MPI_Comm comm;
} HYPRE_IJMatrix_struct;

typedef struct {
    HYPRE_Int jlower;
    HYPRE_Int jupper;
    HYPRE_Int nrows;
    HYPRE_Int vectorType;
    HYPRE_Complex *values;
    MPI_Comm comm;
} HYPRE_IJVector_struct;

typedef enum HYPRE_PtrToParSolver {
    HYPRE_ILUSetup,
    HYPRE_ILUSolve,
    HYPRE_BoomerAMGSetup,
    HYPRE_BoomerAMGSolve,
} HYPRE_PtrToParSolver;

typedef HYPRE_PtrToParSolver HYPRE_PtrToParSolverFcn;

typedef HYPRE_IJMatrix_struct *HYPRE_IJMatrix;

typedef HYPRE_IJVector_struct *HYPRE_IJVector;

typedef HYPRE_IJMatrix_struct *HYPRE_ParCSRMatrix;

typedef HYPRE_IJVector_struct *HYPRE_ParVector;

HYPRE_Int HYPRE_Initialize(void);

#define HYPRE_Init() HYPRE_Initialize()

HYPRE_Int HYPRE_IJMatrixCreate(MPI_Comm comm, HYPRE_BigInt ilower, HYPRE_BigInt iupper, HYPRE_BigInt jlower,
                               HYPRE_BigInt jupper, HYPRE_IJMatrix *matrix);

HYPRE_Int HYPRE_IJMatrixSetObjectType(HYPRE_IJMatrix matrix, HYPRE_Int type);

HYPRE_Int HYPRE_IJMatrixInitialize(HYPRE_IJMatrix matrix);

HYPRE_Int HYPRE_IJMatrixSetValues(HYPRE_IJMatrix matrix, HYPRE_Int nrows, HYPRE_Int *ncols, const HYPRE_BigInt *rows,
                                  const HYPRE_BigInt *cols, const HYPRE_Complex *values);

HYPRE_Int HYPRE_IJMatrixAssemble(HYPRE_IJMatrix matrix);

HYPRE_Int HYPRE_IJMatrixGetObject(HYPRE_IJMatrix matrix, void **object);

HYPRE_Int HYPRE_IJVectorCreate(MPI_Comm comm, HYPRE_BigInt jlower, HYPRE_BigInt jupper, HYPRE_IJVector *vector);

HYPRE_Int HYPRE_IJVectorSetObjectType(HYPRE_IJVector vector, HYPRE_Int type);

HYPRE_Int HYPRE_IJVectorInitialize(HYPRE_IJVector vector);

HYPRE_Int HYPRE_IJVectorSetValues(HYPRE_IJVector vector, HYPRE_Int nvalues, const HYPRE_BigInt *indices,
                                  const HYPRE_Complex *values);

HYPRE_Int HYPRE_IJVectorAssemble(HYPRE_IJVector vector);

HYPRE_Int HYPRE_IJVectorGetObject(HYPRE_IJVector vector, void **object);

typedef struct {
    MPI_Comm comm;
    KmlScasolverTask *handle;
    HYPRE_Real tol;
    HYPRE_Int maxIter;
    int precondType;
    int subPrecondType;
} HYPRE_Solver_struct;

typedef HYPRE_Solver_struct *HYPRE_Solver;

/* BiCGSTAB */
HYPRE_Int HYPRE_ParCSRBiCGSTABCreate(MPI_Comm comm, HYPRE_Solver *solver);

HYPRE_Int HYPRE_ParCSRBiCGSTABSetTol(HYPRE_Solver solver, HYPRE_Real tol);

HYPRE_Int HYPRE_ParCSRBiCGSTABSetMaxIter(HYPRE_Solver solver, HYPRE_Int max_iter);

HYPRE_Int HYPRE_ParCSRBiCGSTABSetup(HYPRE_Solver solver, HYPRE_ParCSRMatrix A, HYPRE_ParVector b, HYPRE_ParVector x);

HYPRE_Int HYPRE_ParCSRBiCGSTABSolve(HYPRE_Solver solver, HYPRE_ParCSRMatrix A, HYPRE_ParVector b, HYPRE_ParVector x);

HYPRE_Int HYPRE_ParCSRBiCGSTABGetNumIterations(HYPRE_Solver solver, HYPRE_Int *num_iterations);

HYPRE_Int HYPRE_ParCSRBiCGSTABGetFinalRelativeResidualNorm(HYPRE_Solver solver, HYPRE_Real *norm);

HYPRE_Int HYPRE_ParCSRBiCGSTABDestroy(HYPRE_Solver solver);

HYPRE_Int HYPRE_ParCSRBiCGSTABSetPrecond(HYPRE_Solver solver, HYPRE_PtrToParSolverFcn precond_solver,
                                         HYPRE_PtrToParSolverFcn precond_setup, HYPRE_Solver precond);

/* GMRES */
HYPRE_Int HYPRE_ParCSRGMRESCreate(MPI_Comm comm, HYPRE_Solver *solver);

HYPRE_Int HYPRE_ParCSRGMRESSetTol(HYPRE_Solver solver, HYPRE_Real tol);

HYPRE_Int HYPRE_ParCSRGMRESSetMaxIter(HYPRE_Solver solver, HYPRE_Int max_iter);

HYPRE_Int HYPRE_ParCSRGMRESSetup(HYPRE_Solver solver, HYPRE_ParCSRMatrix A, HYPRE_ParVector b, HYPRE_ParVector x);

HYPRE_Int HYPRE_ParCSRGMRESSolve(HYPRE_Solver solver, HYPRE_ParCSRMatrix A, HYPRE_ParVector b, HYPRE_ParVector x);

HYPRE_Int HYPRE_ParCSRGMRESGetNumIterations(HYPRE_Solver solver, HYPRE_Int *num_iterations);

HYPRE_Int HYPRE_ParCSRGMRESGetFinalRelativeResidualNorm(HYPRE_Solver solver, HYPRE_Real *norm);

HYPRE_Int HYPRE_ParCSRGMRESDestroy(HYPRE_Solver solver);

HYPRE_Int HYPRE_ParCSRGMRESSetPrecond(HYPRE_Solver solver, HYPRE_PtrToParSolverFcn precond_solver,
                                      HYPRE_PtrToParSolverFcn precond_setup, HYPRE_Solver precond);

HYPRE_Int HYPRE_IJMatrixDestroy(HYPRE_IJMatrix matrix);

HYPRE_Int HYPRE_IJVectorDestroy(HYPRE_IJVector vector);

HYPRE_Int HYPRE_Finalize(void);

#ifdef __cplusplus
}
#endif

#endif
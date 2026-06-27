/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 */
#include <stdlib.h>
#include <stdio.h>
#include "HYPRE_kp.h"

HYPRE_Int HYPRE_Initialize(void)
{
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJMatrixCreate(MPI_Comm comm, HYPRE_BigInt ilower, HYPRE_BigInt iupper, HYPRE_BigInt jlower,
                               HYPRE_BigInt jupper, HYPRE_IJMatrix *matrix)
{
    HYPRE_IJMatrix_struct *ijmatrix = (HYPRE_IJMatrix_struct *)malloc(sizeof(HYPRE_IJMatrix_struct));
    if (ijmatrix == NULL) {
        return KMLSS_NO_MEMORY;
    }
    ijmatrix->ilower = ilower;
    ijmatrix->iupper = iupper;
    int globalSize = 0;
    MPI_Reduce(&iupper, &globalSize, 1, MPI_INT, MPI_MAX, 0, comm);
    MPI_Bcast(&globalSize, 1, MPI_INT, 0, comm);
    ijmatrix->globalSize = globalSize;
    ijmatrix->jlower = jlower;
    ijmatrix->jupper = jupper;
    ijmatrix->nrows = iupper - ilower + 1;
    ijmatrix->rowOffsets = (HYPRE_BigInt *)malloc(sizeof(HYPRE_BigInt) * (ijmatrix->nrows + 1));
    if (ijmatrix->rowOffsets == NULL) {
        free(ijmatrix);
        return KMLSS_NO_MEMORY;
    }
    ijmatrix->comm = comm;
    *matrix = (HYPRE_IJMatrix)ijmatrix;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJMatrixSetObjectType(HYPRE_IJMatrix matrix, HYPRE_Int type)
{
    HYPRE_IJMatrix_struct *ijmatrix = (HYPRE_IJMatrix_struct *)matrix;
    if (ijmatrix == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    ijmatrix->matrixType = type;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJMatrixInitialize(HYPRE_IJMatrix matrix)
{
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJMatrixSetValues(HYPRE_IJMatrix matrix, HYPRE_Int nrows, HYPRE_Int *ncols, const HYPRE_BigInt *rows,
                                  const HYPRE_BigInt *cols, const HYPRE_Complex *values)
{
    HYPRE_IJMatrix_struct *ijmatrix = (HYPRE_IJMatrix_struct *)matrix;
    if (ijmatrix == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    ijmatrix->values = values;
    ijmatrix->colIndices = cols;
    ijmatrix->rowOffsets[0] = 0;
    for (int i = 0; i < nrows; i++) {
        ijmatrix->rowOffsets[i + 1] = ijmatrix->rowOffsets[i] + ncols[i];
    }
    ijmatrix->nnz = ijmatrix->rowOffsets[nrows];
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJMatrixAssemble(HYPRE_IJMatrix matrix)
{
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJMatrixGetObject(HYPRE_IJMatrix matrix, void **object)
{
    HYPRE_IJMatrix_struct *ijmatrix = (HYPRE_IJMatrix_struct *)matrix;
    if (ijmatrix == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    *object = ijmatrix;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJVectorCreate(MPI_Comm comm, HYPRE_BigInt jlower, HYPRE_BigInt jupper, HYPRE_IJVector *vector)
{
    HYPRE_IJVector_struct *ijvector = (HYPRE_IJVector_struct *)malloc(sizeof(HYPRE_IJVector_struct));
    if (ijvector == NULL) {
        return KMLSS_NO_MEMORY;
    }
    ijvector->comm = comm;
    ijvector->jlower = jlower;
    ijvector->jupper = jupper;
    ijvector->nrows = jupper - jlower + 1;
    *vector = (HYPRE_IJVector)ijvector;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJVectorSetObjectType(HYPRE_IJVector vector, HYPRE_Int type)
{
    HYPRE_IJVector_struct *ijvector = (HYPRE_IJVector_struct *)vector;
    if (ijvector == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    ijvector->vectorType = type;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJVectorInitialize(HYPRE_IJVector vector)
{
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJVectorSetValues(HYPRE_IJVector vector, HYPRE_Int nvalues, const HYPRE_BigInt *indices,
                                  const HYPRE_Complex *values)
{
    HYPRE_IJVector_struct *ijvector = (HYPRE_IJVector_struct *)vector;
    if (ijvector == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    ijvector->values = values;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJVectorAssemble(HYPRE_IJVector vector)
{
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJVectorGetObject(HYPRE_IJVector vector, void **object)
{
    HYPRE_IJVector_struct *ijvector = (HYPRE_IJVector_struct *)vector;
    if (ijvector == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    *object = ijvector;
    return KMLSS_NO_ERROR;
}

/* BiCGSTAB */
HYPRE_Int HYPRE_ParCSRBiCGSTABCreate(MPI_Comm comm, HYPRE_Solver *solver)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)malloc(sizeof(HYPRE_Solver_struct));
    if (solverPtr == NULL) {
        return KMLSS_NO_MEMORY;
    }
    solverPtr->comm = comm;
    solverPtr->maxIter = 100;
    solverPtr->tol = 1.0e-5;
    solverPtr->precondType = KMLSS_NO_PC;
    solverPtr->subPrecondType = KMLSS_NO_PC;
    *solver = (HYPRE_Solver)solverPtr;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_ParCSRBiCGSTABSetTol(HYPRE_Solver solver, HYPRE_Real tol)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    solverPtr->tol = tol;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_ParCSRBiCGSTABSetMaxIter(HYPRE_Solver solver, HYPRE_Int max_iter)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    solverPtr->maxIter = max_iter;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_ParCSRBiCGSTABSetup(HYPRE_Solver solver, HYPRE_ParCSRMatrix A, HYPRE_ParVector b, HYPRE_ParVector x)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    HYPRE_IJMatrix_struct *aPtr = (HYPRE_IJMatrix_struct *)A;
    HYPRE_IJVector_struct *bPtr = (HYPRE_IJVector_struct *)b;
    HYPRE_IJVector_struct *xPtr = (HYPRE_IJVector_struct *)x;
    if (solverPtr == NULL || aPtr == NULL || bPtr == NULL || xPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }

    int error;

    error = MJOIN2(KmlScaissBicgstabInitStripes, SUFFIX)(&solverPtr->handle, aPtr->globalSize, 1, &aPtr->nrows,
                                                         &aPtr->ilower, &aPtr->values, &aPtr->colIndices,
                                                         &aPtr->rowOffsets, solverPtr->comm);

    error = MJOIN3(KmlScaissBicgstabSet, SUFFIX, I)(&solverPtr->handle, KMLSS_MAX_ITERATION_COUNT,
                                                    &solverPtr->maxIter, 1);

    error = MJOIN3(KmlScaissBicgstabSet, SUFFIX, D)(&solverPtr->handle, KMLSS_THRESHOLD, &solverPtr->tol, 1);

    if (solverPtr->precondType != KMLSS_NO_PC) {
        error = MJOIN3(KmlScaissBicgstabSet, SUFFIX, I)(&solverPtr->handle, KMLSS_PRECONDITIONER_TYPE,
                                                        &solverPtr->precondType, 1);

        if (solverPtr->subPrecondType != KMLSS_NO_PC) {
            error = MJOIN3(KmlScaissBicgstabPcSet, SUFFIX, I)(&solverPtr->handle, KMLSS_BLOCK_METHOD,
                                                              &solverPtr->subPrecondType, 1);
        }
    }

    error = MJOIN2(KmlScaissBicgstabAnalyze, SUFFIX)(&solverPtr->handle);

    error = MJOIN2(KmlScaissBicgstabFactorize, SUFFIX)(&solverPtr->handle);

    return error;
}

HYPRE_Int HYPRE_ParCSRBiCGSTABSolve(HYPRE_Solver solver, HYPRE_ParCSRMatrix A, HYPRE_ParVector b, HYPRE_ParVector x)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    HYPRE_IJMatrix_struct *aPtr = (HYPRE_IJMatrix_struct *)A;
    HYPRE_IJVector_struct *bPtr = (HYPRE_IJVector_struct *)b;
    HYPRE_IJVector_struct *xPtr = (HYPRE_IJVector_struct *)x;
    if (solverPtr == NULL || aPtr == NULL || bPtr == NULL || xPtr == NULL) {
        return KMLSS_NULL_ARGUMENT; 
    }
    int error;
    error = MJOIN2(KmlScaissBicgstabSolveDx, SUFFIX)(&solverPtr->handle, 1, xPtr->values, aPtr->nrows, bPtr->values,
                                                     aPtr->nrows);
    return error;
}

HYPRE_Int HYPRE_ParCSRBiCGSTABGetNumIterations(HYPRE_Solver solver, HYPRE_Int *num_iterations)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    int error;
    error = MJOIN3(KmlScaissBicgstabGet, SUFFIX, I)(&solverPtr->handle, KMLSS_ITERATION_COUNT, num_iterations, 1);
    return error;
}

HYPRE_Int HYPRE_ParCSRBiCGSTABGetFinalRelativeResidualNorm(HYPRE_Solver solver, HYPRE_Real *norm)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    HYPRE_Real residual;
    int error;
    error = MJOIN3(KmlScaissBicgstabGet, SUFFIX, DT)(&solverPtr->handle, KMLSS_TOLERANCE, &residual, 1);
    *norm = sqrt(residual);
    return error;
}

HYPRE_Int HYPRE_ParCSRBiCGSTABDestroy(HYPRE_Solver solver)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    int error;
    error = MJOIN2(KmlScaissBicgstabClean, SUFFIX)(&solverPtr->handle);
    free(solverPtr);
    solverPtr = NULL;
    return error;
}

HYPRE_Int HYPRE_ParCSRBiCGSTABSetPrecond(HYPRE_Solver solver, HYPRE_PtrToParSolverFcn precond_solver,
                                         HYPRE_PtrToParSolverFcn precond_setup, HYPRE_Solver precond)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    if (precond_solver == HYPRE_ILUSolve && precond_setup == HYPRE_ILUSetup) {
        solverPtr->precondType = KMLSS_BJACOBI;
        solverPtr->subPrecondType = KMLSS_ILU;
    } else if (precond_solver == HYPRE_BoomerAMGSolve && precond_setup == HYPRE_BoomerAMGSetup) {
        solverPtr->precondType = KMLSS_AMG;
    }
    return KMLSS_NO_ERROR;
}
/* ------------------------------------ */

/* GMRES */
HYPRE_Int HYPRE_ParCSRGMRESCreate(MPI_Comm comm, HYPRE_Solver *solver)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)malloc(sizeof(HYPRE_Solver_struct));
    if (solverPtr == NULL) {
        return KMLSS_NO_MEMORY;
    }
    solverPtr->comm = comm;
    solverPtr->maxIter = 100;
    solverPtr->tol = 1.0e-5;
    solverPtr->precondType = KMLSS_NO_PC;
    solverPtr->subPrecondType = KMLSS_NO_PC;
    *solver = (HYPRE_Solver)solverPtr;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_ParCSRGMRESSetTol(HYPRE_Solver solver, HYPRE_Real tol)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    solverPtr->tol = tol;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_ParCSRGMRESSetMaxIter(HYPRE_Solver solver, HYPRE_Int max_iter)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    solverPtr->maxIter = max_iter;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_ParCSRGMRESSetup(HYPRE_Solver solver, HYPRE_ParCSRMatrix A, HYPRE_ParVector b, HYPRE_ParVector x)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    HYPRE_IJMatrix_struct *aPtr = (HYPRE_IJMatrix_struct *)A;
    HYPRE_IJVector_struct *bPtr = (HYPRE_IJVector_struct *)b;
    HYPRE_IJVector_struct *xPtr = (HYPRE_IJVector_struct *)x;
    if (solverPtr == NULL || aPtr == NULL || bPtr == NULL || xPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    int error;

    error = MJOIN2(KmlScaissGmresInitStripes, SUFFIX)(&solverPtr->handle, aPtr->globalSize, 1, &aPtr->nrows,
                                                      &aPtr->ilower, &aPtr->values, &aPtr->colIndices,
                                                      &aPtr->rowOffsets, solverPtr->comm);

    error = MJOIN3(KmlScaissGmresSet, SUFFIX, I)(&solverPtr->handle, KMLSS_MAX_ITERATION_COUNT, &solverPtr->maxIter, 1);

    error = MJOIN3(KmlScaissGmresSet, SUFFIX, D)(&solverPtr->handle, KMLSS_THRESHOLD, &solverPtr->tol, 1);

    if (solverPtr->precondType != KMLSS_NO_PC) {
        error = MJOIN3(KmlScaissGmresSet, SUFFIX, I)(&solverPtr->handle, KMLSS_PRECONDITIONER_TYPE,
                                                     &solverPtr->precondType, 1);

        if (solverPtr->subPrecondType != KMLSS_NO_PC) {
            error = MJOIN3(KmlScaissGmresPcSet, SUFFIX, I)(&solverPtr->handle, KMLSS_BLOCK_METHOD,
                                                         &solverPtr->subPrecondType, 1);
        }
    }

    error = MJOIN2(KmlScaissGmresAnalyze, SUFFIX)(&solverPtr->handle);

    error = MJOIN2(KmlScaissGmresFactorize, SUFFIX)(&solverPtr->handle);

    return error;
}

HYPRE_Int HYPRE_ParCSRGMRESSolve(HYPRE_Solver solver, HYPRE_ParCSRMatrix A, HYPRE_ParVector b, HYPRE_ParVector x)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    HYPRE_IJMatrix_struct *aPtr = (HYPRE_IJMatrix_struct *)A;
    HYPRE_IJVector_struct *bPtr = (HYPRE_IJVector_struct *)b;
    HYPRE_IJVector_struct *xPtr = (HYPRE_IJVector_struct *)x;
    if (solverPtr == NULL || aPtr == NULL || bPtr == NULL || xPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    int error;
    error = MJOIN2(KmlScaissGmresSolveDx, SUFFIX)(&solverPtr->handle, 1, xPtr->values, aPtr->nrows, bPtr->values,
                                                  aPtr->nrows);
    return error;
}

HYPRE_Int HYPRE_ParCSRGMRESGetNumIterations(HYPRE_Solver solver, HYPRE_Int *num_iterations)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    int error;
    error = MJOIN3(KmlScaissGmresGet, SUFFIX, I)(&solverPtr->handle, KMLSS_ITERATION_COUNT, num_iterations, 1);
    return error;
}

HYPRE_Int HYPRE_ParCSRGMRESGetFinalRelativeResidualNorm(HYPRE_Solver solver, HYPRE_Real *norm)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    HYPRE_Real residual;
    int error;
    error = MJOIN3(KmlScaissGmresGet, SUFFIX, DT)(&solverPtr->handle, KMLSS_TOLERANCE, &residual, 1);
    *norm = sqrt(residual);
    return error;
}

HYPRE_Int HYPRE_ParCSRGMRESDestroy(HYPRE_Solver solver)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    int error;
    error = MJOIN2(KmlScaissGmresClean, SUFFIX)(&solverPtr->handle);
    free(solverPtr);
    solverPtr = NULL;
    return error;
}

HYPRE_Int HYPRE_ParCSRGMRESSetPrecond(HYPRE_Solver solver, HYPRE_PtrToParSolverFcn precond_solver,
                                      HYPRE_PtrToParSolverFcn precond_setup, HYPRE_Solver precond)
{
    HYPRE_Solver_struct *solverPtr = (HYPRE_Solver_struct *)solver;
    if (solverPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    if (precond_solver == HYPRE_ILUSolve && precond_setup == HYPRE_ILUSetup) {
        solverPtr->precondType = KMLSS_BJACOBI;
        solverPtr->subPrecondType = KMLSS_ILU;
    } else if (precond_solver == HYPRE_BoomerAMGSolve && precond_setup == HYPRE_BoomerAMGSetup) {
        solverPtr->precondType = KMLSS_AMG;
    }
    return KMLSS_NO_ERROR;
}
/* ------------------------------------ */

HYPRE_Int HYPRE_IJMatrixDestroy(HYPRE_IJMatrix matrix)
{
    HYPRE_IJMatrix_struct *matrixPtr = (HYPRE_IJMatrix_struct *)matrix;
    if (matrixPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    if (matrixPtr) {
        free(matrixPtr->rowOffsets);
        matrixPtr->rowOffsets = NULL;
    }
    free(matrixPtr);
    matrixPtr = NULL;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_IJVectorDestroy(HYPRE_IJVector vector)
{
    HYPRE_IJVector_struct *vectorPtr = (HYPRE_IJVector_struct *)vector;
    if (vectorPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    free(vectorPtr);
    vectorPtr = NULL;
    return KMLSS_NO_ERROR;
}

HYPRE_Int HYPRE_Finalize(void)
{
    return KMLSS_NO_ERROR;
}
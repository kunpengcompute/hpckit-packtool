#include <stdlib.h>
#include <stdio.h>
#include "petscksp_kp.h"

PetscErrorCode PetscInitialize(int *argc, char ***args, const char file[], const char help[])
{
    return MPI_Init(argc, args);
}

PetscErrorCode PetscFinalize(void)
{
    return MPI_Finalize();
}

PetscErrorCode MatCreateMPIAIJWithArrays(MPI_Comm comm, PetscInt ilower, PetscInt m, PetscInt n, PetscInt M, PetscInt N, const PetscInt i[],
                      const PetscInt j[], const PetscScalar a[], Mat *mat)
{
    Mat_struct *matPtr = (Mat_struct *)malloc(sizeof(Mat_struct));
    if (matPtr == NULL) {
        return KMLSS_NO_MEMORY;
    }
    matPtr->comm = comm;
    matPtr->ilower = ilower;
    matPtr->localM = m;
    matPtr->localN = n;
    matPtr->globalM = M;
    matPtr->globalN = N;
    matPtr->rowOffsets = i;
    matPtr->colIndices = j;
    matPtr->values = a;

    *mat = (Mat)matPtr;
    return KMLSS_NO_ERROR;
}

PetscErrorCode VecCreateMPIWithArray(MPI_Comm comm, PetscInt ilower, PetscInt bs, PetscInt n, PetscInt N, const PetscScalar array[],
                    Vec *vv)
{
    Vec_struct *vecPtr = (Vec_struct *)malloc(sizeof(Vec_struct));
    if (vecPtr == NULL) {
        return KMLSS_NO_MEMORY;
    }
    vecPtr->comm = comm;
    vecPtr->blockSize = bs;
    vecPtr->localN = n;
    vecPtr->globalN = N;
    vecPtr->array = array;

    *vv = (Vec)vecPtr;
    return KMLSS_NO_ERROR;
}

PetscErrorCode KSPCreate(MPI_Comm comm, KSP *inksp)
{
    KSP_struct *kspPtr = (KSP_struct *)malloc(sizeof(KSP_struct));
    if (kspPtr == NULL) {
        return KMLSS_NO_MEMORY;
    }
    kspPtr->comm = comm;
    kspPtr->maxIter = 100;
    kspPtr->tol = 1e-5;

    *inksp = (KSP)kspPtr;
    return KMLSS_NO_ERROR;
}

PetscErrorCode KSPSetOperators(KSP ksp, Mat Amat, Mat Pmat)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    kspPtr->mat = Amat;
    kspPtr->pmat = Pmat;

    return KMLSS_NO_ERROR;
}

PetscErrorCode KSPSetType(KSP ksp, KSPType type)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    kspPtr->kspType = type;
    return KMLSS_NO_ERROR;
}

PetscErrorCode KSPSetTolerances(KSP ksp, PetscReal rtol, PetscReal abstol, PetscReal dtol, PetscInt maxits)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    kspPtr->tol = rtol;
    kspPtr->abstol = abstol;
    kspPtr->maxIter = maxits;
    kspPtr->dtol = dtol;
    return KMLSS_NO_ERROR;
}
static PetscErrorCode CgSolve(KSP ksp, Vec b, Vec x)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    Mat_struct *aPtr = (Mat_struct *)kspPtr->mat;
    Vec_struct *bPtr = (Vec_struct *)b;
    Vec_struct *xPtr = (Vec_struct *)x;
    if (aPtr == NULL || bPtr == NULL || xPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }

    int error;
    error = MJOIN2(KmlScaissCgInitStripes, SUFFIX)(&kspPtr->handle, aPtr->globalM, 1, &aPtr->localM,
                                                      &aPtr->ilower, &aPtr->values, &aPtr->colIndices,
                                                      &aPtr->rowOffsets, kspPtr->comm);

    error = MJOIN3(KmlScaissCgSet, SUFFIX, I)(&kspPtr->handle, KMLSS_MAX_ITERATION_COUNT, &kspPtr->maxIter, 1);

    error = MJOIN3(KmlScaissCgSet, SUFFIX, D)(&kspPtr->handle, KMLSS_THRESHOLD, &kspPtr->tol, 1);

    if (kspPtr->pc->pcType != KMLSS_NO_PC) {
        error = MJOIN3(KmlScaissCgSet, SUFFIX, I)(&kspPtr->handle, KMLSS_PRECONDITIONER_TYPE,
                                                     &kspPtr->pc->pcType, 1);

        if (kspPtr->pc->subpcType != KMLSS_NO_PC) {
            error = MJOIN3(KmlScaissCgPcSet, SUFFIX, I)(&kspPtr->handle, KMLSS_BLOCK_METHOD,
                                                         &kspPtr->pc->subpcType, 1);
        }
    }

    error = MJOIN2(KmlScaissCgAnalyze, SUFFIX)(&kspPtr->handle);

    error = MJOIN2(KmlScaissCgFactorize, SUFFIX)(&kspPtr->handle);

    error = MJOIN2(KmlScaissCgSolveDx, SUFFIX)(&kspPtr->handle, 1, xPtr->array, aPtr->localM, bPtr->array,
                                                aPtr->localM);
    
    return error;
}

static PetscErrorCode GmresSolve(KSP ksp, Vec b, Vec x)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    Mat_struct *aPtr = (Mat_struct *)kspPtr->mat;
    Vec_struct *bPtr = (Vec_struct *)b;
    Vec_struct *xPtr = (Vec_struct *)x;
    if (aPtr == NULL || bPtr == NULL || xPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }

    int error;
    error = MJOIN2(KmlScaissGmresInitStripes, SUFFIX)(&kspPtr->handle, aPtr->globalM, 1, &aPtr->localM,
                                                      &aPtr->ilower, &aPtr->values, &aPtr->colIndices,
                                                      &aPtr->rowOffsets, kspPtr->comm);

    error = MJOIN3(KmlScaissGmresSet, SUFFIX, I)(&kspPtr->handle, KMLSS_MAX_ITERATION_COUNT, &kspPtr->maxIter, 1);

    error = MJOIN3(KmlScaissGmresSet, SUFFIX, D)(&kspPtr->handle, KMLSS_THRESHOLD, &kspPtr->tol, 1);

    if (kspPtr->pc->pcType != KMLSS_NO_PC) {
        error = MJOIN3(KmlScaissGmresSet, SUFFIX, I)(&kspPtr->handle, KMLSS_PRECONDITIONER_TYPE,
                                                     &kspPtr->pc->pcType, 1);

        if (kspPtr->pc->subpcType != KMLSS_NO_PC) {
            error = MJOIN3(KmlScaissGmresPcSet, SUFFIX, I)(&kspPtr->handle, KMLSS_BLOCK_METHOD,
                                                           &kspPtr->pc->subpcType, 1);
        }
    }

    error = MJOIN2(KmlScaissGmresAnalyze, SUFFIX)(&kspPtr->handle);

    error = MJOIN2(KmlScaissGmresFactorize, SUFFIX)(&kspPtr->handle);

    error = MJOIN2(KmlScaissGmresSolveDx, SUFFIX)(&kspPtr->handle, 1, xPtr->array, aPtr->localM, bPtr->array,
                                                aPtr->localM);
    return error;
}

static PetscErrorCode BicgstabSolve(KSP ksp, Vec b, Vec x)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    Mat_struct *aPtr = (Mat_struct *)kspPtr->mat;
    Vec_struct *bPtr = (Vec_struct *)b;
    Vec_struct *xPtr = (Vec_struct *)x;
    if (aPtr == NULL || bPtr == NULL || xPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }

    int error;
    error = MJOIN2(KmlScaissBicgstabInitStripes, SUFFIX)(&kspPtr->handle, aPtr->globalM, 1, &aPtr->localM,
                                                      &aPtr->ilower, &aPtr->values, &aPtr->colIndices,
                                                      &aPtr->rowOffsets, kspPtr->comm);

    error = MJOIN3(KmlScaissBicgstabSet, SUFFIX, I)(&kspPtr->handle, KMLSS_MAX_ITERATION_COUNT, &kspPtr->maxIter, 1);

    error = MJOIN3(KmlScaissBicgstabSet, SUFFIX, D)(&kspPtr->handle, KMLSS_THRESHOLD, &kspPtr->tol, 1);

    if (kspPtr->pc->pcType != KMLSS_NO_PC) {
        error = MJOIN3(KmlScaissBicgstabSet, SUFFIX, I)(&kspPtr->handle, KMLSS_PRECONDITIONER_TYPE,
                                                     &kspPtr->pc->pcType, 1);

        if (kspPtr->pc->subpcType != KMLSS_NO_PC) {
            error = MJOIN3(KmlScaissBicgstabPcSet, SUFFIX, I)(&kspPtr->handle, KMLSS_BLOCK_METHOD,
                                                         &kspPtr->pc->subpcType, 1);
        }
    }

    error = MJOIN2(KmlScaissBicgstabAnalyze, SUFFIX)(&kspPtr->handle);

    error = MJOIN2(KmlScaissBicgstabFactorize, SUFFIX)(&kspPtr->handle);

    error = MJOIN2(KmlScaissBicgstabSolveDx, SUFFIX)(&kspPtr->handle, 1, xPtr->array, aPtr->localM, bPtr->array,
                                                aPtr->localM);

    return error;
}

PetscErrorCode KSPSetUp(KSP ksp)
{
    return KMLSS_NO_ERROR;
}

PetscErrorCode KSPSolve(KSP ksp, Vec b, Vec x)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    int error = KMLSS_NO_ERROR;
    if (kspPtr->kspType == KSPCG) {
        error = CgSolve(ksp, b, x);
    } else if (kspPtr->kspType == KSPGMRES) {
        error = GmresSolve(ksp, b, x);
    } else if (kspPtr->kspType == KSPBCGS) {
        error = BicgstabSolve(ksp, b, x);
    } else {
        printf("KML not support this solver type now!\n");
    }
    return error;
}

PetscErrorCode KSPGetPC(KSP ksp, PC *pc)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    PC_struct *pcPtr = (PC_struct *)malloc(sizeof(PC_struct));
    if (pcPtr == NULL) {
        return KMLSS_NO_MEMORY;
    }
    pcPtr->pcType = KMLSS_NO_PC;
    pcPtr->subpcType = KMLSS_NO_PC;
    kspPtr->pc = pcPtr;
    *pc = (PC)pcPtr;
    return KMLSS_NO_ERROR;
}

PetscErrorCode PCSetType(PC pc, PCType type)
{
    PC_struct *pcPtr = (PC_struct *)pc;
    if (pcPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    switch (type) {
        case PCNONE:
            break;
        case PCJACOBI:
            pcPtr->pcType = KMLSS_JACOBI;
            break;
        case PCBJACOBI:
            pcPtr->pcType = KMLSS_BJACOBI;
            break;
        case PCILU:
            pcPtr->pcType = KMLSS_BJACOBI;
            pcPtr->subpcType = KMLSS_ILU;
            break;
        case PCICC:
            pcPtr->pcType = KMLSS_BJACOBI;
            pcPtr->subpcType = KMLSS_ICC;
            break;
        case PCSOR:
            pcPtr->pcType = KMLSS_BJACOBI;
            pcPtr->subpcType = KMLSS_SOR;
            break;
        default:
            printf("KML not support this preconditioner type now!\n");
            break;
    }
    return KMLSS_NO_ERROR;
}

PetscErrorCode KSPGetIterationNumber(KSP ksp, PetscInt *its)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    int error = KMLSS_NO_ERROR;
    switch (kspPtr->kspType) {
        case KSPCG:
            error = MJOIN3(KmlScaissCgGet, SUFFIX, I)(&kspPtr->handle, KMLSS_ITERATION_COUNT, its, 1);
            break;
        case KSPGMRES:
            error = MJOIN3(KmlScaissGmresGet, SUFFIX, I)(&kspPtr->handle, KMLSS_ITERATION_COUNT, its, 1);
            break;
        case KSPBCGS:
            error = MJOIN3(KmlScaissBicgstabGet, SUFFIX, I)(&kspPtr->handle, KMLSS_ITERATION_COUNT, its, 1);
            break;
        default:
            break;
    }
    return error;
}

PetscErrorCode KSPGetResidualNorm(KSP ksp, PetscReal *rnorm)
{
    KSP_struct *kspPtr = (KSP_struct *)ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    PetscReal res;
    int error = KMLSS_NO_ERROR;
    switch (kspPtr->kspType) {
        case KSPCG:
            error = MJOIN3(KmlScaissCgGet, SUFFIX, DT)(&kspPtr->handle, KMLSS_TOLERANCE, &res, 1);
            break;
        case KSPGMRES:
            error = MJOIN3(KmlScaissGmresGet, SUFFIX, DT)(&kspPtr->handle, KMLSS_TOLERANCE, &res, 1);
            break;
        case KSPBCGS:
            error = MJOIN3(KmlScaissBicgstabGet, SUFFIX, DT)(&kspPtr->handle, KMLSS_TOLERANCE, &res, 1);
            break;
        default:
            break;
    }
    *rnorm = sqrt(res);
    return error;
}


PetscErrorCode VecGetArray(Vec x, PetscScalar **a)
{
    Vec_struct *xPtr = (Vec_struct *)x;
    if (xPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    *a = xPtr->array;
    return KMLSS_NO_ERROR;
}

PetscErrorCode VecDestroy(Vec *v)
{
    Vec_struct *v_ptr = (Vec_struct *)*v;
    if (v_ptr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    free(v_ptr);
    v_ptr = NULL;
    return KMLSS_NO_ERROR;
}

PetscErrorCode MatDestroy(Mat *A)
{
    Mat_struct *aPtr = (Mat_struct *)*A;
    if (aPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    free(aPtr);
    aPtr = NULL;
    return KMLSS_NO_ERROR;
}

PetscErrorCode KSPDestroy(KSP *ksp)
{
    KSP_struct *kspPtr = (KSP_struct *)*ksp;
    if (kspPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    PC_struct *pcPtr = (PC_struct *)kspPtr->pc;
    if (pcPtr == NULL) {
        return KMLSS_NULL_ARGUMENT;
    }
    free(pcPtr);
    pcPtr = NULL;
    int error = KMLSS_NO_ERROR;
    switch (kspPtr->kspType) {
        case KSPCG:
            error = MJOIN2(KmlScaissCgClean, SUFFIX)(&kspPtr->handle);
            break;
        case KSPBCGS:
            error = MJOIN2(KmlScaissBicgstabClean, SUFFIX)(&kspPtr->handle);
            break;
        case KSPGMRES:
            error = MJOIN2(KmlScaissGmresClean, SUFFIX)(&kspPtr->handle);
            break;
        default:
            break;
    }
    free(kspPtr);
    kspPtr = NULL;
    return error;
}
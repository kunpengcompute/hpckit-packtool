/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 */
#ifndef PETSCKSP_KP_H
#define PETSCKSP_KP_H

#include <math.h>
#include "mpi.h"
#include "kml_scaiss.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PETSC_COMM_WORLD MPI_COMM_WORLD
#define PETSC_DEFAULT (-2)

typedef int PetscInt;

#if defined(PETSC_SINGLE)
typedef float PetscScalar;
typedef float PetscReal;
#define SUFFIX SI
#define DT S
#else
typedef double PetscScalar;
typedef double PetscReal;
#define SUFFIX DI
#define DT D
#endif
typedef int PetscErrorCode;


#define mjoin2(a, b) a##b
#define MJOIN2(a, b) mjoin2(a, b)
#define mjoin3(a, b, c) a##b##c
#define MJOIN3(a, b, c) mjoin3(a, b, c)

typedef struct {
    MPI_Comm comm;
    PetscInt ilower;   // 局部矩阵的首行在全局的行号
    PetscInt localM;
    PetscInt localN;
    PetscInt globalM;
    PetscInt globalN;
    PetscInt *rowOffsets;
    PetscInt *colIndices;
    PetscScalar *values;
} Mat_struct;

typedef struct {
    MPI_Comm comm;
    PetscInt blockSize;  // only support blockSize = 1 now
    PetscInt localN;
    PetscInt globalN;
    PetscScalar *array;
} Vec_struct;

typedef Mat_struct *Mat;
typedef Vec_struct *Vec;

typedef struct {
    int pcType;
    int subpcType;
} PC_struct;

typedef PC_struct *PC;

typedef struct {
    MPI_Comm comm;
    KmlScasolverTask *handle;
    PetscReal tol;
    PetscReal abstol;
    PetscReal dtol;
    PetscInt maxIter;
    int kspType;
    PC pc;
    Mat mat;
    Mat pmat;
} KSP_struct;

typedef enum KSPType {
    KSPCG = 0,
    KSPGMRES,
    KSPBCGS,
} KSPType;

typedef enum PCType {
    PCNONE,
    PCJACOBI,
    PCBJACOBI,
    PCILU,
    PCICC,
    PCSOR,
} PCType;

typedef KSP_struct *KSP;

PetscErrorCode PetscInitialize(int *argc, char ***args, const char file[], const char help[]);
PetscErrorCode PetscFinalize(void);

PetscErrorCode MatCreateMPIAIJWithArrays(MPI_Comm comm, PetscInt ilower, PetscInt m, PetscInt n, PetscInt M, PetscInt N, const PetscInt i[], const PetscInt j[], const PetscScalar a[], Mat *mat);

PetscErrorCode VecCreateMPIWithArray(MPI_Comm comm, PetscInt ilower, PetscInt bs, PetscInt n, PetscInt N, const PetscScalar array[], Vec *vv);

PetscErrorCode KSPCreate(MPI_Comm comm, KSP *inksp);

PetscErrorCode KSPSetOperators(KSP ksp, Mat Amat, Mat Pmat);

PetscErrorCode KSPSetType(KSP ksp, KSPType type);

PetscErrorCode KSPSetTolerances(KSP ksp, PetscReal rtol, PetscReal abstol, PetscReal dtol, PetscInt maxits);

PetscErrorCode KSPSetUp(KSP ksp);

PetscErrorCode KSPSolve(KSP ksp, Vec b, Vec x);

PetscErrorCode KSPGetIterationNumber(KSP ksp, PetscInt *its);

PetscErrorCode KSPGetResidualNorm(KSP ksp, PetscReal *rnorm);

PetscErrorCode KSPGetPC(KSP ksp, PC *pc);

PetscErrorCode PCSetType(PC pc, PCType type);

PetscErrorCode KSPDestroy(KSP *ksp);

PetscErrorCode VecDestroy(Vec *v);

PetscErrorCode MatDestroy(Mat *A);

PetscErrorCode VecGetArray(Vec x, PetscScalar **a);

#ifdef __cplusplus
}
#endif

#endif
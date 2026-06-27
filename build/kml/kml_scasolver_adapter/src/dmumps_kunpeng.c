
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "mpi.h"
#include "MUMPS_kp.h"

DMUMPS_STRUC_C *id;
KmlScadssSolver *mSolver;
KmlScasolverMatrix *mA;
KmlScasolverMatrix *mB;
KmlScasolverMatrix *mX;
DMUMPS_COMPLEX *mx;
void InitSolver();
void TYDSS_INIT()
{
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    KmlSolverMatrixOption OptA;
    KmlScasolverMatrixOption ScaOptA;
    KmlSolverMatrixStore StoreA;
    StoreA.format = KMLSS_MATRIX_STORE_COO;
    OptA.fieldMask = KMLSS_MATRIX_OPTION_TYPE;
    OptA.type = KMLSS_MATRIX_GEN;
    if (id->sym == 0) {
        OptA.type = KMLSS_MATRIX_GEN;
    } else if (id->sym == 1) {
        OptA.type = KMLSS_MATRIX_SPD;
        StoreA.format = KMLSS_MATRIX_STORE_COO_L;  //默认为下三角矩阵 上三角设置为KMLSS_MATRIX_STORE_COO_U
    } else if (id->sym == 2) {
        OptA.type = KMLSS_MATRIX_SYM;
        StoreA.format = KMLSS_MATRIX_STORE_COO_L;  //默认为下三角矩阵 上三角设置为KMLSS_MATRIX_STORE_COO_U
    }

    ScaOptA.fieldMask = KMLSS_MATRIX_OPTIONS_GLOBAL_NROWS |
                        KMLSS_MATRIX_OPTIONS_GLOBAL_NCOLS |
                        KMLSS_MATRIX_OPTIONS_PARTITION;
    ScaOptA.partition.type = KMLSS_MATRIX_PARTITION_NZ;
    ScaOptA.globalNumRows = id->n;
    ScaOptA.globalNumCols = id->n;
    ScaOptA.partition.localBegin = 0;
    if (rank == 0) {
        StoreA.nRow = id->n;
        StoreA.nCol = id->n;
        StoreA.coo.rowId = id->irn;
        StoreA.coo.colId = id->jcn;
        StoreA.coo.value = id->a;
    } else {
        StoreA.nRow = 0;
        StoreA.nCol = 0;
        StoreA.coo.rowId = NULL;
        StoreA.coo.colId = NULL;
        StoreA.coo.value = NULL;
        ScaOptA.fieldMask = 0;
    }
    StoreA.coo.nnz = id->nnz;
    StoreA.indexType = KMLSS_INDEX_INT32;
    StoreA.valueType = KMLSS_VALUE_FP64;

    int status = KmlScasolverMatrixCreate(&mA, &StoreA, &OptA, &ScaOptA);
    assert(status == KMLSS_NO_ERROR);

    KmlSolverMatrixStore StoreB;
    StoreB.indexType = KMLSS_INDEX_INT32;
    StoreB.valueType = KMLSS_VALUE_FP64;
    if (rank == 0) {
        StoreB.nRow = id->n;
        StoreB.nCol = 1;
        StoreB.dense.value = id->rhs;
        StoreB.dense.ld = id->n;
        
    } else {
        StoreB.nRow = 0;
        StoreB.nCol = 0;
        StoreB.dense.value = NULL;
        StoreB.dense.ld = 0;
    }
    StoreB.format = KMLSS_MATRIX_STORE_DENSE_COL_MAJOR;

    KmlSolverMatrixOption OptB;
    OptB.fieldMask = KMLSS_MATRIX_OPTION_TYPE;
    OptB.type = KMLSS_MATRIX_GEN;
    KmlScasolverMatrixOption ScaOptB = { .fieldMask = 0 };
    if (rank == 0) {
        ScaOptB.fieldMask = KMLSS_MATRIX_OPTIONS_GLOBAL_NROWS |
                            KMLSS_MATRIX_OPTIONS_GLOBAL_NCOLS |
                            KMLSS_MATRIX_OPTIONS_PARTITION;
        ScaOptB.partition.type = KMLSS_MATRIX_PARTITION_ROW;
        ScaOptB.partition.localBegin = 0;
        ScaOptB.globalNumRows = id->n;
        ScaOptB.globalNumCols = 1;
    }
    status = KmlScasolverMatrixCreate(&mB, &StoreB, &OptB, &ScaOptB);
    assert(status == KMLSS_NO_ERROR);

    KmlSolverMatrixStore storeX;
    storeX.indexType = KMLSS_INDEX_INT32;
    storeX.valueType = KMLSS_VALUE_FP64;
    mx = malloc(sizeof(DMUMPS_COMPLEX) * id->n);
    memset(mx,0,sizeof(mx));
    if (rank == 0) {
        storeX.nRow = id->n;
        storeX.nCol = 1;
        storeX.dense.value = mx;
        storeX.dense.ld = id->n;
    } else {
        storeX.nRow = 0;
        storeX.nCol = 0;
        storeX.dense.value = NULL;
        storeX.dense.ld = 0;
    }
    storeX.format = KMLSS_MATRIX_STORE_DENSE_COL_MAJOR;
    KmlSolverMatrixOption OptX;
    OptX.fieldMask = KMLSS_MATRIX_OPTION_TYPE;
    OptX.type = KMLSS_MATRIX_GEN;
    KmlScasolverMatrixOption ScaOptX = { .fieldMask = 0 };
    if (rank == 0) {
        ScaOptX.fieldMask = KMLSS_MATRIX_OPTIONS_GLOBAL_NROWS |
                            KMLSS_MATRIX_OPTIONS_GLOBAL_NCOLS |
                            KMLSS_MATRIX_OPTIONS_PARTITION;
        ScaOptX.partition.type = KMLSS_MATRIX_PARTITION_ROW;
        ScaOptX.partition.localBegin = 0;
        ScaOptX.globalNumRows = id->n;
        ScaOptX.globalNumCols = 1;
    }
    status = KmlScasolverMatrixCreate(&mX, &storeX, &OptX, &ScaOptX);
    assert(status == KMLSS_NO_ERROR);

    InitSolver();
}

void InitSolver()
{
    KmlDssInitOption mOptInit;
    mOptInit.fieldMask = 0;
    KmlScadssInitOption mScaOptInit;
    mScaOptInit.fieldMask = KMLSCADSS_OPTIONS_COMM | KMLSCADSS_OPTIONS_AUTOTUNE;
    mScaOptInit.comm = MPI_COMM_WORLD;
    mScaOptInit.autotune = 0;
    int status = KmlScadssInit(&mSolver, &mOptInit, &mScaOptInit);
    assert(status == KMLSS_NO_ERROR);
}

int TYDSS_ANALYSIS()
{
    KmlDssAnalyzeOption basicOptions;
    basicOptions.fieldMask = 0;
    KmlScadssAnalyzeOption ScaOptions;
    ScaOptions.fieldMask = 0;
    int status;
    status = KmlScadssAnalyze(mSolver, mA, &basicOptions, &ScaOptions);
    assert(status == KMLSS_NO_ERROR);
    return 0;
}

int TYDSS_FACT()
{
    KmlDssFactorizeOption basicOptions;
    basicOptions.fieldMask = 0;
    KmlScadssFactorizeOption ScaOptFact;
    ScaOptFact.fieldMask = 0;
    int status;
    status = KmlScadssFactorize(mSolver, mA, &basicOptions, &ScaOptFact);
    assert(status == KMLSS_NO_ERROR);
    return 0;
}

int TYDSS_APPLY()
{
    KmlDssSolveOption basicOptions;
    basicOptions.fieldMask = 0;
    KmlScadssSolveOption ScaOptSolve;
    ScaOptSolve.fieldMask = 0;
    int status;
    status = KmlScadssSolve(mSolver, mB, mX, &basicOptions, &ScaOptSolve);
    assert(status == KMLSS_NO_ERROR);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if(rank == 0) {
        for (int i = 0; i < id->n;i++) {
            id->rhs[i] = mx[i];
        }
    }
    return 0;
}

int TYDSS_CLEAN()
{
    free(mx);
    KmlScadssClean(&mSolver);
    KmlScasolverMatrixDestroy(&mA);
    KmlScasolverMatrixDestroy(&mB);
    KmlScasolverMatrixDestroy(&mX);
    return 0;
}
void dmumps_c(DMUMPS_STRUC_C *dmumps_par)
{
    id = dmumps_par;
    switch (id->job) {
        case -1:
            TYDSS_INIT();
            break;
        case 1:
            TYDSS_ANALYSIS();
            break;
        case 2:
            TYDSS_FACT();
            break;
        case 3:
            TYDSS_APPLY();
            break;
        case 6:
            TYDSS_ANALYSIS();
            TYDSS_FACT();
            TYDSS_APPLY();
            break;
        case -2:
            TYDSS_CLEAN();
            break;
        default:
            printf("job is not suppot\n");
    }
}
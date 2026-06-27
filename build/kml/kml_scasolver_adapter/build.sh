#!/bin/bash
set -e

dest_path=$1

LIB_ROOT_PATH=$(cd $(dirname $0) && command pwd -P)

solver_include=${dest_path}/../include
if [ ! -e "${solver_include}/HYPRE_kp.h" ]; then
    cp ${LIB_ROOT_PATH}/include/HYPRE_kp.h ${solver_include}
fi

if [ ! -e "${solver_include}/petscksp_kp.h" ]; then
    cp ${LIB_ROOT_PATH}/include/petscksp_kp.h ${solver_include}
fi

if [ ! -e "${solver_include}/MUMPS_kp.h" ]; then
    cp ${LIB_ROOT_PATH}/include/MUMPS_kp.h ${solver_include}
fi
rm -rf ${LIB_ROOT_PATH}/build

if [ ! -d "${LIB_ROOT_PATH}/build" ];then
    mkdir ${LIB_ROOT_PATH}/build
fi

cd ${LIB_ROOT_PATH}/build/
cmake .. -DSOLVER_FLOAT_TYPE=double -DKSCASOLVER_PATH=${dest_path}
make clean || exit "$?"
make -j32 2>&1 | tee -a $LIB_ROOT_PATH/build/build.log || exit "$?"
cp libHYPRE_kp.so ${dest_path}/noarch/
cp libpetsc_kp.so ${dest_path}/noarch/
cp libdmumps_kp.so ${dest_path}/noarch/
#!/bin/bash
set -e

dest_path=$1

LIB_ROOT_PATH=$(cd $(dirname $0) && command pwd -P)

fftw_include=${dest_path}/../../include
if [ ! -e "${fftw_include}/fftw3.h" ]; then
    cp ${LIB_ROOT_PATH}/include/fftw3.h ${fftw_include}
fi

if [ ! -e "${fftw_include}/fftw3.f" ]; then
    cp ${LIB_ROOT_PATH}/include/fftw3.f ${fftw_include}
fi

rm -rf ${LIB_ROOT_PATH}/build
# build library of double precision float
if [ ! -d "${LIB_ROOT_PATH}/build" ];then
    mkdir ${LIB_ROOT_PATH}/build
fi

cd ${LIB_ROOT_PATH}/build/
cmake ../ -DFFT_FLOAT_TYPE=double -DKFFT_PATH=${dest_path}
make clean || exit "$?"
make -j32 2>&1 | tee -a $LIB_ROOT_PATH/build/build.log || exit "$?"

# build library of single precision float
cd ${LIB_ROOT_PATH}/build/
cmake ../ -DFFT_FLOAT_TYPE=float -DKFFT_PATH=${dest_path}
make clean || exit "$?"
make -j32 2>&1 | tee -a $LIB_ROOT_PATH/build/build.log || exit "$?"
cp -d libfftw* ${dest_path}
cd ${dest_path}
! [[ -h libfftw3.so.3 ]] && ln -s libfftw3.so.1.0.0 libfftw3.so.3
! [[ -h libfftw3f.so.3 ]] && ln -s libfftw3f.so.1.0.0 libfftw3f.so.3

mv libfftw* ${dest_path}/../noarch/
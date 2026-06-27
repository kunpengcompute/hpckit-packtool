#!/bin/bash
gcc_root=$(cd $(dirname $BASH_SOURCE)/.. && command pwd -P)
export PATH=${gcc_root}/bin:$PATH
export LD_LIBRARY_PATH=${gcc_root}/lib64:${gcc_root}/lib64_public:$LD_LIBRARY_PATH
export TERMINFO=${gcc_root}/lib/terminfo
export CC=gcc
export CXX=g++
export FC=gfortran
export F90=gfortran
export F77=gfortran
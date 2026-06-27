#!/bin/bash
bisheng_root=$(cd $(dirname $BASH_SOURCE)/.. && command pwd -P)
export PATH=${bisheng_root}/bin:$PATH
export LD_LIBRARY_PATH=${bisheng_root}/lib:$LD_LIBRARY_PATH
export CC=clang
export CXX=clang++
export FC=flang
export F90=flang
export F77=flang
export KMP_DISABLE_MEMKIND_INIT=true

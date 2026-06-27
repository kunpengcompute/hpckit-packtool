#!/bin/bash

kutacc_root=$(cd $(dirname $BASH_SOURCE)/.. && command pwd -P)
export LD_LIBRARY_PATH=${kutacc_root}/lib:$LD_LIBRARY_PATH
export LIBRARY_PATH=${kutacc_root}/lib:$LIBRARY_PATH
export CPATH=${kutacc_root}/include:$CPATH
export INCLUDE=${kutacc_root}/include:$INCLUDE
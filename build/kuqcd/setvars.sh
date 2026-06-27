#!/bin/bash

kuqcd_root=$(cd $(dirname $BASH_SOURCE)/.. && command pwd -P)
export LD_LIBRARY_PATH=${kuqcd_root}/lib:$LD_LIBRARY_PATH
export LIBRARY_PATH=${kuqcd_root}/lib:$LIBRARY_PATH
export CPATH=${kuqcd_root}/include:$CPATH
export INCLUDE=${kuqcd_root}/include:$INCLUDE
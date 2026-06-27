#!/bin/bash

kudnn_root=$(cd $(dirname $BASH_SOURCE)/.. && command pwd -P)
export LD_LIBRARY_PATH=${kudnn_root}/lib:$LD_LIBRARY_PATH
export LIBRARY_PATH=${kudnn_root}/lib:$LIBRARY_PATH
export CPATH=${kudnn_root}/include:$CPATH
export INCLUDE=${kudnn_root}/include:$INCLUDE
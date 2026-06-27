#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: build kutacc
# Author: Huawei
# Create: 2025-05-14
#-----------------------------------------------------------------------------------

set -e

kutacc_tar=$(cd $(dirname $0) && command pwd -P)
source ${kutacc_tar}/../common.sh
bootstrapper=${kutacc_tar}/bootstrapper.conf
kutacc_comp_tar=""

operate()
{
    cd ${pkg_src}
    local comp=$1
    if [ -n "$2" ]; then
        comp=$1_$2
    fi
    local comp_tar=$(read_value "$bootstrapper" "${comp}_tar")
    decompress "${comp_tar}.tar.gz"
    find ${comp_tar} -type f -name \*.h -exec chmod a+r {} \; # all user add read

    if [[ "$comp" == "kutacc_Bisheng" ]]; then
        mkdir -p ${comp_tar}/env
        cp ${build_dir}/setvars.sh ${comp_tar}/env/
        cp -r ${build_dir}/modulefiles ${comp_tar}/
        kutacc_comp_tar=${comp_tar}
    else
        cp -a ${comp_tar}/lib/* ${kutacc_comp_tar}/lib/
        cp -a ${comp_tar}/include/* ${kutacc_comp_tar}/include/
        compress "${kutacc_comp_tar}.tar.gz.done" "${kutacc_comp_tar}"
        mv ${pkg_src}/${kutacc_comp_tar}.tar.gz.done ${pkg_dst}/${kutacc_comp_tar}.tar.gz
        rm -rf ${comp_tar}
        rm -rf ${kutacc_comp_tar}
    fi
}

operate kutacc Bisheng
operate kutacc_core Bisheng
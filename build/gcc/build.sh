#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: build gcc
# Author: Huawei
# Create: 2025-01-02
#-----------------------------------------------------------------------------------

set -e

gcc_dir=$(cd $(dirname $0) && command pwd -P)
source ${gcc_dir}/../common.sh
bootstrapper=${gcc_dir}/bootstrapper.conf

operate()
{
    cd ${pkg_src}
    local comp=$1
    if [ -n "$2" ]; then
        comp=$1_$2
    fi
    local comp_tar=$(read_value "$bootstrapper" "${comp}_tar")
    comp=$1
    decompress "${comp_tar}.tar.gz"
    rm -f "${comp_tar}/lib64/libtinfo.so"
    rm -f "${comp_tar}/lib64/libtinfo.so.6"
    find ${comp_tar} -type f -name \*.h -exec chmod a+r {} \; # all user add read
    chmod 755 -R ${comp_tar}
    mkdir -p ${comp_tar}/env
    cp ${build_dir}/setvars.sh ${comp_tar}/env/
    cp -r ${build_dir}/modulefiles ${comp_tar}/
    compress "${comp_tar}.tar.gz.done" "${comp_tar}"
    mv ${pkg_src}/${comp_tar}.tar.gz.done ${pkg_dst}/${comp_tar}.tar.gz
    rm -rf ${comp_tar}
}

operate gcc
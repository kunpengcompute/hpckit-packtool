#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: build kupl
# Author: Huawei
# Create: 2025-01-03
#-----------------------------------------------------------------------------------

set -e

kupl_dir=$(cd $(dirname $0) && command pwd -P)
source ${kupl_dir}/../common.sh
bootstrapper=${kupl_dir}/bootstrapper.conf

operate_kupl()
{
    cd ${pkg_src}
    local comp=$1
    if [ -n "$2" ]; then
        comp=$1_$2
    fi
    local comp_tar=$(read_value "$bootstrapper" "${comp}_tar")
    decompress "${comp_tar}.tar.gz"
    find ${comp_tar} -type f -name \*.h -exec chmod a+r {} \; # all user add read
    if [ -d "${comp_tar}/bin" ];then
        chmod 755 ${comp_tar}/bin/*
    fi
    mkdir -p ${comp_tar}/env
    rm -f ${comp_tar}/"鲲鹏HPCKit软件许可协议 V1.0.txt"
    cp ${build_dir}/setvars.sh ${comp_tar}/env/
    cp -r ${build_dir}/modulefiles ${comp_tar}/
    compress "${comp_tar}.tar.gz.done" "${comp_tar}"
    mv ${pkg_src}/${comp_tar}.tar.gz.done ${pkg_dst}/${comp_tar}.tar.gz
    rm -rf ${comp_tar}
}

operate_kupl kupl GCC
operate_kupl kupl Bisheng
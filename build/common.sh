#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: common func
# Author: Huawei
# Create: 2025-01-02
#-----------------------------------------------------------------------------------

set -e

build_dir=$(cd $(dirname $0) && command pwd -P)
pkg_src=${root_dir}/package
pkg_dst=${root_dir}/HPCKit/package

read_value()
{
    local file="$1"
    local variable_name="$2"
    local value=$(grep "$variable_name" "$file" | awk -F= '{print $2}'| tr -d '\r')
    echo "$value"
}

use_pigz=1

decompress() {
    local pkg_name="$1"
    echo "decompress $pkg_name"
    which pigz >/dev/null 2>&1;
    if [[ $? -eq 0 ]] && [[ ${use_pigz} -eq 1 ]]; then
        pigz -dck "$pkg_name" | tar xf - --no-same-owner
    else
        tar zxf "$pkg_name" --no-same-owner
    fi
}

compress() {
    local pkg_name="$1"
    local dir_name="$2"
    echo "compress $pkg_name"
    which pigz >/dev/null 2>&1;
    if [[ $? -eq 0 ]] && [[ ${use_pigz} -eq 1 ]]; then
        tar cf - "${dir_name}" | pigz -k > "${pkg_name}"
    else
        tar zcf "${pkg_name}" "${dir_name}"
    fi
}

get_pkg_name() {
    local pkg_full_name=$(basename $1)
    echo ${pkg_full_name%.tar.gz}
}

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
    if [ -d "${comp_tar}/bin" ];then
        chmod 755 ${comp_tar}/bin/*
    fi
    mkdir -p ${comp_tar}/env
    cp ${build_dir}/setvars.sh ${comp_tar}/env/
    cp -r ${build_dir}/modulefiles ${comp_tar}/
    compress "${comp_tar}.tar.gz.done" "${comp_tar}"
    mv ${pkg_src}/${comp_tar}.tar.gz.done ${pkg_dst}/${comp_tar}.tar.gz
    rm -rf ${comp_tar}
}
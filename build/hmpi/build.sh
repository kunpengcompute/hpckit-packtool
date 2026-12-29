#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: build hmpi
# Author: Huawei
# Create: 2025-01-02
#-----------------------------------------------------------------------------------

set -e

hmpi_dir=$(cd $(dirname $0) && command pwd -P)
hmpi_pkg_src_path=${hmpi_dir}/../../package
hmpi_pkg_dst_path=${hmpi_dir}/../../HPCKit/package
source ${hmpi_dir}/../common.sh
bootstrapper=${hmpi_dir}/bootstrapper.conf

combine_HMPI()
{
    local hmpi=$1
    local compiler=$2
    local close_pkg=$(find $hmpi -name "Hyper-MPI_aarch64_$compiler*")
    echo $close_pkg
    local close_pkg_name=$(get_pkg_name $close_pkg)
    decompress $close_pkg
    chmod -R u+w ${close_pkg_name}
    chmod 755 ${close_pkg_name}/xucg/lib/*
    local open_pkgs=$(find . -name "$hmpi*$compiler*")
    for open_pkg in ${open_pkgs[@]}; do
        echo $open_pkg
        local open_pkg_name=$(get_pkg_name $open_pkg)

        if echo "$open_pkg_name" | grep -q "debug"; then
            local open_pkg_name_temp=$(echo $open_pkg_name | sed s/GCC.*_/GCC_/ | sed s/Bisheng.*_/Bisheng_/)
            local open_pkg_name_new=$(echo $open_pkg_name_temp | sed s/openEuler20.03SP3_/openEuler20.03_/ | sed s/openEuler22.03SP2_/openEuler22.03_/)
            decompress "${open_pkg_name}.tar.gz"
            mv $open_pkg_name $open_pkg_name_new
            open_pkg_name=$open_pkg_name_new
            mkdir -p ${open_pkg_name}/debug
            mv ${open_pkg_name}/hmpi ${open_pkg_name}/debug/hmpi
            mv ${open_pkg_name}/hucx ${open_pkg_name}/debug/hucx
            mv ${open_pkg_name}/xucg ${open_pkg_name}/debug/xucg
            mkdir -p ${open_pkg_name}/debug/hmpi/lib/openmpi/
            mkdir -p ${open_pkg_name}/debug/xucg/lib/planc/
            mkdir -p ${open_pkg_name}/debug/kurmcl/
            cp -a ${close_pkg_name}/kurmcl/* ${open_pkg_name}/debug/kurmcl/
            cp -r ${hmpi_dir}/env ${open_pkg_name}/
            cp -r ${hmpi_dir}/modulefiles ${open_pkg_name}/
            rm -f ${open_pkg_name}/install.sh
            compress "${open_pkg_name}.tar.gz.done" "${open_pkg_name}"
            mv ${open_pkg_name}.tar.gz.done ${hmpi_pkg_dst_path}/${open_pkg_name}.tar.gz
            rm -rf ${open_pkg_name}
        else
            local open_pkg_name_temp=$(echo $open_pkg_name | sed s/GCC.*_/GCC_/ | sed s/Bisheng.*_/Bisheng_/)
            local open_pkg_name_new=$(echo $open_pkg_name_temp | sed s/openEuler20.03SP3_/openEuler20.03_/ | sed s/openEuler22.03SP2_/openEuler22.03_/)
            decompress "${open_pkg_name}.tar.gz"
            mv $open_pkg_name $open_pkg_name_new
            open_pkg_name=$open_pkg_name_new
            mkdir -p ${open_pkg_name}/release
            mv ${open_pkg_name}/hmpi ${open_pkg_name}/release/hmpi
            mv ${open_pkg_name}/hucx ${open_pkg_name}/release/hucx
            mv ${open_pkg_name}/xucg ${open_pkg_name}/release/xucg
            mkdir -p ${open_pkg_name}/release/hmpi/lib/openmpi/
            mkdir -p ${open_pkg_name}/release/xucg/lib/planc/
            mkdir -p ${open_pkg_name}/release/kurmcl/
            cp -a ${close_pkg_name}/hmpi/* ${open_pkg_name}/release/hmpi/lib/openmpi/
            cp -a ${close_pkg_name}/xucg/lib/* ${open_pkg_name}/release/xucg/lib/planc/
            cp -a ${close_pkg_name}/kurmcl/* ${open_pkg_name}/release/kurmcl/
            cp -r ${hmpi_dir}/env ${open_pkg_name}/
            cp -r ${hmpi_dir}/modulefiles ${open_pkg_name}/
            rm -f ${open_pkg_name}/install.sh
            compress "${open_pkg_name}.tar.gz.done" "${open_pkg_name}"
            mv ${open_pkg_name}.tar.gz.done ${hmpi_pkg_dst_path}/${open_pkg_name}.tar.gz
            rm -rf ${open_pkg_name}
        fi
    done
    rm -rf ${close_pkg_name}
}

operate()
{
    cd ${hmpi_pkg_src_path}
    local comp=$1
    local comp_tar=$(read_value "$bootstrapper" "${comp}_tar")
    decompress "${comp_tar}.tar.gz"
    combine_HMPI ${comp_tar} $2
    rm -rf ${comp_tar}
}

operate hmpi GCC
operate hmpi Bisheng

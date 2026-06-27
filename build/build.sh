#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: Generate kblas share library
# Author: Huawei
# Create: 2025-01-02
#-----------------------------------------------------------------------------------

set -e

current_dir=$(cd $(dirname $0) && command pwd -P)
export root_dir=$current_dir/..
package_path=$current_dir/../HPCKit/package
bootstrapper=$current_dir/bootstrapper.conf
source $current_dir/common.sh
package_name=$(read_value "$bootstrapper" "package_name")
package_version=$(read_value "$bootstrapper" "package_version")
package_full_name=${package_name}_${package_version}_Linux-aarch64
mkdir -p $package_path

tar_pack()
{
    cd $current_dir/..
    chmod 600 HPCKit/install.sh
    cp -rT HPCKit ${package_full_name}
    compress "${package_full_name}.tar.gz" "${package_full_name}"
}

component=("kml" "hmpi" "kupl" "hio" "gcc" "bisheng" "kutacc" "kudnn" "kuqcd")

HPCKit_build()
{
    for comp in "${component[@]}"; do
        echo "build ${comp}..."
        sh ${current_dir}/${comp}/build.sh
    done
}

HPCKit_build
tar_pack
echo ${package_full_name}
#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: build kml
# Author: Huawei
# Create: 2025-01-03
#-----------------------------------------------------------------------------------

set -e

curpath=$(
  cd $(dirname $0)
  pwd
)

kml_ISAtypes=("neon" "sve" "sve512")

kml_zip=$(sed '/^kml_zip=/!d;s/.*=//;s/\r//' ${curpath}/bootstrapper.conf)
kml_rpm=$(sed '/^kml_rpm=/!d;s/.*=//;s/\r//' ${curpath}/bootstrapper.conf)
kml_version=$(sed '/^kml_version=/!d;s/.*=//;s/\r//' ${curpath}/bootstrapper.conf)
kml_packname=$(sed '/^kml_packname=/!d;s/.*=//;s/\r//' ${curpath}/bootstrapper.conf)

# 定义初始化工作目录
package_path=${curpath}/../../package
kml_pack_path=${package_path}/kml
mkdir -p ${kml_pack_path}
kml_gcc_dir=${kml_pack_path}/tmp_kml_gcc
kml_bisheng_dir=${kml_pack_path}/tmp_kml_bisheng
[[ -d "${kml_gcc_dir}" ]] && { rm -rf ${kml_gcc_dir};mkdir -p ${kml_gcc_dir}; } || mkdir -p ${kml_gcc_dir}
[[ -d "${kml_bisheng_dir}" ]] && { rm -rf ${kml_bisheng_dir};mkdir -p ${kml_bisheng_dir}; } || mkdir -p ${kml_bisheng_dir}

cp ${kml_pack_path}/../*${kml_zip}*.zip ${kml_pack_path}
cd ${kml_pack_path};unzip ${kml_zip}_${kml_version}.zip -d ${kml_gcc_dir}
cd ${kml_pack_path};unzip ${kml_zip}_${kml_version}_bisheng.zip -d ${kml_bisheng_dir}

kml_tar_dir=${kml_pack_path}/${kml_packname}-kml.${kml_version}
[[ -d "${kml_tar_dir}" ]] && { rm -rf ${kml_tar_dir};mkdir -p ${kml_tar_dir}; } || mkdir -p ${kml_tar_dir}
mkdir -p ${kml_tar_dir}/{env,modulefiles}
chmod u+x ${curpath}/install.sh
cp -r ${curpath}/install.sh ${kml_tar_dir}
cp -r ${curpath}/setvars.sh ${kml_tar_dir}/env
cp -r ${curpath}/modulefiles/* ${kml_tar_dir}/modulefiles

kml_untar()
{
    local kml_location=$1
    local kml_libtype=$2
    cd ${kml_location}
    tar -xzvf ${kml_rpm}-${kml_version}.aarch64.tar.gz
    rm -rf ${kml_location}/kml/lib/nofcma 2>/dev/null
    mkdir -p ${kml_tar_dir}/${kml_libtype}
    cp -r ${kml_location}/kml/lib/* ${kml_tar_dir}/${kml_libtype}
    cp -r ${kml_location}/kml/include ${kml_tar_dir}

}

kml_untar ${kml_gcc_dir} gcclib
kml_untar ${kml_bisheng_dir} bishenglib

open_lapack_pkg=$(sed '/^open_lapack_pkg=/!d;s/.*=//;s/\r//' ${curpath}/bootstrapper.conf)
open_scalapack_pkg=$(sed '/^open_scalapack_pkg=/!d;s/.*=//;s/\r//' ${curpath}/bootstrapper.conf)
opensource_dir=${curpath}/../../package/kml/opensource
mkdir -p ${opensource_dir}
if [ -f "${package_path}/${open_lapack_pkg}" ]; then
    cp ${package_path}/${open_lapack_pkg} ${opensource_dir}
fi
if [ -f "${package_path}/${open_scalapack_pkg}" ]; then
    cp ${package_path}/${open_scalapack_pkg} ${opensource_dir}
fi

build_open()
{
    local kml_libtype=$1
    sh ${curpath}/kml_fft_adapter/build.sh ${kml_tar_dir}/$kml_libtype/${kml_ISAtypes[0]}
    shift

    sh ${curpath}/kml_scasolver_adapter/build.sh ${kml_tar_dir}/$kml_libtype
}

build_open gcclib ${kml_ISAtypes[@]}

export CC=${bisheng_path}/bin/clang
export CXX=${bisheng_path}/bin/clang++
export FC=${bisheng_path}/bin/flang
export OMPI_CC=${bisheng_path}/bin/clang
export OMPI_FC=${bisheng_path}/bin/flang
export PATH=${bisheng_path}/bin:${bisheng_mpi_path}/bin:$PATH
export LD_LIBRARY_PATH=${bisheng_path}/lib:${bisheng_mpi_path}/lib:$LD_LIBRARY_PATH

build_open bishenglib ${kml_ISAtypes[@]}

cd ${kml_pack_path}; tar zcf ${kml_packname}-kml.${kml_version}.tar.gz ${kml_packname}-kml.${kml_version}
package_dir=${curpath}/../../HPCKit/package
mkdir -p ${package_dir}
cp ${kml_packname}-kml.${kml_version}.tar.gz ${package_dir}

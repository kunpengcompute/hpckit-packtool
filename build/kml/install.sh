#!/bin/bash

set -e

root_path=$(
  cd $(dirname $0)
  pwd
)

_script_name="install.sh"
using_gcc="false"
using_bisheng="false"
prefix="/opt/kml"
cputype=""
kmllib=""
implementer=$(cat /proc/cpuinfo | grep "CPU implementer" | awk 'NR==1{printf $4}')
part=$(cat /proc/cpuinfo | grep "CPU part" | awk 'NR==1{printf $4}')
cputype="${implementer}-${part}"

function usage()
{
    echo "sh ${_script_name} [--prefix=xxx] [--use-gcc] [--use-bisheng]"
    echo "--prefix                : Setting the installation directory. The default installation directory is /opt/kml"
    echo "--use-bisheng           : Install the KML package built by the bisheng compiler."
    echo "--use-gcc               : Install the KML package built by the gcc compiler."
    echo "--help                  : Help Description."
    exit 0
}

# 参数解析
function get_param()
{
    ARGS=$(getopt -o '' --long enable-lapack-full,enable-scalapack-full,prefix:,use-gcc,use-bisheng,help -- "$@")
    eval set -- "$ARGS"

    # 处理参数框架
    while true; do
        case "$1" in
            --help)
                usage
                shift
                ;;
            --prefix)
                prefix="$2"
                shift 2
                ;;
            --use-bisheng)
                using_bisheng="true"
                shift 1
                ;;
            --use-gcc)
                using_gcc="true"
                shift 1
                ;;
            --)
                shift
                break
                ;;
            *)
                echo "Unknown option: $1"
                exit 1
                ;;
        esac
    done
}

function get_libpath()
{
    if [ "${using_bisheng}" = "true" ] && [ "${using_gcc}" = "true" ]; then
        kmllib="all"
    elif [ "${using_bisheng}" = "true" ]; then
        kmllib="bishenglib"
    elif [ "${using_gcc}" = "true" ]; then
        kmllib="gcclib"
    fi
}

function copy_kmlfiles()
{
    local compilerType=$1
    mkdir -p ${prefix}/${compilerType}/{lib,include,env,modulefiles}
    cp -r ${root_path}/modulefiles/* ${prefix}/${compilerType}/modulefiles
    cp -r ${root_path}/env/* ${prefix}/${compilerType}/env
    cp -r ${root_path}/${compilerType}lib/* ${prefix}/${compilerType}/lib
    cp -r ${root_path}/include/* ${prefix}/${compilerType}/include
}

function install()
{
    get_libpath
    if [ "${kmllib}" = "all" ]; then
        copy_kmlfiles gcc
        copy_kmlfiles bisheng
    elif [ "${kmllib}" = "gcclib" ]; then
        copy_kmlfiles gcc
    elif [ "${kmllib}" = "bishenglib" ]; then
        copy_kmlfiles bisheng
    fi
}

function main()
{
    get_param $@
    install
}

main $@
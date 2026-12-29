#!/bin/bash

setvars_hmpi_mode_list=("release" "debug")
mode="release"

hmpi_check_options() {
    local list
    eval list="\${setvars_hmpi_${1}_list[@]}"
    local value=$2
    value_is_true="true"
    if ! echo "${list[@]}" | grep -w -q "$value"; then
        echo -e "\e[31m'$value' is invalid, 'hmpi_$1' has been set to the default value.\e[0m"
        value_is_true="false"
    fi
}

hmpi_parse_args() {
    while [ "$#" -gt 0 ]; do
        case "$1" in
        --mode=*)
            hmpi_check_options mode "${1#*=}"
            if [[ $value_is_true == "true" ]] ; then
                mode="${1#*=}"
            fi
            shift
            ;;
        *)
            echo "Unknown option: $1"
            shift
            ;;
        esac
    done
}

hmpi_parse_args $@

hwmpi=$(cd $(dirname $BASH_SOURCE)/.. && command pwd -P)
export OPAL_PREFIX=${hwmpi}/${mode}/hmpi
export PATH=${hwmpi}/${mode}/hmpi/bin:${hwmpi}/${mode}/hucx/bin:${hwmpi}/${mode}/xucg/bin:$PATH
export INCLUDE=${hwmpi}/${mode}/hmpi/include:${hwmpi}/${mode}/hucx/include:${hwmpi}/${mode}/xucg/include:${hwmpi}/${mode}/kurmcl/include:$INCLUDE
export LD_LIBRARY_PATH=${hwmpi}/${mode}/hmpi/lib:${hwmpi}/${mode}/hucx/lib:${hwmpi}/${mode}/xucg/lib:${hwmpi}/${mode}/kurmcl/lib:$LD_LIBRARY_PATH
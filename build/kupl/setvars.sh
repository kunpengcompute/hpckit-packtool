#!/bin/bash

setvars_kupl_mode_list=("release" "prof")
mode="release"

kupl_check_options() {
    local list
    eval list="\${setvars_kupl_${1}_list[@]}"
    local value=$2
    value_is_true="true"
    if ! echo "${list[@]}" | grep -w -q "$value"; then
        echo -e "\e[31m'$value' is invalid, 'kupl_$1' has been set to the default value.\e[0m"
        value_is_true="false"
    fi
}

kupl_parse_args() {
    while [ "$#" -gt 0 ]; do
        case "$1" in
        --mode=*)
            kupl_check_options mode "${1#*=}"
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

kupl_parse_args $@

kupl_root=$(cd $(dirname $BASH_SOURCE)/.. && command pwd -P)/${mode}
export LD_LIBRARY_PATH=${kupl_root}/lib:$LD_LIBRARY_PATH
export LIBRARY_PATH=${kupl_root}/lib:$LIBRARY_PATH
export CPATH=${kupl_root}/include:$CPATH
export INCLUDE=${kupl_root}/include:$INCLUDE
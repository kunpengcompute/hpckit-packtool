#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: build kutacc
# Author: Huawei
# Create: 2025-05-14
#-----------------------------------------------------------------------------------

set -e

kuqcd_tar=$(cd $(dirname $0) && command pwd -P)
source ${kuqcd_tar}/../common.sh
bootstrapper=${kuqcd_tar}/bootstrapper.conf

operate kuqcd Bisheng
operate kuqcd GCC

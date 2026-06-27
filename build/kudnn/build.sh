#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: build kudnn
# Author: Huawei
# Create: 2025-05-14
#-----------------------------------------------------------------------------------

set -e

kudnn_tar=$(cd $(dirname $0) && command pwd -P)
source ${kudnn_tar}/../common.sh
bootstrapper=${kudnn_tar}/bootstrapper.conf

operate kudnn GCC
operate kudnn Bisheng
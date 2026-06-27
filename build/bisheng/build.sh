#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: build bisheng
# Author: Huawei
# Create: 2025-01-02
#-----------------------------------------------------------------------------------

set -e

bisheng_dir=$(cd $(dirname $0) && command pwd -P)
source ${bisheng_dir}/../common.sh
bootstrapper=${bisheng_dir}/bootstrapper.conf

operate bisheng
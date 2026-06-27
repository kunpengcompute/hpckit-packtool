#!/bin/bash
#------------------------------------------------------------------------------------
# Copyright: Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
# Description: build hio
# Author: Huawei
# Create: 2025-01-02
#-----------------------------------------------------------------------------------

set -e

hio_dir=$(cd $(dirname $0) && command pwd -P)
source ${hio_dir}/../common.sh
bootstrapper=${hio_dir}/bootstrapper.conf

operate hio
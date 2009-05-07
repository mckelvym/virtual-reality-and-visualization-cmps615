#!/bin/bash

export VJ_BASE_DIR=/usr
#export VJ_BASE_DIR=$CBSUPPORT/

if [ ! -n "$VJ_BASE_DIR" ] ; then
    echo "\$VJ_BASE_DIR not set."
    exit -1
fi

echo "make clean && make -j 4 && export VJ_CFG_PATH=$PWD/juggler_config_files && ./vrproj"
#make clean && 
make -j 4 && export VJ_CFG_PATH=$PWD/juggler_config_files && ./vrproj

#!/bin/bash
source ~/any360-tests/me_common.sh
export SEED UDATA
EXE=$HOME/any360-tests/me/build-1128/mirrorsedge
exec ~/any360-tests/run_ab.sh me-rexglue-ab-2 "$EXE" 133 5 "$COMMON --vsync=false" -- " | " -- " | --any360_gpu=false --any360_sys_groups=input,xam,files"

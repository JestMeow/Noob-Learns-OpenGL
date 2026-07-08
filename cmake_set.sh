#!/bin/bash

set -a
source .env
set +a

ARG=$1

APPS=("triangle" "wireframe_cube" "normal_cube")

ARG_IS_NOT_VALID=1

for item in "${APPS[@]}"; do
    if [[ $ARG == $item ]]; then
        cmake -D EXEC=$1 -D GLFW_ROOT=$GLFW_ROOT -D GLM_ROOT=$GLM_ROOT -G $BUILD_TOOL -S ./apps/small -B build
        echo "App set to ${1}"
        ARG_IS_NOT_VALID=0
        break
    fi
done

if [[ $ARG_IS_NOT_VALID == 1 ]]; then
    echo "Invalid Argument."
fi

if [[ $2 == "r" ]]; then
    ./run.sh
fi

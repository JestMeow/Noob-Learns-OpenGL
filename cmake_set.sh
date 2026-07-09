#!/bin/bash

set -a
source .env
set +a

ARG=$1

SMALL_APPS=("triangle" "wireframe_cube" "normal_cube")

APPS=("cube_stuff")

ARG_IS_NOT_VALID=1

rm -rf build

for app in "${SMALL_APPS[@]}"; do
    if [[ $ARG == $app ]]; then
        cmake   -D EXEC=$1 \
                -D GLFW_ROOT=$GLFW_ROOT \
                -D GLM_ROOT=$GLM_ROOT \
                -G $BUILD_TOOL \
                -S ./apps/small \
                -B build

        echo "App set to ${1}"
        ARG_IS_NOT_VALID=0
        break
    fi
done

for app in "${APPS[@]}"; do
    if [[ $ARG == $app ]]; then
        cmake   -D GLFW_ROOT=$GLFW_ROOT \
                -D GLM_ROOT=$GLM_ROOT \
                -G $BUILD_TOOL \
                -S ./apps/$ARG \
                -B build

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


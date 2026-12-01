#!/usr/bin/env sh

cd "$(dirname "$0")" || exit 1

if [ -z "$1" ]; then
    MODE="release"

elif [ "$1" = "dev" ]; then
    MODE="debug"

fi

xmake config --mode="$MODE"
xmake build -j16 vexa || exit $?

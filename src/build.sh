#!/usr/bin/env bash
set -euo pipefail

include_flags=()
if [[ -n ${EMBREE_INCLUDE_DIR:-} ]]; then
    include_flags+=("-I$EMBREE_INCLUDE_DIR")
fi

"${CXX:-g++}" -std=c++17 -Ofast -fopenmp "${include_flags[@]}" \
    film.cpp "${EMBREE_LINK_FLAG:--lembree4}" -o film

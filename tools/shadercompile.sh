#!/bin/bash

if [ $# -lt 2 ]; then
    echo "Usage: $0 <shader_file in shader directory> <stage>"
    exit 1
fi

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SHADER="$ROOT/resource/shaders/$1"
OUTPUT="$ROOT/resource/shaders/spirv"

mkdir -p "$OUTPUT"

NAME=$(basename "${1%.*}")

slangc "$SHADER" \
    -stage "$2" \
    -target spirv \
    -profile spirv_1_6 \
    -o "$OUTPUT/$NAME.spv"

if [ $? -ne 0 ]; then
    echo "Compilation failed."
    exit 1
fi

echo "Compiled: $SHADER"
echo "Output:   $OUTPUT/$NAME.spv"

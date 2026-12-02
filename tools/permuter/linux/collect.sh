#!/bin/bash
# usage: collect.sh JOBS_DIR  -> JOBS_DIR/results/ with every match (score 0) plus scores.txt
J=$(realpath "$1"); R="$J/results"; mkdir -p "$R"; : > "$R/scores.txt"
for d in "$J"/func_*; do
  f=$(basename "$d")
  b=$(ls -d "$d"/output-* 2>/dev/null | sed 's/.*output-\([0-9]*\)-.*/\1/' | sort -n | head -1)
  echo "$f ${b:-none} $(awk -v f=$f '$1==f{print $2}' "$J/index.txt")" >> "$R/scores.txt"
  [ "$b" = 0 ] && cp "$(ls -d "$d"/output-0-* | head -1)/source.c" "$R/$f.c" && cp "$d/flags.txt" "$R/$f.flags"
done
echo "$(ls "$R"/*.c 2>/dev/null | wc -l) matches; best scores in $R/scores.txt (func best start)"

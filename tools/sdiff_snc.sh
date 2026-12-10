#!/bin/bash
[ -n "$CCC_SNCENV" ] && [ -f "$CCC_SNCENV" ] && . "$CCC_SNCENV"
exec python3 "$(dirname "$0")/sdiff.py" "$@"

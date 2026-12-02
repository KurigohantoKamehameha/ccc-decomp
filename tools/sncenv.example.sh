# Environment for the SNC matcher (tools/gccmatch.py with GCC_FLAGSETS="-O2 CPP|-O2|-O2 -Xc=cp").
# Copy to /opt/sncenv.sh (the pipeline scripts source that path) and point it at your own files.
# SNC (pspsnc.exe and its DLLs, SN Systems ProDG for PSP 1.2.7503.0) is not distributed here.
export WIBO=/opt/wibo          # https://github.com/decompals/wibo
export SNC_DIR=/opt/snc        # folder with pspsnc.exe
export TMPDIR=/opt/snct        # keep it small: wibo rescans the working folder on every lookup
export GCC_WORK=/opt/sncw      # per-worker build folders

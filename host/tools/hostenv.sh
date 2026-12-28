# Sourced (. hostenv.sh, $REPO set) by the scripts that run on the host: what a BSD host (macOS) lacks, for the PATH
# (host/tools/shim: timeout, touch -d, stat, wc, od). The emulator environment
# host/tools/guestenv.sh.
command -v timeout >/dev/null 2>&1 || PATH=$REPO/host/tools/shim:$PATH
export PATH

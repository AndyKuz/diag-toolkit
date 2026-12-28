#!/bin/bash
# Tests regtool, printing every check in the order it runs.
#
#   bash regdev/test.sh        run everything
#   bash regdev/test.sh -x     stop at the first failure
#
# Rebuilds regtool first, so you never test an old build.

cd "$(dirname "$0")/.." || exit 1
STOP=0; [ "$1" = "-x" ] && STOP=1

if [ -z "$T" ]; then
    make build/regtool || { echo "BUILD FAILED"; exit 1; }
    T=./build/regtool
fi

F=$(mktemp -u /tmp/regdev_test.XXXXXX)
ERR=$(mktemp)
trap 'rm -f "$F" "$ERR"' EXIT
n=0; passes=0; fails=0

if [ -t 1 ]; then G=$'\e[32m'; R=$'\e[31m'; B=$'\e[1m'; N=$'\e[0m'; else G=; R=; B=; N=; fi

section() { echo; echo "${B}$*${N}"; }

pass() { n=$((n + 1)); passes=$((passes + 1)); printf '%s[PASS]%s %2d  %s\n' "$G" "$N" "$n" "$1"; }

fail() {        # fail <name> <detail line>...
    n=$((n + 1)); fails=$((fails + 1))
    printf '%s[FAIL]%s %2d  %s\n' "$R" "$N" "$n" "$1"; shift
    printf '             %s\n' "$@"
    [ "$STOP" = 1 ] && summary
}

summary() {
    echo
    echo "$passes passed, $fails failed"
    [ "$fails" = 0 ] && { echo "P1 PASS"; exit 0; }
    exit 1
}

# check <expected exit code> <expected output, or - to ignore> <args...>
check() {
    local want_rc=$1 want_out=$2 out rc; shift 2
    out=$("$T" -f "$F" "$@" 2>"$ERR"); rc=$?
    if [ "$rc" = "$want_rc" ] && { [ "$want_out" = "-" ] || [ "$out" = "$want_out" ]; }; then
        pass "regtool $*"
        return
    fi
    local lines=()
    [ "$rc" = "$want_rc" ] || lines+=("exit code: wanted $want_rc, got $rc")
    if [ "$want_out" != "-" ] && [ "$out" != "$want_out" ]; then
        lines+=("wanted: '$want_out'" "got:    '$out'")
    fi
    [ -s "$ERR" ] && lines+=("stderr: $(head -n 1 "$ERR")")
    fail "regtool $*" "${lines[@]}"
}

section "New device"
check 0 "VERSION (0x20) = 0x01020000"   read VERSION
check 0 "CTRL (0x00) = 0x00000000"      read CTRL

section "Read and write"
check 0 ""                              write CTRL 0x1
check 0 "CTRL (0x00) = 0x00000001"      read CTRL
check 0 "CTRL (0x00) = 0x00000001"      read 0x0
check 0 ""                              write 0x100 0xdeadbeef
check 0 "0x100 = 0xdeadbeef"            read 0x100

section "Fields"
check 0 ""                              set LINK_CFG.WIDTH 8
check 0 ""                              set LINK_CFG.SPEED 5
check 0 "8"                             get LINK_CFG.WIDTH
check 0 "5"                             get LINK_CFG.SPEED
check 0 "LINK_CFG (0x08) = 0x00000085"  read LINK_CFG
check 0 "1"                             get VERSION.MAJOR
check 0 "2"                             get VERSION.MINOR
check 0 ""                              set SCRATCH.DATA 0xFFFFFFFF
check 0 "4294967295"                    get SCRATCH.DATA

section "Bad input (exit code 2)"
check 2 -                               read FOO
check 2 -                               read 0x3
check 2 -                               read 0x1000
check 2 -                               write CTRL 12abc
check 2 -                               write VERSION 0
check 2 -                               write 0x20 0
check 2 -                               set VERSION.MAJOR 3
check 2 -                               set LINK_CFG.SPEED 16
check 2 -                               get LINK_CFG.FOO
check 2 -                               get LINK_CFG
check 2 -                               frobnicate
check 2 -

section "Bad input changed nothing"
check 0 "5"                             get LINK_CFG.SPEED
check 0 "VERSION (0x20) = 0x01020000"   read VERSION

section "Scratch"
check 0 ""                              write SCRATCH 0x1234
check 0 "scratch: PASS"                 scratch
check 0 "SCRATCH (0x10) = 0x00001234"   read SCRATCH

section "Poll"
check 0 "poll: OK"                      poll CTRL.ENABLE 1 50
check 1 "poll: TIMEOUT"                 poll STATUS.DONE 1 50
check 0 "poll: OK"                      poll STATUS.DONE 0 50

start=$(date +%s%N)
timeout 5 "$T" -f "$F" poll STATUS.DONE 1 300 > /dev/null 2>&1
ms=$(( ($(date +%s%N) - start) / 1000000 ))
if [ "$ms" -ge 300 ] && [ "$ms" -lt 1500 ]; then
    pass "poll waits for the whole timeout"
else
    fail "poll waits for the whole timeout" "asked for 300 ms, took $ms ms"
fi

section "Dump"
d=$("$T" -f "$F" dump 2>/dev/null)
for want in CTRL STATUS LINK_CFG ERR_CNT SCRATCH VERSION "WIDTH=8" "MAJOR=1"; do
    if [[ "$d" == *"$want"* ]]; then pass "dump shows $want"
    else fail "dump shows $want" "not found on stdout"; fi
done

section "A file that isn't a device"
head -c 100 /dev/zero > "$F"
check 2 -                               read CTRL
size=$(stat -c %s "$F")
if [ "$size" = 100 ]; then pass "file size is unchanged"
else fail "file size is unchanged" "was 100 bytes, now $size"; fi

summary
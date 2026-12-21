#!/usr/bin/env bash
# Compile every artifact, check validator tests, generators, AC solutions,
# and verify WA solutions fail on their intended counterexamples.
# Needs g++ and curl (curl only to fetch testlib.h the first time).
#
#   ./verify.sh
#
set -u
cd "$(dirname "$0")"

TESTLIB_DIR=${TESTLIB_DIR:-.testlib}
TESTLIB=$TESTLIB_DIR/testlib.h
if [ ! -f "$TESTLIB" ]; then
  mkdir -p "$TESTLIB_DIR"
  echo "fetching testlib.h into $TESTLIB_DIR ..."
  if ! curl -fsSL -o "$TESTLIB" https://raw.githubusercontent.com/MikeMirzayanov/testlib/master/testlib.h; then
    echo "could not download testlib.h - set TESTLIB_DIR to a directory that contains it"; exit 1
  fi
fi

BIN=$(mktemp -d)
trap 'rm -rf "$BIN"' EXIT
pass=0; fail=0
ok() { printf '  ok    %s\n' "$1"; pass=$((pass+1)); }
no() { printf '  FAIL  %s\n' "$1"; fail=$((fail+1)); }

cc() { g++ -O2 -std=c++17 -I "$TESTLIB_DIR" -o "$2" "$1" 2>"$BIN/cc.log" || { cat "$BIN/cc.log"; return 1; }; }

# --- validators: exit 0 = valid, exit 3 = invalid (testlib) -------------------
check_validator() {
  local prob=$1 src=$2; shift 2
  echo "[$prob] validator"
  cc "$src" "$BIN/val" || { no "$prob validator compiles"; return; }
  ok "validator compiles"
  local spec file want got
  for spec in "$@"; do
    file=${spec%%:*}; want=${spec##*:}
    "$BIN/val" < "$(dirname "$src")/validator-tests/$file" > /dev/null 2>&1
    got=$?
    if [ "$got" = "$want" ]; then ok "validator-tests/$file -> exit $got (declared $want)"
    else no "validator-tests/$file -> exit $got, declared $want"; fi
  done
}

# --- generators: every one compiles, runs, and its output validates ----------
check_generators() {
  local prob=$1 dir=$2
  echo "[$prob] generators"
  local g name
  for g in "$dir"/*.cpp; do
    name=$(basename "$g" .cpp)
    if ! cc "$g" "$BIN/gen_$name"; then no "generator $name compiles"; continue; fi
    ok "generator $name compiles"
    case $name in
      gen_all)   "$BIN/gen_$name" 2000 mixed 1 > "$BIN/g.in" 2>/dev/null ;;
      *)         "$BIN/gen_$name" 1 > "$BIN/g.in" 2>/dev/null ;;
    esac
    if "$BIN/val" < "$BIN/g.in" > /dev/null 2>&1; then ok "generator $name (seed 1) produces valid input"
    else no "generator $name (seed 1) produces input the validator rejects"; fi
  done
}

# --- solutions against samples ----------------------------------------------
check_sample() {
  local label=$1 exe=$2 in=$3 out=$4
  if "$exe" < "$in" > "$BIN/o.txt" 2>/dev/null && diff -q "$BIN/o.txt" "$out" > /dev/null; then
    ok "$label matches $out"
  else
    no "$label does not match $out"
  fi
}

check_wa() {
  local label=$1 exe=$2 in=$3 expected=$4
  if "$exe" < "$in" > "$BIN/o.txt" 2>/dev/null && ! diff -q "$BIN/o.txt" "$expected" > /dev/null; then
    ok "$label disagrees with expected output, as tagged"
  else
    no "$label unexpectedly matched expected output"
  fi
}

P1=problems/01-diagonals-of-light
P2=problems/02-el-lo2a-feast-challenge
P3=problems/03-online-queries

check_validator "1 diagonals-of-light" $P1/validator.cpp 01:0 02:3 03:3 04:3 05:3
check_generators "1 diagonals-of-light" $P1/generators

check_validator "2 el-lo2a" $P2/validator.cpp 01:0 02:3 03:3 04:3 05:3 06:3
check_generators "2 el-lo2a" $P2/generators

check_validator "3 online-queries" $P3/validator.cpp 01:0 02:3 03:0
check_generators "3 online-queries" $P3/generators

echo "[1 diagonals-of-light] solutions"
cc $P1/solutions/main.cpp "$BIN/p1" && check_sample "main.cpp" "$BIN/p1" $P1/samples/01.in $P1/samples/01.out || no "main.cpp compiles"
for w in wa_bfs wa_only_main_diag; do
  cc $P1/solutions/$w.cpp "$BIN/p1_$w" && check_wa "$w.cpp" "$BIN/p1_$w" $P1/samples/01.in $P1/samples/01.out || no "$w.cpp compiles"
done
cc $P1/solutions/tle_bruteforce.cpp "$BIN/p1_tle" && check_sample "tle_bruteforce.cpp (small sample)" "$BIN/p1_tle" $P1/samples/01.in $P1/samples/01.out || no "tle_bruteforce.cpp compiles"

echo "[2 el-lo2a] solutions"
for s in Sol2OPT Saad; do
  cc $P2/solutions/$s.cpp "$BIN/p2_$s" && check_sample "$s.cpp" "$BIN/p2_$s" $P2/samples/01.in $P2/samples/01.out || no "$s.cpp compiles"
done
cc $P2/solutions/wa_unordered_multiset.cpp "$BIN/p2_wa_ms" && check_wa "wa_unordered_multiset.cpp" "$BIN/p2_wa_ms" $P2/samples/01.in $P2/samples/01.out || no "wa_unordered_multiset.cpp compiles"
printf "1\n1000 8000\n" > "$BIN/p2_ovf.in"
printf "573222681\n" > "$BIN/p2_ovf.out"
cc $P2/solutions/wa_int_overflow.cpp "$BIN/p2_wa_ovf" && {
  check_sample "wa_int_overflow.cpp (passes sample 01)" "$BIN/p2_wa_ovf" $P2/samples/01.in $P2/samples/01.out
  check_wa "wa_int_overflow.cpp (fails 1000 8000)" "$BIN/p2_wa_ovf" "$BIN/p2_ovf.in" "$BIN/p2_ovf.out"
} || no "wa_int_overflow.cpp compiles"
cc "$P2/solutions/TLE&MLE.cpp" "$BIN/p2_tle" && ok "TLE&MLE.cpp compiles (tagged TLE/MLE, not run)" || no "TLE&MLE.cpp compiles"

echo "[3 online-queries] solutions"
for s in main_correct main_alt; do
  if cc $P3/solutions/$s.cpp "$BIN/p3_$s"; then
    for i in 01 02 03; do
      check_sample "$s.cpp (sample $i)" "$BIN/p3_$s" $P3/samples/$i.in $P3/samples/$i.out
    done
  else
    no "$s.cpp compiles"
  fi
done
cc $P3/solutions/main_wrong.cpp "$BIN/p3_wrong" && check_wa "main_wrong.cpp" "$BIN/p3_wrong" $P3/samples/01.in $P3/samples/01.out || no "main_wrong.cpp compiles"
printf "4\n1 5\n1 5\n2 5\n3 5\n" > "$BIN/p3_mset.in"
printf "YES\n" > "$BIN/p3_mset.out"
cc $P3/solutions/wa_set_instead_of_multiset.cpp "$BIN/p3_wa_set" && check_wa "wa_set_instead_of_multiset.cpp" "$BIN/p3_wa_set" "$BIN/p3_mset.in" "$BIN/p3_mset.out" || no "wa_set_instead_of_multiset.cpp compiles"
printf "2\n1 1\n3 1000000008\n" > "$BIN/p3_col.in"
printf "NO\n" > "$BIN/p3_col.out"
cc $P3/solutions/wa_single_hash.cpp "$BIN/p3_wa_hash" && check_wa "wa_single_hash.cpp" "$BIN/p3_wa_hash" "$BIN/p3_col.in" "$BIN/p3_col.out" || no "wa_single_hash.cpp compiles"
cc $P3/solutions/main_tle.cpp "$BIN/p3_tle" && ok "main_tle.cpp compiles (tagged TLE, not run)" || no "main_tle.cpp compiles"
if command -v javac > /dev/null; then
  if javac -d "$BIN" $P3/solutions/Main.java 2> /dev/null; then ok "Main.java compiles"; else no "Main.java compiles"; fi
else
  echo "  skip  Main.java (no javac)"
fi

echo
echo "$pass passed, $fail failed"
[ "$fail" = 0 ]

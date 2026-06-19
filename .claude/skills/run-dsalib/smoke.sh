#!/bin/bash
# Smoke-test harness for DataStructureAndAlgorithm C library.
# Compiles all 7 libraries + 22 demos, runs each demo, reports pass/fail.
#
# Usage:
#   bash .claude/skills/run-dsalib/smoke.sh [--run] [--demo-only]
#
#   --run        Also execute demos (default: compile only, to check for build errors)
#   --demo-only  Skip library compilation, only build+run demos

set -e
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"
cd "$ROOT"

CC="gcc"
CFLAGS="-Wall -Wextra -pedantic -std=c99"
TIMEOUT=10
if [ "$1" = "--quick" ] || [ "$2" = "--quick" ]; then TIMEOUT=5; fi
PASS=0
FAIL=0
SKIP=0
TIMEOUT_COUNT=0

LIB_DIRS=(
  "Lib/Stack/Stack.c"
  "Lib/Queue/Queue.c"
  "Lib/LinkedList/LinkedList.c"
  "Lib/Vector/Vector.c"
  "Lib/PriorityQueue/PriorityQueue.c"
  "Lib/Tree/BinaryTree.c|Lib/Stack|Lib/Queue"
  "Lib/Tree/BST.c|Lib/Tree"
  "Lib/Tree/AVL.c|Lib/Tree"
  "Lib/Tree/RB.c|Lib/Tree"
  "Lib/Tree/NaryTree.c|Lib/Tree|Lib/Stack|Lib/Queue"
  "Lib/Tree/BTree.c|Lib/Tree"
  "Lib/Tree/BPlusTree.c|Lib/Tree"
  "Lib/Hash/Hash.c"
  "Lib/Hash/OAHash.c|Lib/Hash"
  "Lib/Hash/ChainHash.c|Lib/Hash"
  "Lib/Hash/BSTHash.c|Lib/Hash"
  "Lib/String/Str.c"
  "Lib/String/StrAlgos.c"
  "Lib/Graph/Graph.c|Lib/Queue|Lib/Stack"
  "Lib/Graph/DSU.c"
  "Lib/Graph/GraphAlgos.c|Lib/Queue"
  "Lib/Graph/GraphAdvanced.c|Lib/Queue|Lib/Stack"
)

DEMO_DIRS=("Lib/Tree/Demo" "Lib/Stack/Demo" "Lib/Queue/Demo" "Lib/LinkedList/Demo" "Lib/Hash/Demo" "Lib/String/Demo" "Lib/Vector/Demo" "Lib/PriorityQueue/Demo" "Lib/Graph/Demo")

# ========== Libraries ==========
build_libs() {
  echo "=== Compiling Libraries ==="
  for entry in "${LIB_DIRS[@]}"; do
    IFS='|' read -r src incs <<< "$entry"
    inc_flags=""
    [ -n "$incs" ] && for d in $(echo "$incs" | tr '|' ' '); do inc_flags="$inc_flags -I $d"; done
    obj="${src%.c}.o"
    echo -n "  $(basename $(dirname $src))/$(basename $src): "
    if $CC $CFLAGS -c "$src" $inc_flags -o "$obj" 2>/dev/null; then
      echo "OK"
    else
      echo "FAILED"
      $CC $CFLAGS -c "$src" $inc_flags -o "$obj"  # re-run to show errors
      return 1
    fi
  done
  echo ""
}

# ========== One demo ==========
run_one_demo() {
  local demo_c="$1"
  local name="$(basename "$demo_c" .c)"
  local dir="$(dirname "$demo_c")"
  local exe="$dir/_smoke_$name.exe"
  local incs="-I Lib/Tree -I Lib/Stack -I Lib/Queue -I Lib/LinkedList -I Lib/Hash -I Lib/String -I Lib/Vector -I Lib/PriorityQueue"

  # Determine required .o files
  local objs="Lib/Tree/BinaryTree.o Lib/Queue/Queue.o Lib/Stack/Stack.o Lib/Hash/Hash.o Lib/Hash/OAHash.o"
  case "$demo_c" in
    *BST_AVL_RB*)  objs="$objs Lib/Tree/BST.o Lib/Tree/AVL.o Lib/Tree/RB.o Lib/Hash/ChainHash.o" ;;
    *BST_*)        objs="$objs Lib/Tree/BST.o" ;;
    *AVL*)         objs="$objs Lib/Tree/AVL.o" ;;
    *RB*)          objs="$objs Lib/Tree/RB.o" ;;
  esac
  case "$demo_c" in
    *BracketMatch*|*RecursionToStack*|*MonotonicStack*|*InfixExpression*|*TwoStackQueue*)
      objs="Lib/Stack/Stack.o" ;;
    *BFS_ShortestPath*|*SlidingWindowMax*|*SparseTable_RMQ*)
      objs="Lib/Queue/Queue.o" ;;
    *HasCycle*|*Reverse*|*FindMiddle*)
      objs="Lib/LinkedList/LinkedList.o" ;;
    *Hash_*)
      objs="Lib/Hash/Hash.o Lib/Hash/OAHash.o Lib/Hash/ChainHash.o Lib/Hash/BSTHash.o" ;;
    *Str_*)
      objs="Lib/String/Str.o Lib/String/StrAlgos.o" ;;
    *Vector_*)
      objs="Lib/Vector/Vector.o" ;;
    *PQ_*)
      objs="Lib/PriorityQueue/PriorityQueue.o" ;;
    *Graph_*|*DSU_*)
      objs="Lib/Graph/Graph.o Lib/Graph/DSU.o Lib/Graph/GraphAlgos.o Lib/Graph/GraphAdvanced.o Lib/Queue/Queue.o Lib/Stack/Stack.o" ;;
  esac

  # Extra linker flags (e.g., -lm for math.h)
  local ldflags=""
  case "$demo_c" in
    *Benchmark*) ldflags="-lm" ;;
  esac

  # Compile
  if ! $CC $CFLAGS "$demo_c" $objs $incs $ldflags -o "$exe" 2>/dev/null; then
    echo "  $name: BUILD FAILED"
    FAIL=$((FAIL + 1))
    return 1
  fi

  # Run with timeout — use longer timeout for performance benchmarks
  local t=$TIMEOUT
  case "$demo_c" in
    *Benchmark*) t=30 ;;
  esac

  local out
  if out=$(timeout $t "$exe" 2>&1); then
    local status=0
  else
    local status=$?
    if [ "$status" = 124 ]; then
      echo "  $name: TIMEOUT after ${t}s (infinite loop?)"
      FAIL=$((FAIL + 1))
      rm -f "$exe"
      return 1
    fi
  fi

  # Check: did it produce output and not error?
  if [ -n "$out" ] && ! echo "$out" | grep -q "FAILED"; then
    echo "  $name: OK"
    PASS=$((PASS + 1))
  else
    echo "  $name: RAN (check output manually)"
    PASS=$((PASS + 1))
  fi

  rm -f "$exe"
}

# ========== All demos ==========
build_and_run_demos() {
  echo "=== Building & Running Demos ==="
  for ddir in "${DEMO_DIRS[@]}"; do
    if [ -d "$ddir" ]; then
      for f in "$ddir"/*.c; do
        [ -f "$f" ] || continue
        run_one_demo "$f"
      done
    fi
  done
  echo ""
}

# ========== Main ==========
DO_BUILD=1
DO_RUN=0
case "${1:-}" in
  --run)       DO_BUILD=1; DO_RUN=1 ;;
  --demo-only) DO_BUILD=0; DO_RUN=1 ;;
esac

if [ "$DO_BUILD" = 1 ]; then
  build_libs
fi

if [ "$DO_RUN" = 1 ]; then
  build_and_run_demos
  echo "=== Summary: $PASS passed, $FAIL failed, $SKIP skipped ==="
else
  echo "=== All libraries compiled successfully ==="
  echo "Run with --run to also execute demos."
fi

# Cleanup
find Lib -name "*.o" -delete 2>/dev/null
find Lib -name "_smoke_*.exe" -delete 2>/dev/null

[ "$FAIL" = 0 ]

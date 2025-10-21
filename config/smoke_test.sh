#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DRY_RUN=0
if [[ ${1-} == "--dry-run" ]]; then
  DRY_RUN=1
fi

REPORT="$SCRIPT_DIR/smoke_test_results.txt"
: > "$REPORT"

echo "Smoke test started at: $(date)" | tee -a "$REPORT"

run() {
  if [[ $DRY_RUN -eq 1 ]]; then
    echo DRY: $*
  else
    echo RUN: $*
    eval "$@"
  fi
}

# Simple helper to run a curl with timeout and check for non-empty body
check_endpoint() {
  local url="$1" expect_substr="$2" name="$3"
  echo "Checking $name -> $url" | tee -a "$REPORT"
  if [[ $DRY_RUN -eq 1 ]]; then
    echo "DRY-RUN: would curl $url" | tee -a "$REPORT"
    return 0
  fi

  set +e
  out=$(curl -sS --max-time 10 "$url")
  rc=$?
  set -e

  if [[ $rc -ne 0 ]]; then
    echo "FAIL: $name curl failed (rc=$rc)" | tee -a "$REPORT"
    return 1
  fi

  if [[ -n "$expect_substr" && $(printf '%s' "$out" | grep -qF "$expect_substr"; echo $?) -ne 0 ]]; then
    echo "FAIL: $name did not contain expected text" | tee -a "$REPORT"
    echo "--- response start ---" >> "$REPORT"
    printf '%s\n' "$out" >> "$REPORT"
    echo "--- response end ---" >> "$REPORT"
    return 1
  fi

  echo "OK: $name" | tee -a "$REPORT"
  return 0
}

# Tests (adjust expected substrings to something stable)
check_endpoint "http://localhost/api/prog1?word=hello" "letters used" "prog1" || true
check_endpoint "http://localhost/api/prog2?name1=Alice&age1=30&years1=5&salary1=50000&name2=Bob&age2=28&years2=3&salary2=45000" "Alice" "prog2" || true

echo "Smoke test finished at: $(date)" | tee -a "$REPORT"

# Exit with non-zero if any FAIL lines present
if grep -q "^FAIL:" "$REPORT"; then
  echo "One or more smoke tests failed. See $REPORT"
  exit 1
fi

echo "All smoke tests passed. Report saved to $REPORT"
exit 0

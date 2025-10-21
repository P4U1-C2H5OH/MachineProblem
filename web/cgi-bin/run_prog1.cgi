#!/usr/bin/env bash
set -euo pipefail

printf 'Content-Type: text/plain\n\n'

# Read input (supports GET and POST simple forms)
if [ "${REQUEST_METHOD:-GET}" = "POST" ]; then
  # Read body up to CONTENT_LENGTH
  if [ -n "${CONTENT_LENGTH:-}" ]; then
    read -r -n ${CONTENT_LENGTH} BODY || true
  else
    read -r BODY || true
  fi
else
  BODY="${QUERY_STRING:-}"
fi

# Extract 'word' parameter (URL-encoded) safely
url_decode() {
  local s="$1"
  s="${s//+/ }"
  printf '%b' "${s//%/\\x}"
}
extract_param() {
  local qs="$1" name="$2"
  local IFS='&' pair
  for pair in $qs; do
    case "$pair" in
      "$name"=*) printf '%s' "${pair#${name}=}"; return 0 ;;
    esac
  done
  return 1
}

raw=""
raw=$(extract_param "$BODY" word 2>/dev/null || true)
word=""
if [ -n "$raw" ]; then
  word="$(url_decode "$raw")"
fi

# Basic validation: non-empty, short, allow only safe chars
if [ -z "$word" ]; then
  printf 'Error: missing word parameter\n'
  exit 1
fi
if [ ${#word} -gt 200 ]; then
  printf 'Error: input too long\n'
  exit 1
fi
if printf '%s' "$word" | grep -qE '[^A-Za-z0-9_\- ]'; then
  printf 'Error: invalid characters in input\n'
  exit 1
fi

exec /opt/prog1/prog1 "$word"

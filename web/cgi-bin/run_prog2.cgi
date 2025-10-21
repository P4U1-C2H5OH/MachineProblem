#!/usr/bin/env bash
set -euo pipefail

printf 'Content-Type: text/plain\n\n'

# Read input (supports GET and POST simple forms)
if [ "${REQUEST_METHOD:-GET}" = "POST" ]; then
  if [ -n "${CONTENT_LENGTH:-}" ]; then
    read -r -n ${CONTENT_LENGTH} BODY || true
  else
    read -r BODY || true
  fi
else
  BODY="${QUERY_STRING:-}"
fi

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

# Expected form parameters (use these names in your HTML form):
# name1, age1, years1, salary1, name2, age2, years2, salary2
get() { local v; v=$(extract_param "$BODY" "$1" 2>/dev/null || true); printf '%s' "$v"; }

raw_name1=$(get name1)
raw_age1=$(get age1)
raw_years1=$(get years1)
raw_salary1=$(get salary1)
raw_name2=$(get name2)
raw_age2=$(get age2)
raw_years2=$(get years2)
raw_salary2=$(get salary2)

name1="$(url_decode "$raw_name1")"
age1="$(url_decode "$raw_age1")"
years1="$(url_decode "$raw_years1")"
salary1="$(url_decode "$raw_salary1")"
name2="$(url_decode "$raw_name2")"
age2="$(url_decode "$raw_age2")"
years2="$(url_decode "$raw_years2")"
salary2="$(url_decode "$raw_salary2")"

err() { printf 'Status: 400 Bad Request\nContent-Type: text/plain\n\n'; printf '%s\n' "$1"; exit 1; }

# Basic validation
validate_name() {
  local n="$1"
  if [ -z "$n" ]; then err "Missing name: $2"; fi
  if [ ${#n} -gt 100 ]; then err "Name too long: $2"; fi
  if printf '%s' "$n" | grep -qE "[^[:alnum:] _'-]"; then
    # allow letters, numbers, space, underscore, hyphen, apostrophe
    err "Invalid characters in name: $2"
  fi
}

validate_int_positive() {
  local v="$1" label="$2"
  if ! printf '%s' "$v" | grep -qE '^[0-9]+$'; then err "$label must be a non-negative integer"; fi
}

validate_int_positive_nonzero() {
  local v="$1" label="$2"
  validate_int_positive "$v" "$label"
  if [ "$v" -le 0 ]; then err "$label must be > 0"; fi
}

validate_name "$name1" "name1"
validate_int_positive_nonzero "$age1" "age1"
validate_int_positive "$years1" "years1"
validate_int_positive "$salary1" "salary1"
validate_name "$name2" "name2"
validate_int_positive_nonzero "$age2" "age2"
validate_int_positive "$years2" "years2"
validate_int_positive "$salary2" "salary2"

exec /opt/prog2/prog2 "$name1" "$age1" "$years1" "$salary1" "$name2" "$age2" "$years2" "$salary2"

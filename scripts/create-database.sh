#!/usr/bin/env bash
set -euo pipefail

if [[ $# -ne 1 ]]; then
    printf 'Usage: %s <new-database-path>\n' "$0" >&2
    exit 2
fi

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
mkdir -p -- "$(dirname -- "$1")"
database_dir="$(cd -- "$(dirname -- "$1")" && pwd)"
database_path="$database_dir/$(basename -- "$1")"

if [[ -e "$database_path" ]]; then
    printf 'Refusing to overwrite existing database: %s\n' "$database_path" >&2
    exit 1
fi

command -v sqlite3 >/dev/null || {
    printf 'sqlite3 is required to create the database.\n' >&2
    exit 1
}

temporary_database="$(mktemp "$database_dir/.database-init.XXXXXX")"
cleanup() {
    rm -f -- "$temporary_database" "$temporary_database-wal" "$temporary_database-shm"
}
trap cleanup EXIT

sqlite3 "$temporary_database" < "$script_dir/src/database/schema.sql" >/dev/null
sqlite3 "$temporary_database" < "$script_dir/src/database/employees.sql"
sqlite3 "$temporary_database" < "$script_dir/src/database/items.sql"
sqlite3 "$temporary_database" < "$script_dir/src/database/dashboard_seed.sql"
sqlite3 "$temporary_database" < "$script_dir/src/database/prices_seed.sql"

# The employee/customer SQL files are one-time migrations for existing databases.
sqlite3 "$temporary_database" "PRAGMA wal_checkpoint(TRUNCATE);" >/dev/null

integrity="$(sqlite3 "$temporary_database" "PRAGMA integrity_check;")"
if [[ "$integrity" != "ok" ]]; then
    printf 'Database integrity check failed:\n%s\n' "$integrity" >&2
    exit 1
fi

foreign_key_errors="$(sqlite3 "$temporary_database" "PRAGMA foreign_key_check;")"
if [[ -n "$foreign_key_errors" ]]; then
    printf 'Database foreign-key check failed:\n%s\n' "$foreign_key_errors" >&2
    exit 1
fi

# Linking within the same directory installs the completed database without
# replacing a file created concurrently after the initial existence check.
ln -- "$temporary_database" "$database_path"
printf 'Created database: %s\n' "$database_path"

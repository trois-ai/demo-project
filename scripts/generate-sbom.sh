#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
TARGET_BIN=${1:-"$ROOT_DIR/build/debug/secure_warning_demo"}
SBOM_DIR="$ROOT_DIR/build/sbom"
SBOM_CACHE="$ROOT_DIR/build/sbom-cache"
GRYPE_CACHE="$ROOT_DIR/build/grype-cache"
SBOM_PATH="$SBOM_DIR/secure_warning_demo.cdx.json"

if ! command -v syft >/dev/null 2>&1; then
  echo "error: syft not found in PATH" >&2
  exit 1
fi

if [[ ! -x "$TARGET_BIN" ]]; then
  echo "error: target binary '$TARGET_BIN' not found or not executable" >&2
  echo "       build it first, e.g.:" >&2
  echo "         cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug" >&2
  echo "         cmake --build build/debug" >&2
  exit 1
fi

mkdir -p "$SBOM_DIR" "$SBOM_CACHE"
XDG_CACHE_HOME="$SBOM_CACHE" SYFT_CHECK_FOR_APP_UPDATES=0 \
  syft "file:$TARGET_BIN" -o cyclonedx-json >"$SBOM_PATH"
echo "SBOM written to $SBOM_PATH"

if command -v grype >/dev/null 2>&1; then
  mkdir -p "$GRYPE_CACHE"
  GRYPE_DB_CACHE_DIR="$GRYPE_CACHE" GRYPE_UPDATE_CHECK=false \
    grype "sbom:$SBOM_PATH" "${GRYPE_ARGS:-}"
else
  echo "grype not found; vulnerability scan skipped" >&2
fi

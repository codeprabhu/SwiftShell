#!/usr/bin/env bash

set -e

echo
echo "======================================"
echo "       SwiftShell Installer"
echo "======================================"
echo

# SwiftShell currently supports Linux.
if [[ "$(uname -s)" != "Linux" ]]; then
    echo "Error: SwiftShell currently supports Linux only."
    exit 1
fi

# Check basic build tools.
for cmd in gcc make; do
    if ! command -v "$cmd" >/dev/null 2>&1; then
        echo "Error: '$cmd' is required but was not found."
        exit 1
    fi
done

# Check cJSON headers.
if [[ ! -f /usr/include/cjson/cJSON.h ]] && \
   [[ ! -f /usr/local/include/cjson/cJSON.h ]]; then
    echo "Error: cJSON development headers were not found."
    echo
    echo "Install cJSON using your distribution's package manager."
    echo "Arch/EndeavourOS: sudo pacman -S cjson"
    echo "Debian/Ubuntu:    sudo apt install libcjson-dev"
    exit 1
fi

echo "[1/3] Building SwiftShell..."
make clean
make

echo
echo "[2/3] Installing SwiftShell..."

sudo install -Dm755 swift /usr/local/bin/swift

echo
echo "[3/3] Verifying installation..."

if command -v swift >/dev/null 2>&1; then
    echo
    echo "======================================"
    echo "   SwiftShell installed successfully!"
    echo "======================================"
    echo
    echo "Run:"
    echo
    echo "    swift"
    echo
else
    echo "Installation completed, but /usr/local/bin"
    echo "does not appear to be in your PATH."
fi
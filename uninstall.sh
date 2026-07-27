#!/usr/bin/env bash

set -e

echo
echo "SwiftShell Uninstaller"
echo "----------------------"
echo

if [[ -f /usr/local/bin/swift ]]; then
    sudo rm /usr/local/bin/swift
    echo "SwiftShell removed from /usr/local/bin/swift"
else
    echo "SwiftShell is not installed in /usr/local/bin."
fi

echo
echo "Done."
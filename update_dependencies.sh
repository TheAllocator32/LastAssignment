#!/usr/bin/env bash
set -e

cd "$(dirname "$0")"

echo "Updating vcpkg repository..."
git -C vcpkg pull

echo "Checking for package updates..."
./vcpkg/vcpkg update

echo "Listing upgradable packages..."
./vcpkg/vcpkg upgrade --no-dry-run

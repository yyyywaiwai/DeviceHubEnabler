#!/bin/sh
set -eu

[ "$#" -eq 1 ] && [ -f "$1" ] || {
    echo "usage: $0 /path/to/CoreDeviceUtilities" >&2
    exit 2
}

for arch in arm64 arm64e; do
    symbols=$(nm -arch "$arch" -gj "$1")
    printf '%s\n' "$symbols" | grep -Fqx '_$s19CoreDeviceUtilities28MediaStreamSupportedFeaturesV7currentACvgZ'
    printf '%s\n' "$symbols" | grep -Fqx '_$s19CoreDeviceUtilities28MediaStreamSupportedFeaturesV8rawValueACs6UInt64V_tcfC'
    printf '%s\n' "$symbols" | grep -Fqx '_$s19CoreDeviceUtilities07CurrentB0V20isCustomerRestrictedSbvg'
done
echo 'DDI symbols present for arm64 and arm64e'

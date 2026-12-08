#!/bin/bash
# gnu_overlay2.sh — Create a flashable candidate image by overlaying GNU code onto the original firmware.
# Usage: gnu_overlay2.sh <original.BIN> <gnu.elf> <output.BIN>
set -euo pipefail

ORIG="$1"
ELF="$2"
OUT="$3"

export PATH="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}/bin:$PATH"

# Copy the original firmware
cp "$ORIG" "$OUT"
echo "Copied original: $(stat -c%s "$OUT") bytes"

# Extract and overlay each code section
for SEC in .text SYSTRAP CRT0 ENTRY; do
    # Get the link address of the section (field 5, not 6)
    ADDR=$(fr30-elf-readelf -S "$ELF" | grep " $SEC " | awk '{print $5}')
    if [ -z "$ADDR" ]; then
        echo "WARNING: Section $SEC not found in ELF" >&2
        continue
    fi
    
    # Extract the section to a temp file
    TMP=$(mktemp)
    fr30-elf-objcopy -O binary --only-section="$SEC" "$ELF" "$TMP" 2>/dev/null || {
        echo "WARNING: Failed to extract $SEC" >&2
        rm -f "$TMP"
        continue
    }
    
    SIZE=$(stat -c%s "$TMP")
    OFFSET=$((0x$ADDR - 0x10000000))
    
    if [ $OFFSET -lt 0 ] || [ $((OFFSET + SIZE)) -gt $(stat -c%s "$OUT") ]; then
        echo "WARNING: $SEC at $ADDR (offset $OFFSET) doesn't fit in image" >&2
        rm -f "$TMP"
        continue
    fi
    
    # Overlay the section
    dd if="$TMP" of="$OUT" bs=1 seek=$OFFSET count=$SIZE conv=notrunc 2>/dev/null
    echo "Overlaid $SEC: $ADDR ($SIZE bytes)"
    rm -f "$TMP"
done

echo "Output: $OUT ($(stat -c%s "$OUT") bytes)"

#!/bin/sh
set -e
cd "$(dirname "$0")"
VERSION="0.99.94"
ARCHIVE="Citadel_v${VERSION}_x64.7z"
ARCHIVE_BASE="${ARCHIVE%.7z}"
OUTDIR="${1:-..}"
STAGE="$OUTDIR/$ARCHIVE_BASE"
mkdir -p "$OUTDIR"
rm -rf "$STAGE"
mkdir -p "$STAGE/Data" "$STAGE/Models" "$STAGE/Screenshots"
(cd Data && tar cf - --exclude='*.bin' .) | (cd "$STAGE/Data" && tar xf -)
cp -r Fonts Textures Audio "$STAGE/"
(cd Models && tar cf - --exclude='*.blend' .) | (cd "$STAGE/Models" && tar xf -)
cp voxen  "$STAGE/Citadel"
cp voxen.exe "$STAGE/Citadel.exe"
cp LICENSE "$STAGE/"
sed -i \
    -e 's/^ResolutionWidth = .*/ResolutionWidth = 1366/' \
    -e 's/^ResolutionHeight = .*/ResolutionHeight = 768/' \
    -e 's/^AA = .*/AA = 0/' \
    -e 's/^Shadows = .*/Shadows = 0/' \
    -e 's/^SSR = .*/SSR = 0/' \
    -e 's/^ModelDetail = .*/ModelDetail = 0/' \
    -e 's/^GI = .*/GI = 0/' \
    -e 's/^Reverb = .*/Reverb = 0/' \
    -e 's/^VolumeMusic = .*/VolumeMusic = 25/' \
    -e 's/^MouseSensitivity = .*/MouseSensitivity = 10/' \
    "$STAGE/Data/Config.ini"
report_sizes=${REPORT_SIZES:-1}
bytes_of() { du --apparent-size -sb "$1" 2>/dev/null | awk '{print $1}'; }
human() { numfmt --to=iec --suffix=B "$1" 2>/dev/null || awk -v b="$1" 'BEGIN{split("B KiB MiB GiB TiB",u); i=1; while(b>=1024&&i<5){b/=1024;i++} printf "%.2f %s",b,u[i]}'; }

if [ "$report_sizes" != "0" ]; then
    echo ""
    echo "== Uncompressed install size (apparent) =="
    stage_total=$(bytes_of "$STAGE")
    printf "%10s  %12s  %s\n" "HUMAN" "BYTES" "ENTRY"
    for p in "$STAGE"/*; do
        [ -e "$p" ] || continue
        b=$(bytes_of "$p")
        printf "%10s  %12s  %s\n" "$(human "$b")" "$b" "$(basename "$p")"
    done | sort -k2 -nr
    printf "%10s  %12s  %s\n" "$(human "$stage_total")" "$stage_total" "TOTAL"
fi

rm -f "$OUTDIR/$ARCHIVE"
(cd "$OUTDIR" && 7z a -t7z -m0=lzma2 -mx=9 -mfb=64 -md=32m -ms=on "$ARCHIVE" "$ARCHIVE_BASE" >/dev/null)

archive_bytes=$(stat -c%s "$OUTDIR/$ARCHIVE")
echo "Archive size (7z): $(human "$archive_bytes") ($archive_bytes bytes)  $OUTDIR/$ARCHIVE"
echo "staged folder: $STAGE"

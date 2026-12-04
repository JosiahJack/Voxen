#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
PLATFORM=linux; IS_CI=false
for a; do case $a in win) PLATFORM=windows;; android) PLATFORM=android;; ci) IS_CI=true;; *) echo "Unknown: $a" >&2; exit 1;; esac; done
if [[ $PLATFORM == android ]]; then
    echo "Android build is TODO, terminating build."
    exit 1
fi
$IS_CI || clear
mkdir -p temp_build
rm -f Shaders/*.h temp_build/*.o
export TMPDIR=/dev/shm
now_ms() { date +%s%3N; }
shader_start=$(now_ms)
if ! $IS_CI; then
    TODAY=$(date +%F)
    [[ -f builds.csv ]] || echo date,builds_today > builds.csv
    TODAY_COUNT=$(awk -F, -v d="$TODAY" '
        {sub(/\r$/,"")}
        $1==d {gsub(/[^0-9]/,"",$2); n=$2+0; next}
        {print > "builds.csv.tmp"}
        END {n++; print d","n > "builds.csv.tmp"; print n}
    ' builds.csv)
    mv builds.csv{.tmp,}
    echo "Compiling voxen, total iterations today $TODAY_COUNT ($TODAY)..."
else
    echo "Compiling voxen (CI build)..."
fi
gh() {
    { [[ $PLATFORM == android ]] && printf '#version 310 es\nprecision mediump float;\nprecision mediump sampler2D;\n\n' || printf '#version 430 core\n\n'; cat "$1"; } | sed 's|//.*||g' | awk '
    /^\s*#/ {gsub(/^\s+|\s+$/,"");printf"%s\\n",$0;next}
    {gsub(/[ \t\r\n]+/," ");gsub(/^[ \t]+|[ \t]+$/,"");if(!NF)next
    gsub(/ *\* */,"*");gsub(/ *\/ */,"/");gsub(/ *\+ */,"+");gsub(/ *- */,"-");gsub(/ *< */,"<");gsub(/ *> */,">");gsub(/ *= */,"=");gsub(/ *, */,",");gsub(/ *; */,";");gsub(/ *\{ */,"{");gsub(/ *\} */,"}");gsub(/ *\( */,"(");gsub(/ *\) */,")");gsub(/ *\[ */,"[");gsub(/ *\] */,"]");gsub(/ *\. */,".")
    printf"%s",$0} END{print""}' | tr -d '\n' | sed "s/\"/\\\\\"/g;s|^|static const char* $2 = \"|;s|$|\";|" > "$1.h"
}
for s in 'ssr.compute ssrCSSrc' 'rt.compute rtCSSrc' 'rtcopy.compute rtCopyCSSrc' 'voxels.compute voxUpdCSSrc' 'depth_prepass_vert.glsl depthPrepassVertSrc' 'depth_prepass.glsl depthPrepassFragSrc' 'debugunlit_vert.glsl debugUnlitVertSrc' 'debugunlit_frag.glsl debugUnlitFragSrc' \
         'chunk_vert.glsl vertSrc' 'chunk_frag.glsl fragSrc' 'ui_vert.glsl vertUISrc' 'ui_frag.glsl fragUISrc' 'text_vert.glsl textVertSrc' 'text_frag.glsl textFragSrc' 'composite_vert.glsl quadVertSrc' 'composite_frag.glsl quadFragSrc' 'shadowmap_vert.glsl shadowmapVertSrc' 'shadowmap_frag.glsl shadowmapFragSrc' \
         'particle_vert.glsl particleVertSrc' 'particle_frag.glsl particleFragSrc' 'trail_vert.glsl trailVertSrc' 'trail_frag.glsl trailFragSrc'; do gh Shaders/${s%% *} "${s#* }"; done
printf '#include "%s.h"\n' text_{vert,frag}.glsl depth_prepass_vert.glsl depth_prepass.glsl debugunlit_{vert,frag}.glsl chunk_{vert,frag}.glsl ui_{vert,frag}.glsl shadowmap_{vert,frag}.glsl composite_{vert,frag}.glsl particle_{vert,frag}.glsl trail_{vert,frag}.glsl {ssr,rt,rtcopy,voxels}.compute > Shaders/shaders.h
COMMON_CFLAGS="-ferror-limit=500 -fvisibility=hidden -pipe -fdata-sections -Wshadow -ffunction-sections -ffast-math -std=c11 -Wall -Wextra -fno-stack-protector -fno-unwind-tables -Wno-format-nonliteral -Wno-implicit-fallthrough -Wno-initializer-overrides -Wno-switch -Wno-int-to-void-pointer-cast -fno-ident -fdeclspec -fomit-frame-pointer -g0 -Wunused -Wno-missing-field-initializers -Wtautological-compare -Wunused-parameter -Wunused-function \
               -Wno-overlength-strings -fno-math-errno -fno-sanitize=all -m64 -Oz -march=haswell -mf16c -mavx -Wbool-conversion -Wno-empty-body -nostdinc -ftrivial-auto-var-init=zero -fcolor-diagnostics -Wdouble-promotion -Wformat=2 -Wnull-dereference -Wold-style-definition -Wundef -Wpointer-arith -Wconditional-uninitialized -Wloop-analysis -Wnested-externs -Wunreachable-code-aggressive -Wunused-but-set-variable " # -Wimplicit-int-conversion
COMMON_LFLAGS="-Wl,-z,relro,-z,now,--gc-sections,--as-needed,--build-id=none"
if [ "$PLATFORM" = "windows" ]; then
    CC="zig cc -target x86_64-windows-gnu -Wframe-larger-than=65536"
    CFLAGS="-D_WIN32 $COMMON_CFLAGS -fno-strict-aliasing -Wl,-Bstatic -lmingw32 -lmingwex"
    LDFLAGS="$COMMON_LFLAGS -L. -lgdi32 -lole32 -static-libgcc"
    BINARY_NAME="voxen.exe"
else
    CC="zig cc"
    CFLAGS="$COMMON_CFLAGS -fstrict-aliasing -fmerge-all-constants -fno-plt -fno-semantic-interposition -fno-builtin"
    LDFLAGS="$COMMON_LFLAGS -target x86_64-linux-gnu.2.7 -ldl"
    BINARY_NAME="voxen"
fi
export CC=$CC
export CFLAGS=$CFLAGS
export TEMP_DIR=temp_build
SOURCES="voxen.c physics.c entity.c lib.c citadel.c ai.c weapons.c text.c textures.c models.c culling.c particles.c minigames.c"
printf '%s\n' $SOURCES | parallel -j12 'script -qefc "$CC -c {} $CFLAGS -o temp_build/{}.o" /dev/null'
$CC "$TEMP_DIR"/*.o $LDFLAGS -o "$BINARY_NAME"
if ! $IS_CI; then
    strip --strip-all "$BINARY_NAME"; upx -qqq --best --lzma "$BINARY_NAME"
    echo "Built engine as game in $(( $(now_ms) - shader_start )) ms"
    if [[ $PLATFORM == windows ]]; then
        wine "./$BINARY_NAME"
    else
        "./$BINARY_NAME"
    fi
fi
rm -f "${BINARY_NAME%.exe}.pdb"
rm -f Shaders/*.h voxen.upx #Cleanup after quitting. Doesn't affect build timer. Gives me a chance to trivially copy out .o files if I want.
rm -r temp_build
#rm -r ~/.cache/zig #Uncomment to ensure that build is fresh

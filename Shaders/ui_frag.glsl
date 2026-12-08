// ui_frag.glsl: Generic shader for unlit textured UI images (mostly cutouts)
in vec2 TexCoord;
layout(location=0) uniform uint texIndex;
layout(location=1) uniform vec4 uiTint;
layout(location=0) out vec4 outUI; // GL_COLOR_ATTACHMENT0
layout(std430,binding=12) buffer ColorBuffer { uint colors[]; };
layout(std430,binding=14) buffer TextureOffsets { uint textureOffsets[]; };
layout(std430,binding=15) buffer TextureSizes { ivec2 textureSizes[]; };
layout(std430,binding=8) buffer TexturePalettes { uint texturePalettes[]; };
layout(std430,binding=9) buffer TexturePaletteOffsets { uint texturePaletteOffsets[]; };
vec4 getTextureColor(uint texIdx, ivec2 texCoord, int texSizeX) {
    uint pixelOffset = textureOffsets[texIdx] + uint(texCoord.y) * texSizeX + uint(texCoord.x);
    uint slotIndex = pixelOffset >> 2u;
    uint packedIdx = colors[slotIndex];
    uint localOffset = pixelOffset & 3u;
    uint paletteIndex = (packedIdx >> (localOffset << 3u)) & 0xFFu;
    uint paletteOffset = texturePaletteOffsets[texIdx];
    uint color = texturePalettes[paletteOffset + paletteIndex];
    return unpackUnorm4x8(color);
}
void main() {
    ivec2 texSize = textureSizes[texIndex];
    vec2 uv = (vec2(TexCoord.x, 1.0 - TexCoord.y)); // Invert V (aka Y), OpenGL convention vs import
    ivec2 texUV = ivec2(int(floor(uv.x * float(texSize.x))), int(floor(uv.y * float(texSize.y))));
    texUV.x = texUV.x % texSize.x; texUV.y = texUV.y % texSize.y;
    vec4 albedoColor = getTextureColor(texIndex,texUV,texSize.x);
    outUI = albedoColor * uiTint;
}

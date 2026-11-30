//
// RT64
//

#include <algorithm>
#include <cmath>

#include "rt64_gbi_rdp.h"

#include "../include/rt64_extended_gbi.h"

#include "rt64_f3d.h"

namespace RT64 {
    namespace GBI_RDP {
        void noOp(State *state, DisplayList **dl) {
            // Do nothing.
        }

        void setColorImage(State *state, DisplayList **dl) {
            const uint8_t fmt = (*dl)->p0(21, 3);
            const uint8_t siz = (*dl)->p0(19, 2);
            const uint16_t width = (*dl)->p0(0, 12) + 1;
            const uint32_t address = (*dl)->w1;
            state->rdp->setColorImage(fmt, siz, width, address);
        }

        void setDepthImage(State *state, DisplayList **dl) {
            const uint32_t address = (*dl)->w1;
            state->rdp->setDepthImage(address);
        }

        void setTextureImage(State *state, DisplayList **dl) {
            const uint8_t fmt = (*dl)->p0(21, 3);
            const uint8_t siz = (*dl)->p0(19, 2);
            const uint16_t width = (*dl)->p0(0, 12) + 1;
            const uint32_t address = (*dl)->w1;
            state->rdp->setTextureImage(fmt, siz, width, address);
        }

        void setCombine(State *state, DisplayList **dl) {
            const uint64_t combine = (static_cast<uint64_t>((*dl)->w1) << 32) | static_cast<uint64_t>((*dl)->w0);
            state->rdp->setCombine(combine);
        }

        void setTile(State *state, DisplayList **dl) {
            const uint8_t tile = (*dl)->p1(24, 3);
            const uint8_t fmt = (*dl)->p0(21, 3);
            const uint8_t siz = (*dl)->p0(19, 2);
            const uint16_t line = (*dl)->p0(9, 9);
            const uint16_t tmem = (*dl)->p0(0, 9);
            const uint8_t palette = (*dl)->p1(20, 4);
            const uint8_t cmt = (*dl)->p1(18, 2);
            const uint8_t cms = (*dl)->p1(8, 2);
            const uint8_t maskt = (*dl)->p1(14, 4);
            const uint8_t masks = (*dl)->p1(4, 4);
            const uint8_t shiftt = (*dl)->p1(10, 4);
            const uint8_t shifts = (*dl)->p1(0, 4);
            state->rdp->setTile(tile, fmt, siz, line, tmem, palette, cmt, cms, maskt, masks, shiftt, shifts);
        }

        void setTileSize(State *state, DisplayList **dl) {
            const uint8_t tile = (*dl)->p1(24, 3);
            const uint16_t uls = (*dl)->p0(12, 12);
            const uint16_t ult = (*dl)->p0(0, 12);
            const uint16_t lrs = (*dl)->p1(12, 12);
            const uint16_t lrt = (*dl)->p1(0, 12);
            state->rdp->setTileSize(tile, uls, ult, lrs, lrt);
        }

        void loadTile(State *state, DisplayList **dl) {
            const uint8_t tile = (*dl)->p1(24, 3);
            const uint16_t uls = (*dl)->p0(12, 12);
            const uint16_t ult = (*dl)->p0(0, 12);
            const uint16_t lrs = (*dl)->p1(12, 12);
            const uint16_t lrt = (*dl)->p1(0, 12);
            state->rdp->loadTile(tile, uls, ult, lrs, lrt);
        }

        void loadBlock(State *state, DisplayList **dl) {
            const uint8_t tile = (*dl)->p1(24, 3);
            const uint16_t uls = (*dl)->p0(12, 12);
            const uint16_t ult = (*dl)->p0(0, 12);
            const uint16_t lrs = (*dl)->p1(12, 12);
            const uint16_t dxt = (*dl)->p1(0, 12);
            state->rdp->loadBlock(tile, uls, ult, lrs, dxt);
        }

        void loadTLUT(State *state, DisplayList **dl) {
            const uint8_t tile = (*dl)->p1(24, 3);
            const uint16_t uls = (*dl)->p0(12, 12);
            const uint16_t ult = (*dl)->p0(0, 12);
            const uint16_t lrs = (*dl)->p1(12, 12);
            const uint16_t lrt = (*dl)->p1(0, 12);
            state->rdp->loadTLUT(tile, uls, ult, lrs, lrt);
        }

        void setEnvColor(State *state, DisplayList **dl) {
            const uint32_t color = (*dl)->w1;
            state->rdp->setEnvColor(color);
        }

        void setPrimColor(State *state, DisplayList **dl) {
            // While the manual states that lodMin has 8 bits of precision, the RDP only uses 5 of them.
            const uint8_t lodFrac = (*dl)->p0(0, 8);
            const uint8_t lodMin = (*dl)->p0(8, 5); 
            const uint32_t color = (*dl)->w1;
            state->rdp->setPrimColor(lodFrac, lodMin, color);
        }

        void setBlendColor(State *state, DisplayList **dl) {
            const uint32_t color = (*dl)->w1;
            state->rdp->setBlendColor(color);
        }

        void setFogColor(State *state, DisplayList **dl) {
            const uint32_t color = (*dl)->w1;
            state->rdp->setFogColor(color);
        }

        void setFillColor(State *state, DisplayList **dl) {
            const uint32_t color = (*dl)->w1;
            state->rdp->setFillColor(color);
        }

        void setOtherMode(State *state, DisplayList **dl) {
            const uint32_t high = (*dl)->p0(0, 24);
            const uint32_t low = (*dl)->w1;
            state->rdp->setOtherMode(high, low);
        }

        void setPrimDepth(State *state, DisplayList **dl) {
            const uint16_t z = (*dl)->p1(16, 16);
            const uint16_t dz = (*dl)->p1(0, 16);
            state->rdp->setPrimDepth(z, dz);
        }
        
        void setScissor(State *state, DisplayList **dl) {
            const uint8_t mode = (*dl)->p1(24, 2);
            const int32_t ulx = (*dl)->p0(12, 12);
            const int32_t uly = (*dl)->p0(0, 12);
            const int32_t lrx = (*dl)->p1(12, 12);
            const int32_t lry = (*dl)->p1(0, 12);
            state->rdp->setScissor(mode, ulx, uly, lrx, lry);
        }

        void setConvert(State *state, DisplayList **dl) {
            const int32_t k0 = (*dl)->p0(13, 9);
            const int32_t k1 = (*dl)->p0(4, 9);
            const int32_t k2 = ((*dl)->p0(0, 4) << 5) | (*dl)->p1(27, 5);
            const int32_t k3 = (*dl)->p1(18, 9);
            const int32_t k4 = (*dl)->p1(9, 9);
            const int32_t k5 = (*dl)->p1(0, 9);
            state->rdp->setConvert(k0, k1, k2, k3, k4, k5);
        }

        void setKeyR(State *state, DisplayList **dl) {
            const uint32_t cR = (*dl)->p1(8, 8);
            const uint32_t sR = (*dl)->p1(0, 8);
            const uint32_t wR = (*dl)->p1(16, 12);
            state->rdp->setKeyR(cR, sR, wR);
        }

        void setKeyGB(State *state, DisplayList **dl) {
            const uint32_t cG = (*dl)->p1(24, 8);
            const uint32_t sG = (*dl)->p1(16, 8);
            const uint32_t wG = (*dl)->p0(12, 12);
            const uint32_t cB = (*dl)->p1(8, 8);
            const uint32_t sB = (*dl)->p1(0, 8);
            const uint32_t wB = (*dl)->p0(0, 12);
            state->rdp->setKeyGB(cG, sG, wG, cB, sB, wB);
        }

        void texrect(State *state, DisplayList **dl) {
            const int32_t ulx = (*dl)->p1(12, 12);
            const int32_t uly = (*dl)->p1(0, 12);
            const int32_t lrx = (*dl)->p0(12, 12);
            const int32_t lry = (*dl)->p0(0, 12);
            const uint8_t tile = (*dl)->p1(24, 3);
            *dl = *dl + 1;

            const int16_t uls = (*dl)->p1(16, 16);
            const int16_t ult = (*dl)->p1(0, 16);
            *dl = *dl + 1;
            
            const int16_t dsdx = (*dl)->p1(16, 16);
            const int16_t dtdy = (*dl)->p1(0, 16);
            state->rdp->drawTexRect(ulx, uly, lrx, lry, tile, uls, ult, dsdx, dtdy, false);
        }
        
        void texrectFlip(State *state, DisplayList **dl) {
            const int32_t ulx = (*dl)->p1(12, 12);
            const int32_t uly = (*dl)->p1(0, 12);
            const int32_t lrx = (*dl)->p0(12, 12);
            const int32_t lry = (*dl)->p0(0, 12);
            const uint8_t tile = (*dl)->p1(24, 3);
            *dl = *dl + 1;

            const int16_t uls = (*dl)->p1(16, 16);
            const int16_t ult = (*dl)->p1(0, 16);
            *dl = *dl + 1;

            const int16_t dsdx = (*dl)->p1(16, 16);
            const int16_t dtdy = (*dl)->p1(0, 16);
            
            state->rdp->drawTexRect(ulx, uly, lrx, lry, tile, uls, ult, dsdx, dtdy, true);
        }

        // TODO replace the normal rect commands with these and pass a temporary RDP buffer when rdphalf_2 is run in the RSP
        void texrectLLE(State* state, DisplayList** dl) {
            const int32_t ulx = (*dl)[0].p1(12, 12);
            const int32_t uly = (*dl)[0].p1(0, 12);
            const int32_t lrx = (*dl)[0].p0(12, 12);
            const int32_t lry = (*dl)[0].p0(0, 12);
            const uint8_t tile = (*dl)[0].p1(24, 3);

            const int16_t uls = (*dl)[1].p0(16, 16);
            const int16_t ult = (*dl)[1].p0(0, 16);
            const int16_t dsdx = (*dl)[1].p1(16, 16);
            const int16_t dtdy = (*dl)[1].p1(0, 16);
            state->rdp->drawTexRect(ulx, uly, lrx, lry, tile, uls, ult, dsdx, dtdy, false);
        }

        void texrectFlipLLE(State* state, DisplayList** dl) {
            const int32_t ulx = (*dl)[0].p1(12, 12);
            const int32_t uly = (*dl)[0].p1(0, 12);
            const int32_t lrx = (*dl)[0].p0(12, 12);
            const int32_t lry = (*dl)[0].p0(0, 12);
            const uint8_t tile = (*dl)[0].p1(24, 3);

            const int16_t uls = (*dl)[1].p0(16, 16);
            const int16_t ult = (*dl)[1].p0(0, 16);
            const int16_t dsdx = (*dl)[1].p1(16, 16);
            const int16_t dtdy = (*dl)[1].p1(0, 16);
            state->rdp->drawTexRect(ulx, uly, lrx, lry, tile, uls, ult, dsdx, dtdy, true);
        }

        void fillRect(State *state, DisplayList **dl) {
            const int32_t ulx = (*dl)->p1(12, 12);
            const int32_t uly = (*dl)->p1(0, 12);
            const int32_t lrx = (*dl)->p0(12, 12);
            const int32_t lry = (*dl)->p0(0, 12);
            state->rdp->fillRect(ulx, uly, lrx, lry);
        }

        void loadSync(State *state, DisplayList **dl) {
            // Do nothing.
        }

        void pipeSync(State *state, DisplayList **dl) {
            // Do nothing.
        }

        void tileSync(State *state, DisplayList **dl) {
            // Do nothing.
        }

        void fullSync(State *state, DisplayList **dl) {
            RT64_LOG_PRINTF("GBI_RDP::fullSync()");
            state->fullSync();
            state->dpInterrupt();
        }

        void getTrianglePointers(DisplayList *triangleData, size_t arrayLength, DisplayList *&trianglesEnd, std::vector<const DisplayList *> &triPointers, bool &overrun) {
            DisplayList *curCommand = triangleData;
            const DisplayList *endCommand = triangleData + arrayLength;
            triPointers.clear();
            overrun = false;

            // Check commands until we hit the end of the buffer or until we hit a command that isn't a triangle.
            while (curCommand < endCommand) {
                uint32_t commandId = (curCommand->w0 >> 24) & 0x3F;

                // Stop counting if this isn't a triangle command.
                if (commandId < (uint32_t)RDPTriangle::Base || commandId >(uint32_t)RDPTriangle::MaxValue) {
                    break;
                }

                // Determine the triangle type.
                bool shaded = (commandId & (uint32_t)RDPTriangle::Shaded) != 0;
                bool textured = (commandId & (uint32_t)RDPTriangle::Textured) != 0;
                bool hasDepth = (commandId & (uint32_t)RDPTriangle::Depth) != 0;

                // Determine the length of this triangle command.
                size_t commandLength = triangleBaseWords;

                if (shaded) {
                    commandLength += triangleShadeWords;
                }

                if (textured) {
                    commandLength += triangleTexWords;
                }

                if (hasDepth) {
                    commandLength += triangleDepthWords;
                }

                // Check if this triangle runs past the end of the buffer.
                if (curCommand + commandLength > endCommand) {
                    overrun = true;
                    break;
                }

                // Advance the command pointer by the length of this command.
                triPointers.push_back(curCommand);
                curCommand += commandLength;

                // TODO do more than 1 triangle
                break;
            }

            trianglesEnd = curCommand;
        }

        template <typename T>
        void setMinSize(std::vector<T>& vec, size_t min_size) {
            if (vec.size() < min_size) {
                vec.resize(min_size + min_size / 2);
            }
        }

        static float triangleY(uint32_t bits) {
            const int y = bits & 0x3FFF;
            return (y - ((y & 0x2000) ? 0x4000 : 0)) * 0.25f;
        }

        static float triangleFixed(uint32_t bits) {
            return static_cast<int32_t>(bits) * (1.0f / 65536.0f);
        }

        // RGBA and STW pairs store the top and bottom halves in different words.
        static hlslpp::float4 triangleCoefficients(const DisplayList *data, size_t index) {
            const auto &hi = data[index];
            const auto &lo = data[index + 2];
            return { triangleFixed((hi.w0 & 0xFFFF0000) | (lo.w0 >> 16)),
                triangleFixed((hi.w0 << 16) | (lo.w0 & 0xFFFF)),
                triangleFixed((hi.w1 & 0xFFFF0000) | (lo.w1 >> 16)),
                triangleFixed((hi.w1 << 16) | (lo.w1 & 0xFFFF)) };
        }

        DisplayList* decodeTriangles(State* state, DisplayList* triangleData, size_t array_length) {
            DisplayList *trianglesEnd;
            bool overrun;
            auto &triangles = state->rdp->triPointerBuffer;
            getTrianglePointers(triangleData, array_length, trianglesEnd, triangles, overrun);
            const bool texturePerspective = (state->rdp->otherMode.textPersp() == G_TP_PERSP);
            auto &pos = state->rdp->triPosWorkBuffer;
            auto &colors = state->rdp->triColWorkBuffer;
            auto &texcoords = state->rdp->triTcWorkBuffer;

            // Each minor edge can cover a trapezoid rather than a triangle.
            constexpr size_t MaxVertices = 12;
            setMinSize(pos, MaxVertices);
            setMinSize(colors, MaxVertices);
            setMinSize(texcoords, MaxVertices);

            for (const DisplayList *data : triangles) {
                const uint32_t commandId = (data[0].w0 >> 24) & 0x3F;
                const uint8_t tile = (data[0].w0 >> 16) & 7;
                const uint8_t level = (data[0].w0 >> 19) & 7;
                const bool shaded = (commandId & (uint32_t)RDPTriangle::Shaded) != 0;
                const bool textured = (commandId & (uint32_t)RDPTriangle::Textured) != 0;
                const bool hasDepth = (commandId & (uint32_t)RDPTriangle::Depth) != 0;
                const float top = triangleY(data[0].w1);
                const float middle = triangleY(data[0].w1 >> 16);
                const float bottom = triangleY(data[0].w0);
                const float start = std::floor(top);
                const float majorX = triangleFixed(data[2].w0);
                const float majorSlope = triangleFixed(data[2].w1);
                const float upperX = triangleFixed(data[3].w0);
                const float upperSlope = triangleFixed(data[3].w1);
                const float lowerX = triangleFixed(data[1].w0);
                const float lowerSlope = triangleFixed(data[1].w1);
                const auto majorAt = [&](float y) { return majorX + majorSlope * (y - start); };

                data += triangleBaseWords;
                hlslpp::float4 color(0.0f), colorDx(0.0f), colorDe(0.0f);
                if (shaded) {
                    color = triangleCoefficients(data, 0);
                    colorDx = triangleCoefficients(data, 1);
                    colorDe = triangleCoefficients(data, 4);
                    data += triangleShadeWords;
                }

                hlslpp::float4 stw(0.0f), stwDx(0.0f), stwDe(0.0f);
                if (textured) {
                    stw = triangleCoefficients(data, 0);
                    stwDx = triangleCoefficients(data, 1);
                    stwDe = triangleCoefficients(data, 4);
                    data += triangleTexWords;
                }

                float z = 0.0f, zDx = 0.0f, zDe = 0.0f;
                if (hasDepth) {
                    z = triangleFixed(data[0].w0) * (1.0f / 32768.0f);
                    zDx = triangleFixed(data[0].w1) * (1.0f / 32768.0f);
                    zDe = triangleFixed(data[1].w0) * (1.0f / 32768.0f);
                }

                size_t vertexCount = 0;
                const auto append = [&](float x, float y) {
                    const float dx = x - majorAt(y);
                    const float dy = y - start;
                    const auto rgba = (color + colorDe * dy + colorDx * dx) * (1.0f / 255.0f);
                    const auto tex = stw + stwDe * dy + stwDx * dx;
                    const float w = tex[2];
                    const bool perspective = textured && texturePerspective;
                    const float tcScale = perspective ? (1024.0f / w) : (1024.0f / 16384.0f);
                    pos[vertexCount] = { x, y, z + zDe * dy + zDx * dx, perspective ? (65536000.0f / w) : 1.0f };
                    colors[vertexCount] = rgba;
                    texcoords[vertexCount] = { tex[0] * tcScale, tex[1] * tcScale };
                    vertexCount++;
                };
                const auto band = [&](float y0, float y1, float x0, float x1) {
                    if (y0 >= y1) {
                        return;
                    }
                    const float h0 = majorAt(y0);
                    const float h1 = majorAt(y1);
                    if (h0 != x0) {
                        append(h0, y0);
                        append(h1, y1);
                        append(x0, y0);
                    }
                    if (h1 != x1) {
                        append(x0, y0);
                        append(h1, y1);
                        append(x1, y1);
                    }
                };

                // YH and YL bound coverage. YM selects which minor edge is
                // active and can be outside that interval (e.g. clipped skies).
                const float upperEnd = std::min(middle, bottom);
                const float lowerStart = std::max(middle, top);
                band(top, upperEnd, upperX + upperSlope * (top - start), upperX + upperSlope * (upperEnd - start));
                band(lowerStart, bottom, lowerX + lowerSlope * (lowerStart - middle), lowerX + lowerSlope * (bottom - middle));

                if (vertexCount) {
                    state->rdp->drawTris(uint32_t(vertexCount / 3), &pos[0][0], &texcoords[0][0], &colors[0][0], tile, level);
                }
            }
            return trianglesEnd;
        }

        void tri(State* state, DisplayList** dl) {
            // TODO pass the real length through
            *dl = decodeTriangles(state, *dl, 0x100);
        }

        void setup(GBI *gbi, bool isHLE) {
            // Mask the commands to 6 bits for LLE usage.
            unsigned int commandMask = isHLE ? 0xFF : 0x3F;
            gbi->map[G_NOOP & commandMask] = &noOp;
            gbi->map[G_SETCIMG & commandMask] = &setColorImage;
            gbi->map[G_SETZIMG & commandMask] = &setDepthImage;
            gbi->map[G_SETTIMG & commandMask] = &setTextureImage;
            gbi->map[G_SETCOMBINE & commandMask] = &setCombine;
            gbi->map[G_SETTILE & commandMask] = &setTile;
            gbi->map[G_SETTILESIZE & commandMask] = &setTileSize;
            gbi->map[G_LOADTILE & commandMask] = &loadTile;
            gbi->map[G_LOADBLOCK & commandMask] = &loadBlock;
            gbi->map[G_LOADTLUT & commandMask] = &loadTLUT;
            gbi->map[G_SETENVCOLOR & commandMask] = &setEnvColor;
            gbi->map[G_SETPRIMCOLOR & commandMask] = &setPrimColor;
            gbi->map[G_SETBLENDCOLOR & commandMask] = &setBlendColor;
            gbi->map[G_SETFOGCOLOR & commandMask] = &setFogColor;
            gbi->map[G_SETFILLCOLOR & commandMask] = &setFillColor;
            gbi->map[G_RDPSETOTHERMODE & commandMask] = &setOtherMode;
            gbi->map[G_SETPRIMDEPTH & commandMask] = &setPrimDepth;
            gbi->map[G_SETSCISSOR & commandMask] = &setScissor;
            gbi->map[G_SETCONVERT & commandMask] = &setConvert;
            gbi->map[G_SETKEYR & commandMask] = &setKeyR;
            gbi->map[G_SETKEYGB & commandMask] = &setKeyGB;
            gbi->map[G_TEXRECT & commandMask] = isHLE ? &texrect : &texrectLLE;
            gbi->map[G_TEXRECTFLIP & commandMask] = isHLE ? &texrectFlip : &texrectFlipLLE;
            gbi->map[G_FILLRECT & commandMask] = &fillRect;
            gbi->map[G_RDPLOADSYNC & commandMask] = &loadSync;
            gbi->map[G_RDPPIPESYNC & commandMask] = &pipeSync;
            gbi->map[G_RDPTILESYNC & commandMask] = &tileSync;
            gbi->map[G_RDPFULLSYNC & commandMask] = &fullSync;

            // Map the triangle commands in the LLE gbi.
            if (!isHLE) {
                // Register all 8 RDP tri command IDs to the generic tri handler.
                for (unsigned int commandId = G_RDPTRI_BASE; commandId < G_RDPTRI_BASE + 8; commandId++) {
                    gbi->map[commandId] = &tri;
                }
            }
        }
    }
};

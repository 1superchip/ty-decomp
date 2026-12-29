#ifndef HUD_H
#define HUD_H

#include "common/Material.h"
#include "common/Blitter.h"

struct HudImage {
    Blitter_Image img;
    Material* pMaterial;

    void Init(
        Material* pMat, 
        float startX, float startY, 
        float endX, float endY,
        float uv0, float uv1, float uv2, float uv3
    ) {
        pMaterial = pMat;
        img.startX = startX;
        img.startY = startY;
        img.endX = endX;
        img.endY = endY;
        img.uv0 = uv0;
        img.uv1 = uv1;
        img.uv2 = uv2;
        img.uv3 = uv3;
        img.z = 0.0f;
        img.color.Set(1.0f, 1.0f, 1.0f, 1.0f);
        img.unk40[0] = 1.0f;
        img.unk40[1] = 1.0f;
        img.unk40[2] = 1.0f;
        img.unk40[3] = 1.0f;
    }

    void Init(Material* pMaterial, Vector* pPos, float size) {
        float scale = size * 0.5f;
        Init(
            pMaterial,
            pPos->x - scale, pPos->y - scale,
            pPos->x + scale, pPos->y + scale,
            0.0f, 0.0f, 1.0f, 1.0f
        );
    }

    void Draw(void) {
        pMaterial->Use();
        img.Draw(1);
    }
};

#endif // HUD_H

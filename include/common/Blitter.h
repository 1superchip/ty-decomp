#ifndef COMMON_BLITTER
#define COMMON_BLITTER

#include "types.h"
#include "common/Material.h"

void Blitter_InitModule(void);
void Blitter_DeinitModule(void);

// Most blitter structs are designed to draw multiple at once (see Blitter_TriStrip)
// An array should be created and then the Draw method should called from the first element of the array

/*
Reword this?
Blitter_Box describes a 3D box with an origin point, length of each xyz component, and color

Origin: (1, 0, 0)
Extent: (1, 1, 1)

Box's Minimum Vertex Position: (1, 0, 0)
Box's Maximum Vertex Position: (2, 1, 1)

Maximum = origin + extent

*/

struct Blitter_Box {
    Vector origin; // origin point (minimum)
    Vector extent; // extent vector (edge length)
    Vector color;
    Vector color1;
    
    void Draw(int count);
    void DrawNoMat(int count) {
        Material::UseNone(-1);
        Draw(count);
    }
};

struct Blitter_Line3D {
    Vector point; // vertex 0 position
    Vector point1; // vertex 1 position
    Vector color; // vertex 0 color
    Vector color1; // vertex 1 color
    
    void Draw(int count, float);
    void DrawNoMat(int count, float f1) {
        Material::UseNone(-1);
        Draw(count, f1);
    }
};

/// @brief 2D particle that always faces the camera
struct Blitter_Particle {
    Vector pos;
    Vector color;
    float scale;
    uint unk24;
    float angle; // Angle of which to rotate texture (rotates UVs). Is not used in DrawFrames
    float unk2C;
    
    void Draw(int count);
    void DrawFrames(int count, float arg1);
};

struct Blitter_Image {
    float startX; // X position of Corner 1
    float startY; // Y position of Corner 1

    float endX; // X position of Corner 2
    float endY; // Y position of Corner 2

    float z;

    float uv0;
    float uv1;
    float uv2;
    float uv3;

    Vector color;

    float unk40[4];
    
    void Draw(int count);
};

struct Blitter_UntexturedImage {
    Vector pos;
    float z;
    u8 color[4];
    float unk20;
    
    void Draw(int count);
};

struct Blitter_TriStrip {
    Vector pos;
    Vector color;
    Vector uv;
    
    void Draw(int, float);
    void DrawNoPerspective(int, float);
};

struct Blitter_TriFan {
    Vector pos;
    Vector color;
    Vector uv;
    
    void Draw2D(int, float);
};

// increments in 22.5 degrees (360 / 16). 16 parts
inline void CreateTriFan(Blitter_TriFan* pFan, float segment, float scale, Vector pos, float color) {
    float angle = ((3.0f * PI) / 2.0f) - (((2.0f * PI) * segment) / 16.0f);
    float cos = _table_cosf(angle);
    float sin = _table_sinf(angle);

    pFan->color.Set(color, color, color, color);
    pFan->pos.Set((cos * scale) + pos.x, (sin * scale) + pos.y, 0.0f, 1.0f);

    pFan->uv.x = 0.5f * (cos + 1.0f);
    pFan->uv.y = 0.5f * (sin + 1.0f);
}

inline void UpdateImagePos(Blitter_Image* pImage, Vector change) {
    pImage->startX += change.x;
    pImage->endX += change.x;
    pImage->startY += change.y;
    pImage->endY += change.y;
}

inline float GetImageXSize(Blitter_Image* pImage) {
    return pImage->endX - pImage->startX;
}

inline bool Blitter_Image_Update40(Blitter_Image* pImage, float delta) {
    float cap = Max<float>(0.0f, pImage->unk40[0] - delta);
    pImage->unk40[0] = pImage->unk40[1] = pImage->unk40[2] = pImage->unk40[3] = cap;
    return pImage->unk40[0] > 0.0f;
}

#endif // COMMON_BLITTER

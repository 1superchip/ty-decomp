#ifndef TYHEALTH_H
#define TYHEALTH_H

#include "ty/StructList.h"
#include "common/Blitter.h"
#include "common/Material.h"
#include "common/Vector.h"

enum TyHealthType {
    HEALTH_TYPE_0 = 0,
    HEALTH_TYPE_AIR = 1, // Air health for underwater
    HEALTH_TYPE_2 = 2,
};

enum HurtType {
    HURT_TYPE_0 = 0,
    HURT_TYPE_1 = 1,
    HURT_TYPE_2 = 2,
    HURT_TYPE_3 = 3,
    HURT_TYPE_4 = 4,
    HURT_TYPE_5 = 5,
    HURT_TYPE_DROWNING = 6 // Underwater air loss
};

struct HealthInfo {
    int unk0;
    int hpPerSymbol;
    int numSymbols;
    int totalHp;
    int healthGainSound;
    int healthLoseSound;
    int lowHealthSoundId; // Played when health is at 1 (almost empty) on a loop
    char* pMaterialName;
    Material* pMaterial;
};

struct TyHealth {
    TyHealthType mType;
    int unk4;
    // Bubbles created on health image when health is lost underwater
    StructList<Blitter_Image> bubbleList;
    Material* pMaterial;
    int activeLoseSound;
    bool bFadingIn;
    float alpha;

    void Init(TyHealthType);
    void Deinit(void);
    bool Hurt(HurtType);
    void Gain(int);
    void SetType(TyHealthType);
    void SetNumSymbols(int numSymbols);
    void DrawLooseFX(Vector);
    void DrawHudElement(Vector);
    void DoGainFX(void);
    void DoLoseFX(void);

    float GetHpPerSymbol(void) {
        return heathInfo[mType].hpPerSymbol;
    }

    int GetTotalHP(void) {
        return heathInfo[mType].totalHp;
    }

    void SetFullHealth(void) {
        Gain(heathInfo[mType].hpPerSymbol * heathInfo[mType].numSymbols);
    }

    static HealthInfo heathInfo[];
};

#endif // TYHEALTH_H

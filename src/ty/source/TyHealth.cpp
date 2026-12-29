#include "ty/TyHealth.h"
#include "ty/Hud.h"
#include "ty/soundbank.h"
#include "ty/Ty.h"

void Hud_ShowLives(void);

extern "C" int Sound_IsVoicePlaying(int);

static Blitter_TriFan meterFan[18];

HealthInfo TyHealth::heathInfo[] = {
    {
        2, 
        4, // 4 hp per symbol
        1, // 1 symbol
        4, 
        SFX_TyRegainHealth, 
        -1, 
        -1, 
        "paw_health", NULL
    },
    {
        2, 
        8, // 8 hp per symbol
        1, // 1 symbol
        8,
        SFX_TyAirMeterGain, 
        SFX_TyAirMeterLose, 
        SFX_TyAirMeterEmptyLP,
        "paw_air", NULL
    },
    {
        2, 
        4, // 4 hp per symbol
        1, // 1 symbol
        8, 
        -1, 
        -1, 
        -1, 
        "paw_health", NULL
    }
};

void TyHealth::Init(TyHealthType type) {
    pMaterial = Material::Create("fx_002a");

    bubbleList.Init(20);

    SetType(type);

    unk4 = 0;

    for (int i = 0; i < ARRAY_SIZE(heathInfo); i++) {
        heathInfo[i].pMaterial = Material::Create(heathInfo[i].pMaterialName);
    }

    activeLoseSound = -1;
    bFadingIn = false;
    alpha = 1.0f;
}

void TyHealth::Deinit(void) {
    bubbleList.Deinit();

    pMaterial->Destroy();

    for (int i = 0; i < ARRAY_SIZE(heathInfo); i++) {
        heathInfo[i].pMaterial->Destroy();
    }
}

bool TyHealth::Hurt(HurtType type) {
    unk4 = 15;

    if (ty.mFsm.GetState() == TY_AS_28 || ty.mFsm.GetState() == TY_AS_29) {
        SoundBank_Stop(&activeLoseSound);
    }

    if (type != HURT_TYPE_DROWNING && mType == HEALTH_TYPE_AIR) {
        heathInfo[mType].totalHp = Max<int>(heathInfo[mType].totalHp - 2, 0);
    } else {
        heathInfo[mType].totalHp = Max<int>(heathInfo[mType].totalHp - 1, 0);
    }

    DoLoseFX();

    Hud_ShowLives();

    VibrateJoystick(0.0f, 0.6f, 0.27f, 0, 4.0f);

    return heathInfo[mType].totalHp > 0;
}

/// @brief Restores health for the current type, capped at its maximum.
/// @param amount HP to add to the current total.
void TyHealth::Gain(int amount) {
    if (activeLoseSound > -1 && Sound_IsVoicePlaying(activeLoseSound)) {
        SoundBank_Stop(&activeLoseSound);
    }

    unk4 = 0;

    // totalHp is capped at (hpPerSymbol * numSymbols)
    heathInfo[mType].totalHp = Min<int>(
        heathInfo[mType].totalHp + amount, 
        heathInfo[mType].hpPerSymbol * heathInfo[mType].numSymbols
    );

    Hud_ShowLives();
}

void TyHealth::SetType(TyHealthType type) {
    mType = type;
    unk4 = 0;

    if (ty.mFsm.GetState() == TY_AS_28 || ty.mFsm.GetState() == TY_AS_29) {
        heathInfo[mType].totalHp = 0;
    } else {
        heathInfo[mType].totalHp = heathInfo[mType].numSymbols * heathInfo[mType].hpPerSymbol;
    }

    Hud_ShowLives();
}

void TyHealth::SetNumSymbols(int numSymbols) {
    for (int i = 0; i < ARRAY_SIZE(heathInfo); i++) {
        heathInfo[i].numSymbols = numSymbols;
    }

    SetType(mType);
}

void TyHealth::DrawLooseFX(Vector vec) {
    switch (mType) {
        case HEALTH_TYPE_0:
            break;
        case HEALTH_TYPE_AIR: {
            if (unk4 > 0 && !bubbleList.full()) {
                vec.x += RandomFR(&gb.mRandSeed, -10.0f, 10.0f);
                vec.y -= RandomFR(&gb.mRandSeed, -5.0f, 5.0f);

                float size = RandomFR(&gb.mRandSeed, 4.0f, 8.0f);

                Blitter_Image* pImage = bubbleList.GetNextEntry();
                pImage->uv0 = 0.0f;
                pImage->uv1 = 0.0f;
                pImage->uv2 = 1.0f;
                pImage->uv3 = 1.0f;

                pImage->startX = vec.x - size;
                pImage->endX = vec.x + size;
                pImage->startY = vec.y - size;
                pImage->endY = vec.y + size;

                pImage->unk40[0] = pImage->unk40[1] = pImage->unk40[2] = pImage->unk40[3] = 1.0f;

                pImage->z = 0.0f;

                pImage->color.Set(1.0f, 1.0f, 1.0f, 1.0f);
            }

            Blitter_Image* pImage = bubbleList.GetCurrEntry();
            while (pImage) {
                Vector move = {
                    0.0f,
                    GetImageXSize(pImage) * -0.4f,
                    0.0f,
                    1.0f
                };
                move.x = _table_cosf((4.0f * PI) * pImage->unk40[0]) * 1.0f;

                UpdateImagePos(pImage, move);

                if (!Blitter_Image_Update40(pImage, 0.01f)) {
                    bubbleList.Destroy(pImage);
                }

                pImage = bubbleList.GetNextEntryWithEntry(pImage);
            }

            if (!bubbleList.empty()) {
                pMaterial->Use();
                bubbleList.GetCurrEntry()->Draw(bubbleList.size());
            }

            break;
        }
        case HEALTH_TYPE_2:
            break;
    }
}

void TyHealth::DrawHudElement(Vector vec) {
    if (ty.GetMedium() != TY_MEDIUM_3 || ty.mFsm.GetState() == TY_AS_28 || ty.mFsm.GetState() == TY_AS_29) {
        SoundBank_Stop(&activeLoseSound);
    }

    float xyOffset = 30.0f; // can be const and used for 30.0f throughout the function
    vec.x += 30.0f;
    vec.y += 30.0f;
    vec.z = 0.0f;
    vec.w = 1.0f;
    
    int hp = heathInfo[mType].totalHp;

    int i;

    // Draw full health elements as images
    // Does not handle if it is the only element
    // (No need to draw as individual triangles)
    while (hp > heathInfo[mType].hpPerSymbol) {
        HudImage image;
        image.Init(heathInfo[mType].pMaterial, &vec, 60.0f);

        image.img.unk40[0] = 0.1f;
        image.img.unk40[1] = 0.1f;
        image.img.unk40[2] = 0.1f;
        image.img.unk40[3] = 0.1f;

        image.img.color.Set(1.0f, 1.0f, 1.0f, 0.6f);

        image.Draw();

        hp -= heathInfo[mType].hpPerSymbol;
        vec.x += 15.0f;
    }

    int r29 = (hp * 16) / heathInfo[mType].hpPerSymbol;

    heathInfo[mType].pMaterial->Use();

    meterFan[0].pos = vec;
    meterFan[0].uv.x = 0.5f;
    meterFan[0].uv.y = 0.5f;
    meterFan[0].color.Set(1.0f, 1.0f, 1.0f, 1.0f);

    if (mType == HEALTH_TYPE_AIR && heathInfo[mType].totalHp == 1) {
        // If air meter and hp left is 1, fade health meter in and out
        meterFan[0].color.Set(1.0f, 1.0f, 1.0f, alpha);

        if (bFadingIn) {
            alpha += (1.0f / (0.25f * gDisplay.fps));
        } else {
            alpha -= (1.0f / (0.25f * gDisplay.fps));
        }

        if (alpha >= 1.0f) {
            bFadingIn = false;
        } else if (alpha <= 0.0f) {
            bFadingIn = true;
        }
    }

    for (i = 0; i <= r29; i++) {
        CreateTriFan(&meterFan[i + 1], i, 30.0f, vec, 1.0f);
    }

    if (r29 < 16 && unk4 > 0) {
        int num = 16 / heathInfo[mType].hpPerSymbol;
        float local_90 = num * (unk4 / 15.0f);
        num = local_90;
        local_90 -= (int)local_90;
        for (i = 1; i <= num; i++) {
            CreateTriFan(&meterFan[r29 + i + 1], r29 + i, 30.0f, vec, 1.0f);
        }

        r29 += num;

        CreateTriFan(&meterFan[r29 + 1], r29 + local_90, 30.0f, vec, 1.0f);
    }

    if (r29 > 0) {
        meterFan[0].Draw2D(r29 + 2, 1.0f);
        meterFan[r29].pos = vec;
        meterFan[r29].uv.x = 0.5f;
        meterFan[r29].uv.y = 0.5f;
        meterFan[r29].color.Set(0.5f, 0.5f, 0.5f, 0.5f);
        meterFan[r29 + 1].color.Set(0.5f, 0.5f, 0.5f, 0.5f);

        for (i = r29 + 1; i <= 16; i++) {
            CreateTriFan(&meterFan[i + 1], i, 30.0f, vec, 0.5f);
        }

        if (16 - r29 > 0) {
            meterFan[r29].Draw2D(16 - r29 + 2, 1.0f);
        }
    }

    // increments in 22.5 degrees (360 / 16). 16 parts
    float angle = ((3.0f * PI) / 2.0f) - ((2.0f * PI) * r29) / 16.0f;
    Vector fxPt = {
        _table_cosf(angle) * 30.0f * 0.5f,
        _table_sinf(angle) * 30.0f * 0.5f,
        0.0f,
        1.0f
    };
    fxPt.Add(&vec);

    DrawLooseFX(fxPt);

    // Underflow. Only affects visuals.
    unk4--;
}

void TyHealth::DoLoseFX(void) {
    if (heathInfo[mType].lowHealthSoundId >= 0 && heathInfo[mType].totalHp == 1) {
        if (activeLoseSound == -1) {
            activeLoseSound = SoundBank_Play(heathInfo[mType].lowHealthSoundId, NULL, 0);
        }
    } else if (heathInfo[mType].healthLoseSound >= 0 && heathInfo[mType].totalHp > 0) {
        SoundBank_Play(heathInfo[mType].healthLoseSound, NULL, 0);
    }
}

// Stripped
void TyHealth::DoGainFX(void) {
    SoundBank_Stop(&activeLoseSound);
    if (heathInfo[mType].healthGainSound >= 0) {
        SoundBank_Play(heathInfo[mType].healthGainSound, NULL, 0);
    }
}

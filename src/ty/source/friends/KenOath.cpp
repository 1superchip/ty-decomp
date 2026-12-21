#include "ty/friends/KenOath.h"
#include "ty/GameObjectManager.h"

static MKAnim* kenOathAnims[6];

static FriendDescriptor kenOathDesc;

static ModuleInfo<KenOath> kenOathModule;

static StateMachine<KenOath>::State kenOathStates[KO_COUNT] = {
    {
        NULL,
        NULL,
        NULL
    },
    {
        &KenOath::IdleInit,
        NULL,
        &KenOath::Idle
    }
};

void KenOath_LoadResources(KromeIni* pIni) {
    kenOathDesc.Init(
        &kenOathModule,
        "act_76_kenoath",
        "Ken",
        GOID_Friend,
        1
    );

    kenOathDesc.Load(pIni);

    kenOathDesc.boomerangHitSound = SFX_KenOathHit;

    objectManager.AddDescriptor(&kenOathDesc);

    kenOathAnims[0] = kenOathDesc.mAnimScript.GetAnim("idle01");
    kenOathAnims[1] = kenOathDesc.mAnimScript.GetAnim("idle02");
    kenOathAnims[2] = kenOathDesc.mAnimScript.GetAnim("idle03");
    kenOathAnims[3] = kenOathDesc.mAnimScript.GetAnim("idle04");
    kenOathAnims[4] = kenOathDesc.mAnimScript.GetAnim("idle05");
    kenOathAnims[5] = kenOathDesc.mAnimScript.GetAnim("idle06");
}

void KenOath::Init(GameObjDesc* pDesc) {
    Friend::Init(pDesc);

    unkActorIdx = ACTOR_KENOATH_ID;

    int nObj;

    if (pModel->SubObjectExists("A_binoculars", &nObj)) {
        pModel->EnableSubObject(nObj, false);
    }
}

void KenOath::Reset(void) {
    Friend::Reset();

    mStateManager.Init((StateMachine<Friend>::State*)kenOathStates, KO_IDLE);
    mStateManager.Update(this, false);
}

void KenOath::Message(MKMessage* pMsg) {
    Friend::Message(pMsg);
}

void KenOath::IdleInit(void) {
    mAnimScript.SetAnim(kenOathAnims[0]);
    mNextIdleAnimTimer = (4.0f * gDisplay.fps) + (RandomI(&gb.mRandSeed) % (int)(gDisplay.fps * 2.0f));
}

void KenOath::Idle(void) {
    mNextIdleAnimTimer--;

    if (mAnimScript.Condition()) {
        mAnimScript.SetAnim(kenOathAnims[0]);
    } else if (mNextIdleAnimTimer <= 0) {
        // Select random animation from anims[1-5]
        mAnimScript.TweenAnim(
            kenOathAnims[(RandomI(&gb.mRandSeed) % (ARRAY_SIZE(kenOathAnims) - 1)) + 1],
            5
        );

        mNextIdleAnimTimer = (4.0f * gDisplay.fps) + (RandomI(&gb.mRandSeed) % (int)(gDisplay.fps * 2.0f));
    }
}

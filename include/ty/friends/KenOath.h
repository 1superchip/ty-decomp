#ifndef KENOATH_H
#define KENOATH_H

#include "ty/friends/friend.h"

void KenOath_LoadResources(KromeIni* pIni);

enum KenOathState {
    KO_IDLE = 1,
    KO_COUNT = 2
};

struct KenOath : Friend {
    void Init(GameObjDesc* pDesc);
    void Reset(void);
    void Message(MKMessage* pMsg);
    void IdleInit(void);
    void Idle(void);

    // Time until next idle animation
    int mNextIdleAnimTimer;
};

#endif // KENOATH_H

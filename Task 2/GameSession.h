#ifndef GAME_SESSION_H
#define GAME_SESSION_H

#include "IWaveGenerator.h"
#include "ICombatSystem.h"
#include "IScoreReward.h"
#include "BasicSystems.h"

class GameSession {
public:
    GameSession(IWaveGenerator* waveGen, ICombatSystem* combat, IScoreReward* reward, UpgradeStation* shop);
    void StartGame();

private:
    void PlayWave(int waveNumber);

    IWaveGenerator* waveGen_;
    ICombatSystem* combatSystem_;
    IScoreReward* rewardSystem_;
    UpgradeStation* upgradeStation_;

    int playerScrap_;
    int playerPower_;
    int shipHull_;
    static const int MAX_WAVES = 3;
};

#endif
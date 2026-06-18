#include <iostream>
#include "GameSession.h"

GameSession::GameSession(IWaveGenerator* waveGen, ICombatSystem* combat, IScoreReward* reward, UpgradeStation* shop)
    : waveGen_(waveGen), combatSystem_(combat), rewardSystem_(reward), upgradeStation_(shop),
      playerScrap_(0), playerPower_(4), shipHull_(100) {}

void GameSession::StartGame() {
    std::cout << "=== SPACE WAVE SURVIVAL INITIATED ===\n\n";
    for (int i = 1; i <= MAX_WAVES; i++) {
        if (shipHull_ <= 0) {
            std::cout << "Critical damage! Ship destroyed. Game Over.\n";
            return;
        }
        PlayWave(i);
    }
    std::cout << "=== MISSION COMPLETE ===\n";
    std::cout << "Final Scrap Collected: " << playerScrap_ << "\n";
}

void GameSession::PlayWave(int waveNumber) {
    std::cout << "--- WAVE " << waveNumber << " ---\n";

    // 1. Radar Phase (Generate)
    int enemyCount = waveGen_->GenerateEnemies(waveNumber);
    std::cout << "[PHASE 1: RADAR] Incoming enemies: " << enemyCount << "\n";

    // 2. Combat Phase
    int enemiesDefeated = combatSystem_->ResolveCombat(playerPower_, enemyCount);
    std::cout << "[PHASE 2: COMBAT] Enemies defeated: " << enemiesDefeated << "\n";
    
    int enemiesSurvived = enemyCount - enemiesDefeated;
    if (enemiesSurvived > 0) {
        shipHull_ -= (enemiesSurvived * 10);
        std::cout << "          -> Hull breached! Hull integrity at: " << shipHull_ << "%\n";
    }

    // 3. Salvage Phase (Reward)
    int scrapEarned = rewardSystem_->CalculateScrap(enemiesDefeated, waveNumber);
    playerScrap_ += scrapEarned;
    std::cout << "[PHASE 3: SALVAGE] Scrap acquired: " << scrapEarned << "\n";

    // 4. Upgrade Phase (Shop)
    upgradeStation_->ShowUpgrades(playerScrap_, playerPower_);

    // 5. Advance
    std::cout << "\n";
}
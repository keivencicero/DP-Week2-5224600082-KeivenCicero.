#ifndef BASIC_SYSTEMS_H
#define BASIC_SYSTEMS_H

#include "IWaveGenerator.h"
#include "ICombatSystem.h"
#include "IScoreReward.h"
#include <iostream>

class LinearWaveGenerator : public IWaveGenerator {
public:
    int GenerateEnemies(int currentWave) override {
        return currentWave * 3; // Musuh bertambah 3 setiap wave
    }
};

class StandardCombat : public ICombatSystem {
public:
    int ResolveCombat(int playerPower, int enemyCount) override {
        // Jika power lebih besar dari musuh, kalahkan semua. Jika tidak, kalahkan sebagian.
        if (playerPower >= enemyCount) return enemyCount;
        return playerPower; 
    }
};

class ScrapReward : public IScoreReward {
public:
    int CalculateScrap(int enemiesDefeated, int waveBonus) override {
        return (enemiesDefeated * 10) + (waveBonus * 5); // 10 scrap per musuh + bonus
    }
};

class UpgradeStation {
public:
    void ShowUpgrades(int& playerScrap, int& playerPower) {
        int cost = 25;
        std::cout << ">> [SHOP] Weapon Upgrade available for " << cost << " Scrap.\n";
        if (playerScrap >= cost) {
            playerScrap -= cost;
            playerPower += 5;
            std::cout << ">> [SHOP] Upgraded! New Power: " << playerPower << " | Remaining Scrap: " << playerScrap << "\n";
        } else {
            std::cout << ">> [SHOP] Not enough scrap.\n";
        }
    }
};

#endif
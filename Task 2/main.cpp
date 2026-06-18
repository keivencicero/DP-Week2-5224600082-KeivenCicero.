#include "GameSession.h"
#include "BasicSystems.h"

int main() {
    // Instansiasi bagian mutable
    LinearWaveGenerator waveGen;
    StandardCombat combatSys;
    ScrapReward rewardSys;
    UpgradeStation shop;

    // Inject ke dalam invariant core
    GameSession session(&waveGen, &combatSys, &rewardSys, &shop);
    session.StartGame();

    return 0;
}
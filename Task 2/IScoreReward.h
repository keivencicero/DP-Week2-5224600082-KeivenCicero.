#ifndef ISCORE_REWARD_H
#define ISCORE_REWARD_H

class IScoreReward {
public:
    virtual ~IScoreReward() = default;
    // Menghitung uang (scrap) yang didapat
    virtual int CalculateScrap(int enemiesDefeated, int waveBonus) = 0;
};

#endif
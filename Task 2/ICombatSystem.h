#ifndef ICOMBAT_SYSTEM_H
#define ICOMBAT_SYSTEM_H

class ICombatSystem {
public:
    virtual ~ICombatSystem() = default;
    // Mengembalikan jumlah musuh yang berhasil dikalahkan
    virtual int ResolveCombat(int playerPower, int enemyCount) = 0; 
};

#endif
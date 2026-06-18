#ifndef IWAVE_GENERATOR_H
#define IWAVE_GENERATOR_H

class IWaveGenerator {
public:
    virtual ~IWaveGenerator() = default;
    // Menghasilkan jumlah musuh berdasarkan nomor wave
    virtual int GenerateEnemies(int currentWave) = 0; 
};

#endif
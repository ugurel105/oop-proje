// Yazar: Uye 1 (adinizi yazin)            Tarih: 18.12.2026
// maxScore uzerinden notlandirilan odev.
#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
    double maxScore;    // odevin en yuksek notu (orn. 10)

public:
    Homework(const string& name, double weight, double maxScore);

    double getMaxScore() const override;
    double contribution(double score) const override; // weight * score / maxScore
};

#endif

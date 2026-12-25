// Yazar: Uye 1 (adinizi yazin)            Tarih: 18.12.2026
// 100 uzerinden notlandirilan, istege bagli ek puani olan proje.
#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit;  // ek puan siniri (orn. 10)

public:
    Project(const string& name, double weight, double bonusLimit = 0.0);

    double getBonusLimit() const;
    double getMaxScore() const override;            // 100 + bonusLimit
    double contribution(double score) const override; // weight * score / 100
};

#endif

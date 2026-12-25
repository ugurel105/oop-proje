// Yazar: Uye 1 (adinizi yazin)            Tarih: 18.12.2026
// 100 uzerinden notlandirilan sinav.
#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore;    // dersi gecmek icin gereken en dusuk not (yoksa 0)

public:
    Exam(const string& name, double weight, double minScore = 0.0);

    double getMinScore() const;
    double getMaxScore() const override;            // 100
    double contribution(double score) const override; // weight * score / 100
    bool isPassing(double score) const override;    // score >= minScore
};

#endif

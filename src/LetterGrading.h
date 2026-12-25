// Yazar: Uye 1 (adinizi yazin)            Tarih: 18.12.2026
// AA..FF harf notu tablosu. passed false ise FF.
#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    string letterFor(double average, bool passed) const override;
};

#endif

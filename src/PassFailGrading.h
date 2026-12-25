// Yazar: Uye 1 (adinizi yazin)            Tarih: 18.12.2026
// Ortalama >= 60 ve passed true ise "YT", degilse "YZ".
#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    string letterFor(double average, bool passed) const override;
};

#endif

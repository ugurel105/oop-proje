// Yazar: Uye 1 (adinizi yazin)            Tarih: 18.12.2026
// Ortalamayi harf notuna ceviren kural (Strategy deseni).
#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>

using namespace std;

class GradingPolicy {
public:
    virtual ~GradingPolicy();

    // average: 2 ondaliga yuvarlanmis ortalama
    // passed : tum isPassing() kontrolleri basariliysa true
    virtual string letterFor(double average, bool passed) const = 0;
};

#endif

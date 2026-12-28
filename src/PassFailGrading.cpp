// Yazar: Üye 1 Uğur EL           Tarih: 28.12.2026
// PassFailGrading class'ının gerçeklemesi (YT / YZ).
// Strategy deseni: GradingPolicy'nin ikinci stratejisidir.

#include <cmath>
#include "PassFailGrading.h"

// Ortalama en az 60 ve passed true ise YT (yeterli), değilse YZ (yetersiz)
string PassFailGrading::letterFor(double average, bool passed) const {
    average = round(average * 100) / 100;

    if (passed && average >= 60) {
        return "YT";
    }
    return "YZ";
}

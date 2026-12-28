// Yazar: Üye 1 Uğur EL          Tarih: 28.12.2026
// LetterGrading class'ının gerçeklemesi (AA, BA, BB ... FF).
// Strategy deseni: GradingPolicy'nin bir stratejisidir.

#include <cmath>
#include "LetterGrading.h"

// Harf notu tablosu:
// AA: 90-100   BA: 85-89.99   BB: 80-84.99   CB: 75-79.99   CC: 70-74.99
// DC: 65-69.99 DD: 60-64.99   FD: 50-59.99   FF: 0-49.99
string LetterGrading::letterFor(double average, bool passed) const {
    // Bir değerlendirmenin normal koşulu sağlanmadıysa ortalama kaç olursa olsun FFdır
    if (!passed) {
        return "FF";
    }

    // Harf notu iki ondalığa yuvarlanmış ortalamaya göre verilir
    average = round(average * 100) / 100;

    if (average >= 90) return "AA";
    if (average >= 85) return "BA";
    if (average >= 80) return "BB";
    if (average >= 75) return "CB";
    if (average >= 70) return "CC";
    if (average >= 65) return "DC";
    if (average >= 60) return "DD";
    if (average >= 50) return "FD";
    return "FF";
}

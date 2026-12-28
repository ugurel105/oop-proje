// Yazar: Üye 1 Uğur EL           Tarih: 27.12.2026
// Homework class'ının gerçeklemesi. maxScore üzerinden notlandırılır.

#include "Homework.h"
#include "Exceptions.h"

Homework::Homework(const string& name, double weight, double maxScore)
    : Assessment(name, weight) {
    // maxScore 0 olursa contribution'da sıfıra bölme olur, o yüzden engelliyoruz
    if (maxScore <= 0) {
        throw InvalidScoreException("Odevin maxScore degeri 0'dan buyuk olmalidir.");
    }
    this->maxScore = maxScore;
}

double Homework::getMaxScore() const {
    return maxScore;
}

// Ortalamaya katkı = ağırlık * not / maxScore
// Örnek: ağırlık 20, not 8, maxScore 10 -> 20 * 8 / 10 = 16
double Homework::contribution(double score) const {
    return getWeight() * score / maxScore;
}

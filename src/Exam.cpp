// Yazar: Üye 1 Uğur EL         Tarih: 27.12.2026
// Exam (sınav) class'ının gerçeklemesi. 100 üzerinden notlandırılır.

#include "Exam.h"
#include "Exceptions.h"

// minScore varsayılan olarak 0'dır (alt sınır yok demek)
Exam::Exam(const string& name, double weight, double minScore)
    : Assessment(name, weight) {
    // alt sınır 0 ile 100 arasında olmalı
    if (minScore < 0 || minScore > 100) {
        throw InvalidScoreException("minScore 0 ile 100 arasinda olmalidir.");
    }
    this->minScore = minScore;
}

double Exam::getMinScore() const {
    return minScore;
}

// Sınav her zaman 100 üzerinden
double Exam::getMaxScore() const {
    return 100.0;
}

// Ortalamaya katkı = ağırlık * not / 100
// Örnek: ağırlık 30, not 70 -> 30 * 70 / 100 = 21
double Exam::contribution(double score) const {
    return getWeight() * score / 100.0;
}

// Sınavdan alınan not minScore'dan küçükse dersten kalınır
bool Exam::isPassing(double score) const {
    return score >= minScore;
}

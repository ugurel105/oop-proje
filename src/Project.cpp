// Yazar: Üye 1 Uğur EL           Tarih: 28.12.2026
// Project (proje) class'ının gerçeklemesi.
// 100 üzerinden notlandırılır, istenirse ek puan (bonus) verilebilir.

#include "Project.h"
#include "Exceptions.h"

Project::Project(const string& name, double weight, double bonusLimit)
    : Assessment(name, weight) {
    // ek puan sınırı negatif olamaz
    if (bonusLimit < 0) {
        throw InvalidScoreException("bonusLimit negatif olamaz.");
    }
    this->bonusLimit = bonusLimit;
}

double Project::getBonusLimit() const {
    return bonusLimit;
}

// Geçerli notlar 0 ile 100 + bonusLimit arasındadır
double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

// Katkı yine 100 üzerinden hesaplanır, bu yüzden bonus alan öğrencinin
// katkısı weight'ten büyük olabilir (ortalama zaten en fazla 100 alınır).
double Project::contribution(double score) const {
    return getWeight() * score / 100.0;
}

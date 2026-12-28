// Yazar: Üye 1 Uğur EL       Tarih: 27.12.2026
// Assessment (değerlendirme) abstract class'ının gerçeklemesi.
// Exam, Homework ve Project bu class'tan türetilir.

#include "Assessment.h"
#include "Exceptions.h"

// Constructor: ağırlık 0'dan büyük olmalı
Assessment::Assessment(const string& name, double weight) {
    if (weight <= 0) {
        // geçersiz ağırlıkta nesne hiç oluşturulmaz
        throw InvalidWeightException("Agirlik 0'dan buyuk olmalidir: " + name);
    }
    this->name = name;
    this->weight = weight;
}

// Abstract class olduğu için destructor virtual (header'da tanımlı), gövdesi boş
Assessment::~Assessment() {
}

const string& Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

// Notun 0 ile getMaxScore() arasında olup olmadığını kontrol eder.
// Not geçersizse exception fırlatır, bu sayede hiçbir veri değişmez.
void Assessment::validateScore(double score) const {
    if (score < 0 || score > getMaxScore()) {
        throw InvalidScoreException("Gecersiz not (" + to_string(score) +
                                    "), " + name + " icin gecerli aralik: 0 - " +
                                    to_string(getMaxScore()));
    }
}

// Varsayılan olarak koşul yoktur, her not geçer.
// Exam class'ı bunu override ederek minScore kontrolü yapar.
bool Assessment::isPassing(double score) const {
    (void)score;    // kullanılmayan parametre uyarısını önlemek için
    return true;
}

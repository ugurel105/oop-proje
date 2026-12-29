// Yazar: Mehmet Selim Yazici        Tarih: 29.12.2026
#include "Enrollment.h"
#include "Assessment.h"
#include <cmath>

// Yeni kayit: not yok, ortalama 0
Enrollment::Enrollment(Student* student) : student(student), average(0) {
}

Student* Enrollment::getStudent() const { return student; }

// Liste kisaysa buyutur (bos kalanlar 0), sonra notu yazar
void Enrollment::setScore(size_t index, double score) {
    if (index >= scores.size()) {
        scores.resize(index + 1, 0);
    }
    scores[index] = score;
}

const vector<double>& Enrollment::getScores() const { return scores; }

// Katkilari toplar, 100 ile sinirlar, 2 ondaliga yuvarlar
double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    double toplam = 0;
    for (size_t i = 0; i < assessments.size(); i++) {
        double puan = 0;
        if (i < scores.size()) { puan = scores[i]; }
        toplam += assessments[i]->contribution(puan);
    }
    if (toplam > 100) { toplam = 100; }
    average = round(toplam * 100) / 100;
    return average;
}

void Enrollment::setLetterGrade(const string& g) { letterGrade = g; }

double Enrollment::getAverage() const { return average; }

const string& Enrollment::getLetterGrade() const { return letterGrade; }

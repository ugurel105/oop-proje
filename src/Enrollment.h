    // Yazar: Uye 2 (adinizi yazin)            Tarih: 18.12.2026
// Bir ogrencinin bir derse kaydi. Course'un icinde vector<Enrollment> olarak tutulur.
#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

class Student;      // yalnizca pointer tutuluyor, ileri bildirim yeterli
class Assessment;

class Enrollment {
private:
    Student* student;               // kayitli ogrenci (sahibi Department)
    vector<double> scores;     // sirasi dersin degerlendirmeleriyle ayni
    double average;                 // kesinlestirilince hesaplanir
    string letterGrade;        // kesinlestirilince hesaplanir

public:
    explicit Enrollment(Student* student);

    Student* getStudent() const;

    // scores yeterince buyuk degilse buyutulur (bos kalanlar 0). Bir notu kaydeder.
    // (notun gecerliligini Course, Assessment::validateScore ile denetler)
    void setScore(size_t index, double score);
    const vector<double>& getScores() const;

    // contribution() toplami, 100'u gecerse 100; girilmeyen not 0 sayilir
    // (scores, assessments'tan kisaysa eksikler 0 kabul edilir).
    // Sonucu 2 ondaliga yuvarlar, average'a kaydeder ve dondurur.
    double calculateAverage(const vector<Assessment*>& assessments);

    void setLetterGrade(const string& g);
    double getAverage() const;
    const string& getLetterGrade() const;
};

#endif

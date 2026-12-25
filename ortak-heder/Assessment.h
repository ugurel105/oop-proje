// Yazar: Uye 1 (adinizi yazin)            Tarih: 18.12.2026
// Notlandirilan bilesenler icin abstract base class (Exam, Homework, Project).
#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

using namespace std;

class Assessment {
private:
    string name;   // orn. "Midterm"
    double weight;      // ortalamadaki yuzde, 0'dan buyuk olmali

public:
    // weight <= 0 ise InvalidWeightException firlatir
    Assessment(const string& name, double weight);
    virtual ~Assessment();

    const string& getName() const;
    double getWeight() const;

    virtual double getMaxScore() const = 0;

    // score 0 ile getMaxScore() arasinda degilse InvalidScoreException firlatir
    virtual void validateScore(double score) const;

    // notun ortalamaya kattigi puan
    virtual double contribution(double score) const = 0;

    // asgari kosulu saglar mi (varsayilan: true)
    virtual bool isPassing(double score) const;
};

#endif

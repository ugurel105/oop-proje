// Yazar: Uye 2 (adinizi yazin)            Tarih: 18.12.2026
// Donem icinde acilan bir ders.
//
// SAHIPLIK KURALLARI (ortak karar):
//  - assessments : Course sahiptir (composition), destructor'da delete eder.
//  - enrollments : vector<Enrollment> degerle tutulur, Course sahiptir.
//  - instructor  : sahibi Department (Course sadece isaret eder).
//  - policy      : sahibi main()/Department (birden fazla ders ayni politikayi
//                  paylasabilir), Course delete ETMEZ.
//
// KURAL: Bir kural bozulacaksa hicbir veri degismez, ilgili exception firlatilir.
// Once kontrol, sonra degisiklik.
#ifndef COURSE_H
#define COURSE_H

#include <cstddef>
#include <string>
#include <vector>

#include "CourseStatus.h"
#include "Enrollment.h"

using namespace std;

class Assessment;
class GradingPolicy;
class Instructor;
class Student;

class Course {
private:
    int courseID;
    string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;
    vector<Assessment*> assessments;
    vector<Enrollment> enrollments;
    GradingPolicy* policy;

    Enrollment* findEnrollment(int studentID);

public:
    Course(int courseID, const string& name, int credits,
           int capacity, Instructor* instructor);
    ~Course();

    // Course sahiplik tasidigi icin kopyalanamaz
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    // --- getter'lar ---
    int getID() const;
    const string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    GradingPolicy* getPolicy() const;
    const vector<Assessment*>& getAssessments() const;
    const vector<Enrollment>& getEnrollments() const;

    // --- Open iken ---
    // Open degilse InvalidStateException; null ise NotFoundException;
    // toplam agirlik 100'u asacaksa InvalidWeightException
    void addAssessment(Assessment* a);
    // Open degilse InvalidStateException
    void setPolicy(GradingPolicy* p);
    // Open degilse InvalidStateException, dolu ise CapacityExceededException,
    // zaten kayitli ise DuplicateEnrollmentException
    // (kredi siniri denetimi Department::enroll'da yapilir)
    void enroll(Student* s);
    // Open degilse InvalidStateException, kayitli degilse NotFoundException
    void drop(int studentID);

    // --- durum gecisleri ---
    // Open -> Grading. Toplam agirlik tam 100 degilse InvalidWeightException,
    // politika yoksa NotFoundException, Open degilse InvalidStateException
    void startGrading();
    // Grading iken calisir; degilse InvalidStateException.
    // Ogrenci yoksa NotFoundException, index/not gecersizse InvalidScoreException
    void enterScore(int studentID, size_t index, double score);
    // Grading -> Finalized. Ortalama ve harf notlarini hesaplar.
    void finalizeGrades();

    // --- ekran ---
    void printGradeList() const;
    void printProperties() const;
};

#endif

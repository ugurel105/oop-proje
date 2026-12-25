// Yazar: Uye 3 (adinizi yazin)            Tarih: 18.12.2026
// Kullanicilari ve dersleri tutar, aralarindaki islemleri yurutur.
//
// SAHIPLIK: users ve courses'a Department sahiptir (composition),
// destructor'da delete eder. Instructor/Student/Course nesneleri new ile
// olusturulup addUser/addCourse ile teslim edilir.
#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

using namespace std;

class User;
class Student;
class Instructor;
class Course;

class Department {
private:
    string name;
    vector<User*> users;
    vector<Course*> courses;

public:
    explicit Department(const string& name);
    ~Department();

    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    const string& getName() const;
    const vector<User*>& getUsers() const;
    const vector<Course*>& getCourses() const;

    // sahipligi Department'a devreder
    void addUser(User* u);
    void addCourse(Course* c);

    // Kullanici yoksa / sifre yanlissa AuthenticationException
    User* login(const string& user, const string& pass);
    // Ders yoksa NotFoundException
    Course* findCourse(int courseID);

    // Kural 2: toplam kredi maxCredits'i asacaksa CreditLimitExceededException,
    // sonra course->enroll(s) cagirir
    void enroll(Student* s, int courseID);
    // ogrencinin kayitli oldugu derslerin toplam kredisi
    int totalCredits(int studentID) const;
};

#endif

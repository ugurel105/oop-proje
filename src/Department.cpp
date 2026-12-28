// Yazar: Emirhan Peker            Tarih: 27.12.2026
// Bolum sinifi: kullanici/ders sahipligi, giris ve kredi kontrollu ders kaydi.

#include "Department.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Enrollment.h"
#include "Exceptions.h"
#include "Student.h"
#include "User.h"

Department::Department(const string& name)
    : name(name)
{
}

// Composition: users ve courses icindeki dinamik nesnelerin sahibi Department'tir
Department::~Department() {
    for (User* u : users) {
        delete u;
    }
    users.clear();

    for (Course* c : courses) {
        delete c;
    }
    courses.clear();
}

const string& Department::getName() const {
    return name;
}

const vector<User*>& Department::getUsers() const {
    return users;
}

const vector<Course*>& Department::getCourses() const {
    return courses;
}

void Department::addUser(User* u) {
    if (u == nullptr) {
        throw NotFoundException("Eklenecek kullanici bos (nullptr) olamaz.");
    }

    // ID ve kullanici adinin benzersiz olmasi kontrol edilir
    for (const User* existing : users) {
        if (existing->getID() == u->getID()) {
            throw SystemException("Bu kullanici ID zaten kayitli.");
        }
        if (existing->getUsername() == u->getUsername()) {
            throw SystemException("Bu kullanici adi zaten kullaniliyor.");
        }
    }

    users.push_back(u);
}

void Department::addCourse(Course* c) {
    if (c == nullptr) {
        throw NotFoundException("Eklenecek ders bos (nullptr) olamaz.");
    }

    for (const Course* existing : courses) {
        if (existing->getID() == c->getID()) {
            throw SystemException("Bu ders ID zaten kayitli.");
        }
    }

    courses.push_back(c);
}

User* Department::login(const string& user, const string& pass) {
    for (User* u : users) {
        if (u->checkAccount(user, pass)) {
            return u;
        }
    }

    throw AuthenticationException("Kullanici adi veya sifre hatali.");
}

Course* Department::findCourse(int courseID) {
    for (Course* c : courses) {
        if (c->getID() == courseID) {
            return c;
        }
    }

    throw NotFoundException("Belirtilen ID ile ders bulunamadi.");
}

int Department::totalCredits(int studentID) const {
    int total = 0;

    for (const Course* c : courses) {
        for (const Enrollment& e : c->getEnrollments()) {
            if (e.getStudent() != nullptr && e.getStudent()->getID() == studentID) {
                total += c->getCredits();
                break; // Ayni dersi birden fazla kez saymamak icin
            }
        }
    }

    return total;
}

void Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        throw NotFoundException("Ogrenci bulunamadi.");
    }

    Course* course = findCourse(courseID); // Ders yoksa NotFoundException firlatir

    // Kredi kontrolunden once durum ve tekrar kayit kontrolu yapilir ki dogru hata donulsun
    if (course->getStatus() != CourseStatus::Open) {
        throw InvalidStateException("Ders kayda acik degil.");
    }

    for (const Enrollment& e : course->getEnrollments()) {
        if (e.getStudent() != nullptr && e.getStudent()->getID() == s->getID()) {
            throw DuplicateEnrollmentException("Ogrenci bu derse zaten kayitli.");
        }
    }

    // Kural 2: Ogrencinin donemlik toplam kredisi maxCredits degerini asamaz
    int currentCredits = totalCredits(s->getID());
    if (currentCredits + course->getCredits() > s->getMaxCredits()) {
        throw CreditLimitExceededException("Maksimum kredi siniri asildi.");
    }

    // Kapasite kontrolu ve kayit islemi Course uzerinden tamamlanir
    course->enroll(s);
}
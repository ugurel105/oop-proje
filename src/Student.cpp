// Yazar: Emirhan Peker            Tarih: 28.12.2026
// Ogrenci sinifi: kredi limiti bilgisi ve ogrenci konsol menusu.

#include "Student.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

#include "Assessment.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Department.h"
#include "Enrollment.h"
#include "Exceptions.h"
#include "Instructor.h"

namespace {
    // CourseStatus enum degerini ekranda okunabilir metne cevirir
    string statusToText(CourseStatus status) {
        switch (status) {
            case CourseStatus::Open:      return "Acik";
            case CourseStatus::Grading:   return "Not Girisi";
            case CourseStatus::Finalized: return "Kesinlesti";
        }
        return "Bilinmiyor";
    }

    // Hatali giriste sonsuz donguye girmeyen guvenli tam sayi okuma
    int readInt(const string& prompt) {
        int value = 0;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            if (cin.eof()) {
                throw SystemException("Giris akisi sonlandi.");
            }
            cout << "Gecersiz tam sayi girdiniz. Lutfen tekrar deneyin.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    // Ders listesinde kisa bilgi gostermek icin yardimci
    void printCourseSummary(const Course* c) {
        c->printProperties();
        cout << "Durum: " << statusToText(c->getStatus()) << "\n";
        if (c->getInstructor() != nullptr) {
            cout << "Ogretim Elemani: " << c->getInstructor()->getTitle()
                 << " " << c->getInstructor()->getName() << "\n";
        }
        cout << "-----------------------------\n";
    }
}

Student::Student(int userID, const string& name,
                 const string& username, const string& password,
                 int maxCredits)
    : User(userID, name, username, password),
      maxCredits(maxCredits)
{
    if (maxCredits <= 0) {
        throw SystemException("Maksimum kredi 0'dan buyuk olmalidir.");
    }
}

int Student::getMaxCredits() const {
    return maxCredits;
}

string Student::getRole() const {
    return "Student";
}

void Student::printProperties() const {
    cout << "ID: " << getID()
         << " | Ad Soyad: " << getName()
         << " | Rol: " << getRole()
         << " | Kullanici Adi: " << getUsername()
         << " | Maks. Kredi: " << maxCredits << "\n";
}

void Student::showMenu(Department& dept) {
    bool running = true;

    while (running) {
        cout << "\n===== Ogrenci Menusu (" << getName() << ") =====\n"
             << "1. Dersleri listele\n"
             << "2. Derse kaydol\n"
             << "3. Dersi birak\n"
             << "4. Derslerimi ve notlarimi goster\n"
             << "5. Oturumu kapat\n";

        try {
            int choice = readInt("Seciminiz: ");

            switch (choice) {
                case 1: {
                    const vector<Course*>& courses = dept.getCourses();
                    if (courses.empty()) {
                        cout << "Bolumde tanimli ders bulunmamaktadir.\n";
                        break;
                    }
                    cout << "\n--- Bolum Dersleri ---\n";
                    for (const Course* c : courses) {
                        printCourseSummary(c);
                    }
                    break;
                }

                case 2: {
                    int courseID = readInt("Ders kimligi: ");
                    dept.enroll(this, courseID);

                    Course* c = dept.findCourse(courseID);
                    cout << c->getID() << " " << c->getName()
                         << " (" << c->getCredits() << " kredi) dersine kaydoldunuz.\n";
                    cout << "Toplam kredi: " << dept.totalCredits(getID())
                         << "/" << maxCredits << "\n";
                    break;
                }

                case 3: {
                    int courseID = readInt("Birakilacak ders kimligi: ");
                    Course* c = dept.findCourse(courseID);
                    c->drop(getID());

                    cout << c->getID() << " " << c->getName()
                         << " dersinden cikis yapildi.\n";
                    cout << "Toplam kredi: " << dept.totalCredits(getID())
                         << "/" << maxCredits << "\n";
                    break;
                }

                case 4: {
                    // cout formatini degistirmeden once mevcut ayarlari sakla
                    ios::fmtflags oldFlags = cout.flags();
                    streamsize oldPrecision = cout.precision();
                    cout << fixed << setprecision(2);

                    bool hasAnyCourse = false;
                    cout << "\n--- Derslerim ve Notlarim ---\n";

                    for (const Course* c : dept.getCourses()) {
                        for (const Enrollment& enr : c->getEnrollments()) {
                            if (enr.getStudent() == nullptr ||
                                enr.getStudent()->getID() != getID()) {
                                continue;
                            }

                            hasAnyCourse = true;
                            cout << c->getID() << " " << c->getName()
                                 << " (" << c->getCredits() << " kredi) - Durum: "
                                 << statusToText(c->getStatus()) << "\n";

                            const vector<Assessment*>& assessments = c->getAssessments();
                            const vector<double>& scores = enr.getScores();

                            if (assessments.empty()) {
                                cout << "  Henuz degerlendirme tanimlanmamis.\n";
                            } else {
                                for (size_t i = 0; i < assessments.size(); ++i) {
                                    // Girilmemis not 0.00 kabul edilir
                                    double score = (i < scores.size()) ? scores[i] : 0.0;
                                    cout << "  " << assessments[i]->getName()
                                         << " (%" << assessments[i]->getWeight()
                                         << ", Max: " << assessments[i]->getMaxScore()
                                         << "): " << score << "\n";
                                }
                            }

                            if (c->getStatus() == CourseStatus::Finalized) {
                                cout << "  Ortalama: " << enr.getAverage()
                                     << " | Harf Notu: " << enr.getLetterGrade() << "\n";
                            } else {
                                cout << "  Sonuc: Henuz kesinlesmedi\n";
                            }
                            cout << "-----------------------------\n";
                            break;
                        }
                    }

                    // cout format ayarlarini eski haline geri yukle
                    cout.flags(oldFlags);
                    cout.precision(oldPrecision);

                    if (!hasAnyCourse) {
                        cout << "Kayitli oldugunuz bir ders bulunmamaktadir.\n";
                    }
                    cout << "Toplam kredi: " << dept.totalCredits(getID())
                         << "/" << maxCredits << "\n";
                    break;
                }

                case 5:
                    running = false;
                    cout << "Oturum kapatildi.\n";
                    break;

                default:
                    cout << "Gecersiz secim. Lutfen 1 ile 5 arasinda bir deger girin.\n";
                    break;
            }
        } catch (const SystemException& e) {
            cout << "Hata: " << e.what() << "\n";
            if (cin.eof()) {
                return;
            }
        }
    }
}
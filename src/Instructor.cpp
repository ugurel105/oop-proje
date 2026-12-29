// Yazar: Emirhan Peker            Tarih: 28.12.2026
// Ogretim elemani sinifi: yalnizca kendi dersleri uzerinde islem yapan menu.

#include "Instructor.h"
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
#include "Exam.h"
#include "Exceptions.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"

namespace {
    string statusToText(CourseStatus status) {
        switch (status) {
            case CourseStatus::Open:      return "Acik";
            case CourseStatus::Grading:   return "Not Girisi";
            case CourseStatus::Finalized: return "Kesinlesti";
        }
        return "Bilinmiyor";
    }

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

    double readDouble(const string& prompt) {
        double value = 0.0;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            if (cin.eof()) {
                throw SystemException("Giris akisi sonlandi.");
            }
            cout << "Gecersiz sayi girdiniz. Lutfen tekrar deneyin.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    string readLine(const string& prompt) {
        string text;
        while (true) {
            cout << prompt;
            if (!getline(cin, text)) {
                throw SystemException("Giris akisi sonlandi.");
            }
            if (!text.empty()) {
                return text;
            }
            cout << "Bos deger girilemez. Lutfen tekrar deneyin.\n";
        }
    }

    // Ogretim elemaninin yalnizca kendisine atanmis dersi secmesini garanti eder
    Course* findOwnCourse(Department& dept, const Instructor* self, int courseID) {
        Course* c = dept.findCourse(courseID); // Ders yoksa NotFoundException firlatir
        if (c->getInstructor() == nullptr ||
            c->getInstructor()->getID() != self->getID()) {
            throw AuthenticationException("Bu ders size ait degil; islem yetkiniz yok.");
        }
        return c;
    }

    double totalAssessmentWeight(const Course* c) {
        double total = 0.0;
        for (const Assessment* a : c->getAssessments()) {
            total += a->getWeight();
        }
        return total;
    }
}

Instructor::Instructor(int userID, const string& name,
                       const string& username, const string& password,
                       const string& title)
    : User(userID, name, username, password),
      title(title)
{
}

const string& Instructor::getTitle() const {
    return title;
}

string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::printProperties() const {
    cout << "ID: " << getID()
         << " | Unvan / Ad Soyad: " << title << " " << getName()
         << " | Rol: " << getRole()
         << " | Kullanici Adi: " << getUsername() << "\n";
}

void Instructor::showMenu(Department& dept) {
    // LetterGrading ve PassFailGrading durumsuz (stateless) oldugu icin ortak kullanilabilir.
    // Course bu pointer'lari delete etmediginden bellek sizintisi veya dangling pointer olusmaz.
    static LetterGrading letterPolicy;
    static PassFailGrading passFailPolicy;

    bool running = true;

    while (running) {
        cout << "\n===== Ogretim Elemani Menusu (" << title << " " << getName() << ") =====\n"
             << "1. Derslerimi goster\n"
             << "2. Degerlendirme ekle\n"
             << "3. Notlandirma politikasini degistir\n"
             << "4. Not girisini baslat\n"
             << "5. Not gir\n"
             << "6. Notlari kesinlestir\n"
             << "7. Not listesini goster\n"
             << "8. Oturumu kapat\n";

        try {
            int choice = readInt("Seciminiz: ");

            switch (choice) {
                case 1: {
                    bool hasAnyCourse = false;
                    cout << "\n--- Verdigim Dersler ---\n";
                    for (const Course* c : dept.getCourses()) {
                        if (c->getInstructor() == nullptr ||
                            c->getInstructor()->getID() != getID()) {
                            continue;
                        }
                        hasAnyCourse = true;
                        c->printProperties();
                        cout << "Durum: " << statusToText(c->getStatus()) << "\n";
                        cout << "Politika: "
                             << (c->getPolicy() != nullptr ? "Belirlendi" : "Secilmedi") << "\n";

                        const vector<Assessment*>& assessments = c->getAssessments();
                        cout << "Degerlendirmeler (Toplam agirlik: "
                             << totalAssessmentWeight(c) << "/100):\n";
                        if (assessments.empty()) {
                            cout << "  (Yok)\n";
                        } else {
                            for (size_t i = 0; i < assessments.size(); ++i) {
                                cout << "  [" << i << "] " << assessments[i]->getName()
                                     << " | Agirlik: %" << assessments[i]->getWeight()
                                     << " | Max: " << assessments[i]->getMaxScore() << "\n";
                            }
                        }
                        cout << "-----------------------------\n";
                    }

                    if (!hasAnyCourse) {
                        cout << "Size atanmis ders bulunmamaktadir.\n";
                    }
                    break;
                }

                case 2: {
                    int courseID = readInt("Ders kimligi: ");
                    Course* c = findOwnCourse(dept, this, courseID);

                    if (c->getStatus() != CourseStatus::Open) {
                        throw InvalidStateException("Ders acik degil; degerlendirme eklenemez.");
                    }

                    cout << "Degerlendirme turu:\n"
                         << "1. Sinav (Exam)\n"
                         << "2. Odev (Homework)\n"
                         << "3. Proje (Project)\n";
                    int type = readInt("Tur seciminiz: ");
                    if (type < 1 || type > 3) {
                        cout << "Gecersiz degerlendirme turu.\n";
                        break;
                    }

                    string aName = readLine("Degerlendirme adi: ");
                    double weight = readDouble("Agirlik (%): ");
                    if (weight <= 0.0 || weight > 100.0) {
                        throw InvalidWeightException("Agirlik 0 ile 100 arasinda olmalidir.");
                    }

                    Assessment* newAssessment = nullptr;
                    if (type == 1) {
                        double minScore = readDouble("Asgari gecme notu (yoksa 0): ");
                        if (minScore < 0.0 || minScore > 100.0) {
                            throw InvalidScoreException("Asgari not 0 ile 100 arasinda olmalidir.");
                        }
                        newAssessment = new Exam(aName, weight, minScore);
                    } else if (type == 2) {
                        double maxScore = readDouble("Odev en yuksek notu: ");
                        if (maxScore <= 0.0) {
                            throw InvalidScoreException("Odev en yuksek notu 0'dan buyuk olmalidir.");
                        }
                        newAssessment = new Homework(aName, weight, maxScore);
                    } else {
                        double bonusLimit = readDouble("Ek puan siniri (yoksa 0): ");
                        if (bonusLimit < 0.0) {
                            throw InvalidScoreException("Ek puan siniri negatif olamaz.");
                        }
                        newAssessment = new Project(aName, weight, bonusLimit);
                    }

                    // Course::addAssessment hata firlatirsa nesneyi kendimiz silerek sizintiyi onle
                    try {
                        c->addAssessment(newAssessment);
                    } catch (...) {
                        delete newAssessment;
                        throw;
                    }

                    cout << aName << " eklendi. Toplam agirlik: "
                         << totalAssessmentWeight(c) << "/100\n";
                    break;
                }

                case 3: {
                    int courseID = readInt("Ders kimligi: ");
                    Course* c = findOwnCourse(dept, this, courseID);

                    if (c->getStatus() != CourseStatus::Open) {
                        throw InvalidStateException("Ders acik degil; politika degistirilemez.");
                    }

                    cout << "Notlandirma politikasi:\n"
                         << "1. Harf Notu (AA - FF)\n"
                         << "2. Yeterli / Yetersiz (YT / YZ)\n";
                    int pType = readInt("Seciminiz: ");

                    if (pType == 1) {
                        c->setPolicy(&letterPolicy);
                        cout << "Politika 'Harf Notu (AA - FF)' olarak ayarlandi.\n";
                    } else if (pType == 2) {
                        c->setPolicy(&passFailPolicy);
                        cout << "Politika 'Yeterli / Yetersiz (YT / YZ)' olarak ayarlandi.\n";
                    } else {
                        cout << "Gecersiz politika secimi.\n";
                    }
                    break;
                }

                case 4: {
                    int courseID = readInt("Ders kimligi: ");
                    Course* c = findOwnCourse(dept, this, courseID);
                    c->startGrading();
                    cout << c->getID() << " " << c->getName()
                         << " icin not girisi baslatildi (Durum: Not Girisi).\n";
                    break;
                }

                case 5: {
                    int courseID = readInt("Ders kimligi: ");
                    Course* c = findOwnCourse(dept, this, courseID);

                    if (c->getStatus() != CourseStatus::Grading) {
                        throw InvalidStateException("Ders not girisi asamasinda degil.");
                    }

                    const vector<Enrollment>& enrollments = c->getEnrollments();
                    const vector<Assessment*>& assessments = c->getAssessments();
                    if (enrollments.empty()) {
                        cout << "Bu derste kayitli ogrenci yok.\n";
                        break;
                    }
                    if (assessments.empty()) {
                        cout << "Bu derste tanimli degerlendirme yok.\n";
                        break;
                    }

                    cout << "\nKayitli Ogrenciler:\n";
                    for (const Enrollment& e : enrollments) {
                        if (e.getStudent() != nullptr) {
                            cout << "  " << e.getStudent()->getID()
                                 << " - " << e.getStudent()->getName() << "\n";
                        }
                    }

                    cout << "Degerlendirmeler:\n";
                    for (size_t i = 0; i < assessments.size(); ++i) {
                        cout << "  [" << i << "] " << assessments[i]->getName()
                             << " (Max: " << assessments[i]->getMaxScore() << ")\n";
                    }

                    int studentID = readInt("Ogrenci numarasi (ID): ");
                    int index = readInt("Degerlendirme indeksi: ");
                    if (index < 0) {
                        throw InvalidScoreException("Degerlendirme indeksi negatif olamaz.");
                    }
                    double score = readDouble("Not: ");

                    c->enterScore(studentID, static_cast<size_t>(index), score);
                    cout << "Not basariyla kaydedildi.\n";
                    break;
                }

                case 6: {
                    int courseID = readInt("Ders kimligi: ");
                    Course* c = findOwnCourse(dept, this, courseID);
                    c->finalizeGrades();
                    cout << c->getID() << " " << c->getName()
                         << " dersinin notlari kesinlestirildi (Durum: Kesinlesti).\n";
                    break;
                }

                case 7: {
                    int courseID = readInt("Ders kimligi: ");
                    Course* c = findOwnCourse(dept, this, courseID);

                    cout << "\nDurum: " << statusToText(c->getStatus()) << "\n";
                    cout << "Sutunlar: No | Ad Soyad";
                    for (const Assessment* a : c->getAssessments()) {
                        cout << " | " << a->getName();
                    }
                    cout << " | Ortalama | Harf\n";

                    ios::fmtflags oldFlags = cout.flags();
                    streamsize oldPrecision = cout.precision();
                    try {
                        c->printGradeList();
                    } catch (...) {
                        cout.flags(oldFlags);
                        cout.precision(oldPrecision);
                        throw;
                    }
                    cout.flags(oldFlags);
                    cout.precision(oldPrecision);
                    break;
                }

                case 8:
                    running = false;
                    cout << "Oturum kapatildi.\n";
                    break;

                default:
                    cout << "Gecersiz secim. Lutfen 1 ile 8 arasinda bir deger girin.\n";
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
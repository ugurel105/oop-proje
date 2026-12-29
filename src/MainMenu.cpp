// Yazar: Grup Ortak (Ana Menu)     Tarih: 29.12.2026
// MainMenu sinifinin gerceklemesi: giris, ders listeleme ve oturum akisi.

#include "MainMenu.h"

#include <iostream>

#include "Assessment.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Instructor.h"
#include "User.h"

MainMenu::MainMenu(Department& dept)
    : dept(dept)
{
}

string MainMenu::readText(const string& prompt) {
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

string MainMenu::statusToText(int statusIndex) {
    switch (static_cast<CourseStatus>(statusIndex)) {
        case CourseStatus::Open:      return "Acik";
        case CourseStatus::Grading:   return "Not Girisi";
        case CourseStatus::Finalized: return "Kesinlesti";
    }
    return "Bilinmiyor";
}

void MainMenu::handleLogin() {
    string username = readText("Kullanici adini giriniz: ");
    string password = readText("Sifreyi giriniz: ");

    User* user = dept.login(username, password);

    string roleLabel = (user->getRole() == "Student") ? "Ogrenci" : "Ogretim Elemani";
    cout << "Hos geldiniz, " << user->getName() << " (" << roleLabel << ")\n";

    // Polimorfik cagri: Student veya Instructor menusu otomatik acilir
    user->showMenu(dept);
}

void MainMenu::listCourses() const {
    const vector<Course*>& courses = dept.getCourses();
    if (courses.empty()) {
        cout << "Bolumde tanimli ders bulunmamaktadir.\n";
        return;
    }

    cout << "\n--- " << dept.getName() << " Ders Listesi ---\n";
    for (const Course* c : courses) {
        c->printProperties();
        cout << "Durum: " << statusToText(static_cast<int>(c->getStatus())) << "\n";
        if (c->getInstructor() != nullptr) {
            cout << "Ogretim Elemani: " << c->getInstructor()->getTitle()
                 << " " << c->getInstructor()->getName() << "\n";
        }

        const vector<Assessment*>& assessments = c->getAssessments();
        cout << "Degerlendirmeler: ";
        if (assessments.empty()) {
            cout << "(Yok)";
        } else {
            for (size_t i = 0; i < assessments.size(); ++i) {
                if (i > 0) {
                    cout << ", ";
                }
                cout << assessments[i]->getName() << " (%" << assessments[i]->getWeight() << ")";
            }
        }
        cout << "\n-----------------------------\n";
    }
}

void MainMenu::run() {
    bool running = true;

    cout << "=========================================\n"
         << "  " << dept.getName() << "\n"
         << "  Ders Kayit ve Not Sistemi\n"
         << "=========================================\n";

    while (running) {
        cout << "\nAna Menu\n"
             << "1. Giris yap\n"
             << "2. Dersleri listele\n"
             << "3. Cikis\n";

        try {
            int choice = readInput<int>("Seciminiz: ");

            switch (choice) {
                case 1:
                    handleLogin();
                    break;
                case 2:
                    listCourses();
                    break;
                case 3:
                    running = false;
                    cout << "Sistemden cikiliyor. Iyi gunler!\n";
                    break;
                default:
                    cout << "Gecersiz secim. Lutfen 1 ile 3 arasinda bir deger girin.\n";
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

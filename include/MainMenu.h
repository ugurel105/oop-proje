// Yazar: Grup Ortak (Ana Menu)     Tarih: 29.12.2026
// Konsol tabanli Ana Menu sinifi ve guvenli girdi okuma sablonu (template).
#ifndef MAINMENU_H
#define MAINMENU_H

#include <iostream>
#include <limits>
#include <string>

#include "Department.h"
#include "Exceptions.h"

using namespace std;

// Template yardimci fonksiyon: her turlu sayisal girdiyi guvenli sekilde okur.
// Hatali giriste akisi temizleyip tekrar ister, EOF durumunda exception firlatir.
template <typename T>
T readInput(const string& prompt) {
    T value{};
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) {
            throw SystemException("Giris akisi sonlandi.");
        }
        cout << "Gecersiz giris yaptiniz. Lutfen tekrar deneyin.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

class MainMenu {
private:
    Department& dept;

    // Giris yapma akisi: kullaniciyi dogrular ve rol menusune yonlendirir
    void handleLogin();

    // Bolumdeki tum dersleri durum ve ogretim elemani bilgisiyle listeler
    void listCourses() const;

    // Metin girdisi okur (bos girisi engeller)
    static string readText(const string& prompt);

    // CourseStatus enum degerini ekranda okunabilir metne cevirir
    static string statusToText(int statusIndex);

public:
    explicit MainMenu(Department& dept);

    // Ana menu dongusunu calistirir
    void run();
};

#endif

// Yazar: Üye 1 Uğur EL           Tarih: 28.12.2026
// Üye 1'in class'ları için test programı:
// Assessment, Exam, Homework, Project, LetterGrading, PassFailGrading.
// Enrollment henüz yazılmadığı için ortalama burada elle hesaplanıyor.
//
// Derleme (proje klasöründen):
// g++ -std=c++17 -Isrc src/Assessment.cpp src/Exam.cpp src/Homework.cpp
//     src/Project.cpp src/GradingPolicy.cpp src/LetterGrading.cpp
//     src/PassFailGrading.cpp tests/test_uye1.cpp -o test_uye1
// (hepsi tek satirda yazilir)

#include <iostream>
#include <vector>
#include <cmath>
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Exceptions.h"

using namespace std;

int basarili = 0;
int basarisiz = 0;

// Test sonucunu ekrana yazar ve sayaçları günceller
void kontrol(const string& testAdi, bool sonuc) {
    if (sonuc) {
        cout << "[GECTI] " << testAdi << endl;
        basarili++;
    } else {
        cout << "[KALDI] " << testAdi << endl;
        basarisiz++;
    }
}

// İki double sayıyı küçük bir toleransla karşılaştırır
bool esit(double a, double b) {
    return fabs(a - b) < 1e-9;
}

// Bir dersin ortalamasını ve geçip geçmediğini elle hesaplar
// (Enrollment::calculateAverage'ın yapacağı işin aynısı)
void hesapla(const vector<Assessment*>& liste, const vector<double>& notlar,
             double& ortalama, bool& gectiMi) {
    ortalama = 0;
    gectiMi = true;
    for (size_t i = 0; i < liste.size(); i++) {
        ortalama += liste[i]->contribution(notlar[i]);
        if (!liste[i]->isPassing(notlar[i])) {
            gectiMi = false;
        }
    }
    if (ortalama > 100) {
        ortalama = 100;   // ortalama 100'ü geçerse 100 alınır
    }
    ortalama = round(ortalama * 100) / 100;   // iki ondalığa yuvarla
}

int main() {
    cout << "===== Uye 1 Test Programi =====" << endl << endl;

    // ---------- 1. Exam testleri ----------
    cout << "--- Exam ---" << endl;
    Exam vize("Midterm", 30);              // minScore verilmedi -> 0
    Exam final("Final", 50, 40);           // en az 40 gerekli
    kontrol("Exam maxScore 100", esit(vize.getMaxScore(), 100));
    kontrol("Exam contribution: 30 agirlik, 70 not -> 21", esit(vize.contribution(70), 21));
    kontrol("Exam isPassing: alt sinir yoksa 0 notu da gecer", vize.isPassing(0));
    kontrol("Exam isPassing: 40 gecer", final.isPassing(40));
    kontrol("Exam isPassing: 39.99 kalir", !final.isPassing(39.99));

    // ---------- 2. Homework testleri ----------
    cout << endl << "--- Homework ---" << endl;
    Homework odev("Homework", 20, 10);
    kontrol("Homework maxScore 10", esit(odev.getMaxScore(), 10));
    kontrol("Homework contribution: 20 agirlik, 8/10 -> 16", esit(odev.contribution(8), 16));
    kontrol("Homework isPassing varsayilan true", odev.isPassing(0));

    // ---------- 3. Project testleri ----------
    cout << endl << "--- Project ---" << endl;
    Project proje("Project", 40, 10);
    kontrol("Project maxScore 100 + bonus = 110", esit(proje.getMaxScore(), 110));
    kontrol("Project contribution: 40 agirlik, 100 not -> 40", esit(proje.contribution(100), 40));
    kontrol("Project bonuslu not 105 gecerli", [&]() {
        try { proje.validateScore(105); return true; }
        catch (const InvalidScoreException&) { return false; }
    }());

    // ---------- 4. Geçersiz not / ağırlık (exception) ----------
    cout << endl << "--- Hatali girisler ---" << endl;
    bool yakalandi = false;
    try { vize.validateScore(101); } catch (const InvalidScoreException& e) { yakalandi = true; }
    kontrol("Exam 101 notu reddedilir", yakalandi);

    yakalandi = false;
    try { vize.validateScore(-1); } catch (const InvalidScoreException& e) { yakalandi = true; }
    kontrol("Exam -1 notu reddedilir", yakalandi);

    yakalandi = false;
    try { odev.validateScore(11); } catch (const InvalidScoreException& e) { yakalandi = true; }
    kontrol("Homework 11/10 notu reddedilir", yakalandi);

    yakalandi = false;
    try { proje.validateScore(111); } catch (const InvalidScoreException& e) { yakalandi = true; }
    kontrol("Project 111 notu reddedilir (sinir 110)", yakalandi);

    yakalandi = false;
    try { Exam hatali("Hatali", 0); } catch (const InvalidWeightException& e) { yakalandi = true; }
    kontrol("Agirlik 0 olan Exam olusturulamaz", yakalandi);

    yakalandi = false;
    try { Homework hatali("Hatali", -5, 10); } catch (const InvalidWeightException& e) { yakalandi = true; }
    kontrol("Negatif agirlikli Homework olusturulamaz", yakalandi);

    // ---------- 5. Harf notu tablosu ----------
    cout << endl << "--- LetterGrading ---" << endl;
    LetterGrading harf;
    kontrol("100 -> AA", harf.letterFor(100, true) == "AA");
    kontrol("90 -> AA", harf.letterFor(90, true) == "AA");
    kontrol("89.99 -> BA", harf.letterFor(89.99, true) == "BA");
    kontrol("85 -> BA", harf.letterFor(85, true) == "BA");
    kontrol("84.99 -> BB", harf.letterFor(84.99, true) == "BB");
    kontrol("80 -> BB", harf.letterFor(80, true) == "BB");
    kontrol("79.99 -> CB", harf.letterFor(79.99, true) == "CB");
    kontrol("75 -> CB", harf.letterFor(75, true) == "CB");
    kontrol("74.99 -> CC", harf.letterFor(74.99, true) == "CC");
    kontrol("70 -> CC", harf.letterFor(70, true) == "CC");
    kontrol("69.99 -> DC", harf.letterFor(69.99, true) == "DC");
    kontrol("65 -> DC", harf.letterFor(65, true) == "DC");
    kontrol("64.99 -> DD", harf.letterFor(64.99, true) == "DD");
    kontrol("60 -> DD", harf.letterFor(60, true) == "DD");
    kontrol("59.99 -> FD", harf.letterFor(59.99, true) == "FD");
    kontrol("50 -> FD", harf.letterFor(50, true) == "FD");
    kontrol("49.99 -> FF", harf.letterFor(49.99, true) == "FF");
    kontrol("0 -> FF", harf.letterFor(0, true) == "FF");
    kontrol("passed false ise 95 bile FF", harf.letterFor(95, false) == "FF");

    // ---------- 6. Geçti/Kaldı politikası ----------
    cout << endl << "--- PassFailGrading ---" << endl;
    PassFailGrading gk;
    kontrol("60 ve passed -> YT", gk.letterFor(60, true) == "YT");
    kontrol("59.99 -> YZ", gk.letterFor(59.99, true) == "YZ");
    kontrol("passed false ise 90 bile YZ", gk.letterFor(90, false) == "YZ");

    // ---------- 7. PDF'teki örnek senaryo ----------
    // Midterm (Exam, %30), Homework (%20, 10 uzerinden), Final (Exam, %50, minScore 40)
    cout << endl << "--- PDF ornek senaryosu (polymorphism ile) ---" << endl;
    vector<Assessment*> degerlendirmeler;
    degerlendirmeler.push_back(new Exam("Midterm", 30));
    degerlendirmeler.push_back(new Homework("Homework", 20, 10));
    degerlendirmeler.push_back(new Exam("Final", 50, 40));

    GradingPolicy* politika = new LetterGrading();   // GradingPolicy* olarak kullaniliyor

    double ortalama;
    bool gectiMi;

    // 70, 8, 60 -> 21 + 16 + 30 = 67.00 -> DC
    vector<double> notlar1 = {70, 8, 60};
    hesapla(degerlendirmeler, notlar1, ortalama, gectiMi);
    kontrol("70, 8, 60 ortalama 67.00", esit(ortalama, 67.00));
    kontrol("70, 8, 60 harf notu DC", politika->letterFor(ortalama, gectiMi) == "DC");

    // Final 35 olursa minScore (40) saglanmaz -> ortalama ne olursa olsun FF
    vector<double> notlar2 = {85, 10, 35};
    hesapla(degerlendirmeler, notlar2, ortalama, gectiMi);
    kontrol("85, 10, 35 ortalama 63.00", esit(ortalama, 63.00));
    kontrol("Final 35 -> isPassing basarisiz", !gectiMi);
    kontrol("Final 35 -> harf notu FF", politika->letterFor(ortalama, gectiMi) == "FF");

    // Politika degistirilince ayni sonuc YT/YZ olarak doner
    delete politika;
    politika = new PassFailGrading();
    hesapla(degerlendirmeler, notlar1, ortalama, gectiMi);
    kontrol("Ayni notlar PassFail ile YT", politika->letterFor(ortalama, gectiMi) == "YT");
    hesapla(degerlendirmeler, notlar2, ortalama, gectiMi);
    kontrol("Final 35 PassFail ile YZ", politika->letterFor(ortalama, gectiMi) == "YZ");

    // Bellegi temizle
    delete politika;
    for (size_t i = 0; i < degerlendirmeler.size(); i++) {
        delete degerlendirmeler[i];   // virtual destructor sayesinde dogru class'in destructor'i calisir
    }

    // ---------- Sonuc ----------
    cout << endl << "===== Sonuc: " << basarili << " gecti, "
         << basarisiz << " kaldi =====" << endl;

    return basarisiz == 0 ? 0 : 1;
}

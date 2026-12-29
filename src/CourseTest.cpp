// Yazar: Mehmet Selim Yazici        Tarih: 29.12.2026
// Course sinifinin test programi: normal akis ve kural ihlalleri.
#include <iostream>

#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "Exceptions.h"

using namespace std;

int main() {
    // Ornek veriler
    Instructor hoca(1, "Dr Hoca", "hoca", "123", "Dr.");
    Student ali(1001, "Ali Kaya", "akaya", "123");
    Student ayse(1002, "Ayse Demir", "ademir", "123");
    Student veli(1003, "Veli Can", "vcan", "123");
    LetterGrading harf;

    // Kontenjan 2: ucuncu ogrenci reddedilmeli
    Course ders(101, "Nesne Tabanli Programlama I", 4, 2, &hoca);
    ders.setPolicy(&harf);
    ders.addAssessment(new Exam("Vize", 30));
    ders.addAssessment(new Homework("Odev", 20, 10));

    // TEST 1: agirlik 50 iken not girisi baslamamali
    try {
        ders.startGrading();
        cout << "TEST 1 BASARISIZ" << endl;
    } catch (const InvalidWeightException& e) {
        cout << "TEST 1 OK: " << e.what() << endl;
    }

    // TEST 2: toplam agirlik 100'u gecememeli
    Exam* fazla = new Exam("Fazla", 60);
    try {
        ders.addAssessment(fazla);
        cout << "TEST 2 BASARISIZ" << endl;
    } catch (const InvalidWeightException& e) {
        cout << "TEST 2 OK: " << e.what() << endl;
        delete fazla;   // derse eklenmedigi icin biz siliyoruz
    }

    ders.addAssessment(new Exam("Final", 50, 40));
    ders.enroll(&ali);

    // TEST 3: ayni ogrenci iki kez kaydolamamali
    try {
        ders.enroll(&ali);
        cout << "TEST 3 BASARISIZ" << endl;
    } catch (const DuplicateEnrollmentException& e) {
        cout << "TEST 3 OK: " << e.what() << endl;
    }

    ders.enroll(&ayse);

    // TEST 4: kontenjan asilamamali
    try {
        ders.enroll(&veli);
        cout << "TEST 4 BASARISIZ" << endl;
    } catch (const CapacityExceededException& e) {
        cout << "TEST 4 OK: " << e.what() << endl;
    }

    // TEST 5: ders Open iken not girilememeli
    try {
        ders.enterScore(1001, 0, 70);
        cout << "TEST 5 BASARISIZ" << endl;
    } catch (const InvalidStateException& e) {
        cout << "TEST 5 OK: " << e.what() << endl;
    }

    ders.startGrading();

    // TEST 6: 10 uzerinden odeve 15 girilememeli
    try {
        ders.enterScore(1001, 1, 15);
        cout << "TEST 6 BASARISIZ" << endl;
    } catch (const InvalidScoreException& e) {
        cout << "TEST 6 OK: " << e.what() << endl;
    }

    // Odevdeki ornek notlar
    ders.enterScore(1001, 0, 70);
    ders.enterScore(1001, 1, 8);
    ders.enterScore(1001, 2, 60);
    ders.enterScore(1002, 0, 85);
    ders.enterScore(1002, 1, 10);
    ders.enterScore(1002, 2, 35);
    ders.finalizeGrades();

    // TEST 7: kesinlesen derse kayit yapilamamali
    try {
        ders.enroll(&veli);
        cout << "TEST 7 BASARISIZ" << endl;
    } catch (const InvalidStateException& e) {
        cout << "TEST 7 OK: " << e.what() << endl;
    }

    // Beklenen: Ali 67.00 DC, Ayse 63.00 FF (final alt siniri)
    ders.printProperties();
    ders.printGradeList();
    return 0;
}

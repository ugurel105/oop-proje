// Yazar: Grup Ortak                Tarih: 29.12.2026
// Ders Kayit ve Not Sistemi - Ana program (main).
//
// ================== ORNEK GIRIS BILGILERI ==================
// Ogretim Elemanlari (Instructor):
//   1) Kullanici Adi: ayilmaz  | Sifre: 1234   | Dr. Ahmet Yilmaz       (ID: 2001)
//   2) Kullanici Adi: zarslan  | Sifre: 1234   | Prof. Dr. Zeynep Arslan(ID: 2002)
//
// Ogrenciler (Student):
//   1) Kullanici Adi: akaya    | Sifre: 12345  | Ali Kaya     (ID: 1001, Max Kredi: 30)
//   2) Kullanici Adi: ademir   | Sifre: 12345  | Ayse Demir   (ID: 1002, Max Kredi: 30)
//   3) Kullanici Adi: mcan     | Sifre: 12345  | Mehmet Can   (ID: 1003, Max Kredi: 30)
//   4) Kullanici Adi: esahin   | Sifre: 12345  | Elif Sahin   (ID: 1004, Max Kredi: 10)
//   5) Kullanici Adi: bozturk  | Sifre: 12345  | Burak Ozturk (ID: 1005, Max Kredi: 30)
// ===========================================================
//
// Ornek bolum verilerini (ogretim elemanlari, ogrenciler, dersler,
// degerlendirmeler ve notlandirma politikalari) olusturur ve Ana Menuyu baslatir.

#include <iostream>

#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Exceptions.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "MainMenu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"

using namespace std;

// Ornek verileri bolume yukler:
// - 2 ogretim elemani, 5 ogrenci, 4 ders
// - Her derste en az 3 degerlendirme (toplam agirlik %100)
// - Tum degerlendirme turleri (Exam, Homework, Project) ve
//   tum notlandirma politikalari (LetterGrading, PassFailGrading) kullanilir.
static void loadSampleData(Department& dept,
                           GradingPolicy& letterPolicy,
                           GradingPolicy& passFailPolicy) {
    // --- Ogretim Elemanlari (en az 2) ---
    Instructor* inst1 = new Instructor(2001, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
    Instructor* inst2 = new Instructor(2002, "Zeynep Arslan", "zarslan", "1234", "Prof. Dr.");
    dept.addUser(inst1);
    dept.addUser(inst2);

    // --- Ogrenciler (en az 5) ---
    Student* stu1 = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
    Student* stu2 = new Student(1002, "Ayse Demir", "ademir", "12345", 30);
    Student* stu3 = new Student(1003, "Mehmet Can", "mcan", "12345", 30);
    Student* stu4 = new Student(1004, "Elif Sahin", "esahin", "12345", 10); // Kredi siniri testi icin 10
    Student* stu5 = new Student(1005, "Burak Ozturk", "bozturk", "12345", 30);
    dept.addUser(stu1);
    dept.addUser(stu2);
    dept.addUser(stu3);
    dept.addUser(stu4);
    dept.addUser(stu5);

    // --- Ders 1: Nesne Tabanli Programlama I (LetterGrading: Exam + Homework + Exam) ---
    Course* c101 = new Course(101, "Nesne Tabanli Programlama I", 4, 3, inst1);
    c101->setPolicy(&letterPolicy);
    c101->addAssessment(new Exam("Vize", 30));
    c101->addAssessment(new Homework("Odev", 20, 10));
    c101->addAssessment(new Exam("Final", 50, 40));
    dept.addCourse(c101);

    // --- Ders 2: Veri Yapilari (LetterGrading: Exam + Project + Exam) ---
    Course* c102 = new Course(102, "Veri Yapilari", 4, 4, inst1);
    c102->setPolicy(&letterPolicy);
    c102->addAssessment(new Exam("Vize", 30));
    c102->addAssessment(new Project("Proje", 30, 10));
    c102->addAssessment(new Exam("Final", 40, 40));
    dept.addCourse(c102);

    // --- Ders 3: Yazilim Muhendisligi (LetterGrading: Homework + Project + Exam) ---
    Course* c201 = new Course(201, "Yazilim Muhendisligi", 3, 5, inst2);
    c201->setPolicy(&letterPolicy);
    c201->addAssessment(new Homework("Odev", 15, 10));
    c201->addAssessment(new Project("Donem Projesi", 45, 10));
    c201->addAssessment(new Exam("Final", 40, 35));
    dept.addCourse(c201);

    // --- Ders 4: Muhendislik Etigi ve Seminer (PassFailGrading: Homework + Project + Exam) ---
    Course* c202 = new Course(202, "Muhendislik Etigi ve Seminer", 2, 5, inst2);
    c202->setPolicy(&passFailPolicy);
    c202->addAssessment(new Homework("Sunum", 30, 20));
    c202->addAssessment(new Project("Rapor", 30, 5));
    c202->addAssessment(new Exam("Final", 40, 50));
    dept.addCourse(c202);

    // --- Ornek baslangic kayitlari (dersler Open durumunda birakilir) ---
    dept.enroll(stu1, 102);
    dept.enroll(stu1, 201);
    dept.enroll(stu2, 101);
    dept.enroll(stu2, 102);
    dept.enroll(stu3, 101);
    dept.enroll(stu3, 202);
    dept.enroll(stu4, 102);
    dept.enroll(stu4, 201);
    dept.enroll(stu5, 202);
}

int main() {
    try {
        // Politika nesneleri Department'tan once tanimlanir ki omurleri
        // Department ve icindeki Course nesnelerinden uzun olsun.
        LetterGrading letterPolicy;
        PassFailGrading passFailPolicy;

        Department dept("Bilgisayar Muhendisligi");
        loadSampleData(dept, letterPolicy, passFailPolicy);

        MainMenu menu(dept);
        menu.run();
    } catch (const SystemException& e) {
        cerr << "Kritik sistem hatasi: " << e.what() << "\n";
        return 1;
    } catch (const exception& e) {
        cerr << "Beklenmeyen hata: " << e.what() << "\n";
        return 1;
    }

    return 0;
}

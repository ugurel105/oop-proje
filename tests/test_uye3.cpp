// Yazar: Emirhan Peker            Tarih: 29.12.2026
// Uye 3'un class'lari icin test programi:
// User, Student, Instructor, Department.



#include <iostream>
#include <string>

#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include "Department.h"
#include "Exceptions.h"

using namespace std;

int basarili = 0;
int basarisiz = 0;

// Test sonucunu ekrana yazar ve sayaclari gunceller
void kontrol(const string& testAdi, bool sonuc) {
    if (sonuc) {
        cout << "[GECTI] " << testAdi << endl;
        basarili++;
    } else {
        cout << "[KALDI] " << testAdi << endl;
        basarisiz++;
    }
}

int main() {
    cout << "===== Uye 3 Test Programi =====" << endl << endl;

    // ---------- 1. User ve Student testleri ----------
    cout << "--- User / Student ---" << endl;
    Student ogr(1001, "Ali Kaya", "akaya", "12345");
    User* uOgr = &ogr; // polimorfik erisim

    kontrol("Student getID()", uOgr->getID() == 1001);
    kontrol("Student getName()", uOgr->getName() == "Ali Kaya");
    kontrol("Student getUsername()", uOgr->getUsername() == "akaya");
    kontrol("Student varsayilan maxCredits 30", ogr.getMaxCredits() == 30);
    kontrol("Student polimorfik getRole()", uOgr->getRole() == "Student");
    kontrol("Student dogru giris", uOgr->checkAccount("akaya", "12345"));
    kontrol("Student yanlis sifre reddedilir", !uOgr->checkAccount("akaya", "yanlis"));
    kontrol("Student buyuk/kucuk harf duyarliligi", !uOgr->checkAccount("Akaya", "12345"));

    Student ogr2(1002, "Ayse Demir", "ademir", "9999", 20);
    kontrol("Student ozel maxCredits 20", ogr2.getMaxCredits() == 20);

    bool yakalandi = false;
    try { Student hatali(1, "", "u1", "p1"); }
    catch (const AuthenticationException&) { yakalandi = true; }
    kontrol("Student bos ad reddedilir", yakalandi);

    yakalandi = false;
    try { Student hatali(1, "Ali", "", "p1"); }
    catch (const AuthenticationException&) { yakalandi = true; }
    kontrol("Student bos kullanici adi reddedilir", yakalandi);

    yakalandi = false;
    try { Student hatali(1, "Ali", "u1", ""); }
    catch (const AuthenticationException&) { yakalandi = true; }
    kontrol("Student bos sifre reddedilir", yakalandi);

    yakalandi = false;
    try { Student hatali(2, "Ali", "u2", "p2", 0); }
    catch (const SystemException&) { yakalandi = true; }
    kontrol("Student maxCredits 0 reddedilir", yakalandi);

    yakalandi = false;
    try { Student hatali(3, "Ali", "u3", "p3", -5); }
    catch (const SystemException&) { yakalandi = true; }
    kontrol("Student negatif maxCredits reddedilir", yakalandi);

    cout << "Ornek cikti -> ";
    uOgr->printProperties();

    // ---------- 2. Instructor testleri ----------
    cout << endl << "--- Instructor ---" << endl;
    Instructor hoca(2001, "Mehmet Yilmaz", "myilmaz", "sifre1", "Dr.");
    User* uHoca = &hoca;

    kontrol("Instructor getID()", uHoca->getID() == 2001);
    kontrol("Instructor getTitle()", hoca.getTitle() == "Dr.");
    kontrol("Instructor polimorfik getRole()", uHoca->getRole() == "Instructor");
    kontrol("Instructor dogru giris", uHoca->checkAccount("myilmaz", "sifre1"));
    kontrol("Instructor yanlis sifre reddedilir", !uHoca->checkAccount("myilmaz", "yanlis"));

    yakalandi = false;
    try { Instructor hatali(4, "", "h1", "p1", "Dr."); }
    catch (const AuthenticationException&) { yakalandi = true; }
    kontrol("Instructor bos ad reddedilir", yakalandi);

    cout << "Ornek cikti -> ";
    uHoca->printProperties();

    // ---------- 3. Department testleri ----------
    cout << endl << "--- Department ---" << endl;
    Department dept("Bilgisayar Muhendisligi");
    kontrol("Department getName()", dept.getName() == "Bilgisayar Muhendisligi");
    kontrol("Department baslangicta bos", dept.getUsers().empty() && dept.getCourses().empty());

    yakalandi = false;
    try { dept.addUser(nullptr); }
    catch (const NotFoundException&) { yakalandi = true; }
    kontrol("addUser(nullptr) reddedilir", yakalandi);

    yakalandi = false;
    try { dept.addCourse(nullptr); }
    catch (const NotFoundException&) { yakalandi = true; }
    kontrol("addCourse(nullptr) reddedilir", yakalandi);

    Instructor* inst1 = new Instructor(1, "Ahmet Demir", "ademir", "p1", "Prof. Dr.");
    Student* stu1 = new Student(101, "Ayse Yilmaz", "ayilmaz", "1234", 15);
    dept.addUser(inst1);
    dept.addUser(stu1);
    kontrol("addUser ile 2 kullanici eklendi", dept.getUsers().size() == 2);

    // Cift ID testi (eklenmezse bellek sizintisini onlemek icin delete edilir)
    yakalandi = false;
    Student* ayniId = new Student(101, "Baska Biri", "farkli", "9999");
    try { dept.addUser(ayniId); }
    catch (const SystemException&) {
        yakalandi = true;
        delete ayniId;
    }
    kontrol("Ayni userID eklenemez", yakalandi);

    // Cift kullanici adi testi
    yakalandi = false;
    Student* ayniKadi = new Student(102, "Baska Kisi", "ayilmaz", "9999");
    try { dept.addUser(ayniKadi); }
    catch (const SystemException&) {
        yakalandi = true;
        delete ayniKadi;
    }
    kontrol("Ayni kullanici adi eklenemez", yakalandi);

    kontrol("login ogrenci basarili", dept.login("ayilmaz", "1234") == stu1);
    kontrol("login ogretim elemani basarili", dept.login("ademir", "p1") == inst1);

    yakalandi = false;
    try { dept.login("ayilmaz", "yanlis"); }
    catch (const AuthenticationException&) { yakalandi = true; }
    kontrol("login yanlis sifre reddedilir", yakalandi);

    yakalandi = false;
    try { dept.login("olmayan", "1234"); }
    catch (const AuthenticationException&) { yakalandi = true; }
    kontrol("login olmayan kullanici reddedilir", yakalandi);

    yakalandi = false;
    try { dept.findCourse(999); }
    catch (const NotFoundException&) { yakalandi = true; }
    kontrol("findCourse olmayan ders icin hata firlatir", yakalandi);

    kontrol("Kayit yokken totalCredits 0", dept.totalCredits(101) == 0);

    yakalandi = false;
    try { dept.enroll(nullptr, 101); }
    catch (const NotFoundException&) { yakalandi = true; }
    kontrol("enroll(nullptr) reddedilir", yakalandi);

    yakalandi = false;
    try { dept.enroll(stu1, 999); }
    catch (const NotFoundException&) { yakalandi = true; }
    kontrol("enroll olmayan ders ID reddedilir", yakalandi);

    cout << endl << "===== Sonuc: " << basarili << " gecti, "
         << basarisiz << " kaldi =====" << endl;

    return basarisiz == 0 ? 0 : 1;
}
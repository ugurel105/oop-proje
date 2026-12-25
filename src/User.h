// Yazar: Uye 3 (adinizi yazin)            Tarih: 18.12.2026
// Sisteme giris yapan kullanicilar icin abstract base class.
#ifndef USER_H
#define USER_H

#include <string>

using namespace std;

class Department;   // dongusel include olmasin diye ileri bildirim

class User {
private:
    int userID;             // benzersiz kimlik (ogrenciler icin ogrenci numarasi)
    string name;
    string username;
    string password;

public:
    User(int userID, const string& name,
         const string& username, const string& password);
    virtual ~User();

    int getID() const;
    const string& getName() const;
    const string& getUsername() const;

    // giris bilgileri dogruysa true
    bool checkAccount(const string& user, const string& pass) const;

    // "Student" veya "Instructor" (yalnizca ekranda gostermek icin)
    virtual string getRole() const = 0;

    // role ait menuyu gosterir ve secilen islemleri yurutur
    virtual void showMenu(Department& dept) = 0;

    virtual void printProperties() const = 0;
};

#endif

// Yazar: Uye 3 (adinizi yazin)            Tarih: 18.12.2026
// Derslere kaydolan kullanici.
#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
private:
    int maxCredits;     // donem icinde alinabilecek en yuksek toplam kredi (orn. 30)

public:
    Student(int userID, const string& name,
            const string& username, const string& password,
            int maxCredits = 30);

    int getMaxCredits() const;

    string getRole() const override;           // "Student"
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif

// Yazar: Uye 3 (adinizi yazin)            Tarih: 18.12.2026
// Ders veren kullanici. Yalnizca kendi dersleri uzerinde islem yapabilir.
#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

class Instructor : public User {
private:
    string title;  // akademik unvan (orn. "Dr.")

public:
    Instructor(int userID, const string& name,
               const string& username, const string& password,
               const string& title);

    const string& getTitle() const;

    string getRole() const override;           // "Instructor"
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif

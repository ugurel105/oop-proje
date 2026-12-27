// Yazar: Emirhan Peker            Tarih: 27.12.2026
// Sistemdeki tum kullanicilar icin temel (abstract) sinif implementasyonu.

#include "User.h"
#include "Exceptions.h"

User::User(int userID, const string& name,
           const string& username, const string& password)
    : userID(userID),
      name(name),
      username(username),
      password(password)
{
    if (name.empty() || username.empty() || password.empty()) {
        throw AuthenticationException("Ad, kullanici adi ve sifre bos olamaz.");
    }
}

// Abstract base class destructor'i polymorphism ile dogru temizlik icin virtual tanimli
User::~User() = default;

int User::getID() const {
    return userID;
}

const string& User::getName() const {
    return name;
}

const string& User::getUsername() const {
    return username;
}

bool User::checkAccount(const string& user, const string& pass) const {
    return (username == user && password == pass);
}
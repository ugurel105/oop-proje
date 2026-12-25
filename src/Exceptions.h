// Yazar: Uye 1 (adinizi yazin)            Tarih: 18.12.2026
// Projedeki tum ozel exception siniflari. Hepsi SystemException'dan turer,
// boylece main() icinde tek bir catch (const SystemException&) yeterlidir.
// Siniflar kucuk oldugu icin ayri .cpp gerektirmez (inline).
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

using namespace std;

class SystemException : public runtime_error {
public:
    explicit SystemException(const string& msg) : runtime_error(msg) {}
};

// Kural 1: ders kapasitesi doldu
class CapacityExceededException : public SystemException {
public:
    explicit CapacityExceededException(const string& msg) : SystemException(msg) {}
};

// Kural 1: ogrenci ayni derse ikinci kez kayit olamaz
class DuplicateEnrollmentException : public SystemException {
public:
    explicit DuplicateEnrollmentException(const string& msg) : SystemException(msg) {}
};

// Kural 2: ogrencinin maxCredits siniri asildi
class CreditLimitExceededException : public SystemException {
public:
    explicit CreditLimitExceededException(const string& msg) : SystemException(msg) {}
};

// Kural 3: agirlik <= 0 veya toplam agirlik 100'u asiyor / 100 degil
class InvalidWeightException : public SystemException {
public:
    explicit InvalidWeightException(const string& msg) : SystemException(msg) {}
};

// Gecersiz not (0 ile getMaxScore() disinda) veya gecersiz index
class InvalidScoreException : public SystemException {
public:
    explicit InvalidScoreException(const string& msg) : SystemException(msg) {}
};

// Kural 4: dersin durumuna uygun olmayan islem (ornegin Open degilken kayit)
class InvalidStateException : public SystemException {
public:
    explicit InvalidStateException(const string& msg) : SystemException(msg) {}
};

// Ders / ogrenci / kayit bulunamadi
class NotFoundException : public SystemException {
public:
    explicit NotFoundException(const string& msg) : SystemException(msg) {}
};

// Giris bilgileri hatali
class AuthenticationException : public SystemException {
public:
    explicit AuthenticationException(const string& msg) : SystemException(msg) {}
};

#endif

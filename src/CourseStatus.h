// Yazar: Uye 2 (adinizi yazin)            Tarih: 18.12.2026
// Dersin durumu. Yalnizca ileri gider: Open -> Grading -> Finalized
#ifndef COURSESTATUS_H
#define COURSESTATUS_H

enum class CourseStatus {
    Open,       // Acik: degerlendirme, politika ve kayit degisebilir
    Grading,    // Not girisi: yalnizca not girilebilir
    Finalized   // Kesinlesti: hicbir sey degismez
};

#endif

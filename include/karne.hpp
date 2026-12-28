#pragma once

#include <string>
#include <vector>

#include "ders_kaydi.hpp"
#include "ogrenci.hpp"

namespace okul {

    class Karne {
    public:
        explicit Karne(Ogrenci ogrenci);

        const Ogrenci& ogrenci() const { return ogrenci_; }
        const std::vector<const DersKaydi*>& kayitlar() const { return kayitlar_; }

        void kayitEkle(const DersKaydi& kayit);

        static std::string harfNotu(double ortalama);
        static double harfKatsayisi(const std::string& harf);

        double toplamKredi() const;
        double gano() const;

    private:
        Ogrenci ogrenci_;
        std::vector<const DersKaydi*> kayitlar_;
    };

}  // namespace okul
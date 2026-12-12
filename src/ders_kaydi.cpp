#include "ders_kaydi.hpp"

#include <cmath>

namespace okul {

    DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> d) {
        bilesenler_.push_back(std::move(d));  // sahiplik kaba geçer
        return *this;
    }

    double DersKaydi::ortalama() const {
        double toplam = 0;
        for (const auto& d : bilesenler_) {
            toplam += d->puan() * d->agirlik() / 100.0;  // sanal çağrı
        }
        return toplam;
    }

    double DersKaydi::agirlikToplami() const {
        double toplam = 0;
        for (const auto& d : bilesenler_) toplam += d->agirlik();
        return toplam;
    }

    bool DersKaydi::agirlikTamMi() const {
        return std::abs(agirlikToplami() - 100.0) < 1e-9;
    }

}  // namespace okul
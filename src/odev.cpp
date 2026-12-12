#include "odev.hpp"

namespace okul {

    Odev::Odev(std::string ad, double agirlik, double ham, int gecikmeGun)
        : Degerlendirme(std::move(ad), agirlik), ham_(ham), gecikmeGun_(gecikmeGun) {}

    double Odev::puan() const {
        double p = ham_ - 10.0 * gecikmeGun_;  // gün başına 10 puan
        return p < 0 ? 0 : p;
    }

    std::string Odev::tur() const { return "Ödev"; }

}  // namespace okul
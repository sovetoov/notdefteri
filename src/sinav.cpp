#include "sinav.hpp"

namespace okul {

    Sinav::Sinav(std::string ad, double agirlik, double ham)
        : Degerlendirme(std::move(ad), agirlik), ham_(ham) {}

    double Sinav::puan() const { return ham_; }

    std::string Sinav::tur() const { return "Sınav"; }

}  // namespace okul
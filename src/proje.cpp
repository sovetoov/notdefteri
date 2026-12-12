#include "proje.hpp"

namespace okul {

    Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
        : Degerlendirme(std::move(ad), agirlik), rapor_(rapor), sunum_(sunum) {}

    double Proje::puan() const { return 0.4 * rapor_ + 0.6 * sunum_; }  // rapor %40, sunum %60

    std::string Proje::tur() const { return "Proje"; }

}  // namespace okul
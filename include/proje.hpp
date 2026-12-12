#pragma once
#include "degerlendirme.hpp"

namespace okul {

    class Proje : public Degerlendirme {
    public:
        Proje(std::string ad, double agirlik, double rapor, double sunum);
        double puan() const override;
        std::string tur() const override;

    private:
        double rapor_;
        double sunum_;
    };

}  // namespace okul
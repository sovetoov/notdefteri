#pragma once
#include "degerlendirme.hpp"

namespace okul {

    class Odev : public Degerlendirme {
    public:
        Odev(std::string ad, double agirlik, double ham, int gecikmeGun);
        double puan() const override;
        std::string tur() const override;

    private:
        double ham_;
        int gecikmeGun_;
    };

}  // namespace okul
#pragma once
#include <string>
#include <utility>

namespace okul {

    class Degerlendirme {
    public:
        Degerlendirme(std::string ad, double agirlik)
            : ad_(std::move(ad)), agirlik_(agirlik) {}
        virtual ~Degerlendirme() = default;

        virtual double puan() const = 0;          // 0-100
        virtual std::string tur() const = 0;

        const std::string& ad() const { return ad_; }
        double agirlik() const { return agirlik_; }  // 40 = %40

    private:
        std::string ad_;
        double agirlik_;
    };

}  // namespace okul
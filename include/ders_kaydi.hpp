#pragma once
#include <memory>
#include <vector>

#include "degerlendirme.hpp"
#include "ders_tanimi.hpp"

namespace okul {

    class DersKaydi {
    public:
        explicit DersKaydi(std::shared_ptr<const DersTanimi> ders)
    : ders_(std::move(ders)) {}

        DersKaydi(const DersKaydi&) = delete;             // kopya yok
        DersKaydi& operator=(const DersKaydi&) = delete;
        DersKaydi(DersKaydi&&) = default;                 // taşıma var
        DersKaydi& operator=(DersKaydi&&) = default;

        // k += std::make_unique<Sinav>(...): sahiplik kaba geçer
        DersKaydi& operator+=(std::unique_ptr<Degerlendirme> d);

        double ortalama() const;
        double agirlikToplami() const;
        bool agirlikTamMi() const;  // toplam 100 mü?

        const DersTanimi& ders() const { return *ders_; }
        const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const {
            return bilesenler_;
        }

    private:
        std::shared_ptr<const DersTanimi> ders_;
        std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
    };

}  // namespace okul
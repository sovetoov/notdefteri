#pragma once

#include <memory>
#include <string>
#include <vector>

#include "ders_kaydi.hpp"
#include "ders_tanimi.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

namespace okul {

    class NotDefteri {
    public:
        NotDefteri() = default;

        NotDefteri(const NotDefteri&) = delete;
        NotDefteri& operator=(const NotDefteri&) = delete;

        bool ogrenciEkle(const Ogrenci& ogrenci);
        bool dersTanimla(std::shared_ptr<const DersTanimi> ders);
        bool derseKaydet(const std::string& ogrenciNo, const std::string& dersKodu);

        DersKaydi* kayitBul(const std::string& ogrenciNo, const std::string& dersKodu);
        const Ogrenci* ogrenciBul(const std::string& ogrenciNo) const;
        std::shared_ptr<const DersTanimi> dersBul(const std::string& dersKodu) const;

        Karne karneOlustur(const std::string& ogrenciNo) const;

        void ornekVeriEkle();

        const Liste<Ogrenci>& ogrenciler() const noexcept { return ogrenciler_; }
        const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const noexcept {
            return dersler_;
        }

    private:
        struct KayitGirdisi {
            std::string ogrenciNo;
            DersKaydi kayit;
        };

        Liste<Ogrenci> ogrenciler_;
        std::vector<std::shared_ptr<const DersTanimi>> dersler_;
        std::vector<KayitGirdisi> kayitlar_;
    };

} // namespace okul
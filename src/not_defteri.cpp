#include "not_defteri.hpp"

#include <utility>

#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

namespace okul {

bool NotDefteri::ogrenciEkle(const Ogrenci& ogrenci) {
    if (!ogrenci.gecerliMi()) {
        return false;
    }
    if (ogrenciBul(ogrenci.no()) != nullptr) {
        return false;
    }
    ogrenciler_.ekleSona(ogrenci);
    return true;
}

bool NotDefteri::dersTanimla(std::shared_ptr<const DersTanimi> ders) {
    if (!ders || ders->kod.empty() || ders->kredi <= 0) {
        return false;
    }
    if (dersBul(ders->kod) != nullptr) {
        return false;
    }
    dersler_.push_back(std::move(ders));
    return true;
}

bool NotDefteri::derseKaydet(const std::string& ogrenciNo, const std::string& dersKodu) {
    if (ogrenciBul(ogrenciNo) == nullptr) {
        return false;
    }
    auto ders = dersBul(dersKodu);
    if (!ders) {
        return false;
    }
    if (kayitBul(ogrenciNo, dersKodu) != nullptr) {
        return false;
    }
    kayitlar_.push_back(KayitGirdisi{ogrenciNo, DersKaydi(std::move(ders))});
    return true;
}

DersKaydi* NotDefteri::kayitBul(const std::string& ogrenciNo, const std::string& dersKodu) {
    for (auto& gird : kayitlar_) {
        if (gird.ogrenciNo == ogrenciNo && gird.kayit.ders().kod == dersKodu) {
            return &gird.kayit;
        }
    }
    return nullptr;
}

const Ogrenci* NotDefteri::ogrenciBul(const std::string& ogrenciNo) const {
    for (const auto& ogr : ogrenciler_) {
        if (ogr.no() == ogrenciNo) {
            return &ogr;
        }
    }
    return nullptr;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& dersKodu) const {
    for (const auto& d : dersler_) {
        if (d && d->kod == dersKodu) {
            return d;
        }
    }
    return nullptr;
}

Karne NotDefteri::karneOlustur(const std::string& ogrenciNo) const {
    const Ogrenci* ogr = ogrenciBul(ogrenciNo);
    Ogrenci temel = ogr ? *ogr : Ogrenci{"000000000", "Bilinmeyen", "Ogrenci"};
    Karne karne(temel);

    for (const auto& gird : kayitlar_) {
        if (gird.ogrenciNo == ogrenciNo) {
            karne.kayitEkle(gird.kayit);
        }
    }
    return karne;
}

void NotDefteri::ornekVeriEkle() {
    Ogrenci ogr{"202612345", "Ayse", "Yilmaz"};
    ogrenciEkle(ogr);

    auto ders = std::make_shared<const DersTanimi>(
        DersTanimi{"BILB2001", "Yazilim Gelistirme I", 5});
    dersTanimla(ders);

    if (derseKaydet("202612345", "BILB2001")) {
        DersKaydi* kayit = kayitBul("202612345", "BILB2001");
        if (kayit) {
            *kayit += std::make_unique<Sinav>("Ara Sinav", 40.0, 78.0);
            *kayit += std::make_unique<Odev>("Lab Odevleri", 20.0, 90.0, 1);
            *kayit += std::make_unique<Proje>("Donem Projesi", 40.0, 85.0, 90.0);
        }
    }
}

} // namespace okul
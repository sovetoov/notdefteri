#include "karne.hpp"

namespace okul {

    Karne::Karne(Ogrenci ogrenci) : ogrenci_(std::move(ogrenci)) {}

    void Karne::kayitEkle(const DersKaydi& kayit) {
        kayitlar_.push_back(&kayit);
    }

    std::string Karne::harfNotu(double ortalama) {
        if (ortalama >= 90.0) return "AA";
        if (ortalama >= 85.0) return "BA";
        if (ortalama >= 80.0) return "BB";
        if (ortalama >= 75.0) return "CB";
        if (ortalama >= 70.0) return "CC";
        if (ortalama >= 65.0) return "DC";
        if (ortalama >= 60.0) return "DD";
        if (ortalama >= 50.0) return "FD";
        return "FF";
    }

    double Karne::harfKatsayisi(const std::string& harf) {
        if (harf == "AA") return 4.0;
        if (harf == "BA") return 3.5;
        if (harf == "BB") return 3.0;
        if (harf == "CB") return 2.5;
        if (harf == "CC") return 2.0;
        if (harf == "DC") return 1.5;
        if (harf == "DD") return 1.0;
        if (harf == "FD") return 0.5;
        return 0.0;
    }

    double Karne::toplamKredi() const {
        double toplam = 0.0;
        for (const DersKaydi* k : kayitlar_) {
            if (!k) continue;
            toplam += k->ders().kredi;
        }
        return toplam;
    }

    double Karne::gano() const {
        double agirlikliPuan = 0.0;
        double krediler = 0.0;

        for (const DersKaydi* k : kayitlar_) {
            if (!k) continue;
            const double kredi = k->ders().kredi;
            const double ort = k->ortalama();
            const double katsayi = harfKatsayisi(harfNotu(ort));
            agirlikliPuan += katsayi * kredi;
            krediler += kredi;
        }

        if (krediler <= 0.0) {
            return 0.0;
        }
        return agirlikliPuan / krediler;
    }

}  // namespace okul
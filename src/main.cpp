#include <iostream>
#include <limits>
#include <memory>
#include <string>

#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

namespace {

int tamSayiOku(const char* mesaj) {
    int deger = 0;
    std::cout << mesaj;
    while (!(std::cin >> deger)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Lutfen bir sayi girin: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return deger;
}

double ondalikOku(const char* mesaj) {
    double deger = 0.0;
    std::cout << mesaj;
    while (!(std::cin >> deger)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Lutfen gecerli bir sayi girin: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return deger;
}

std::string satirOku(const char* mesaj) {
    std::string s;
    std::cout << mesaj;
    std::getline(std::cin, s);
    return s;
}

void menuyuYazdir() {
    std::cout << "\n====== NotDefteri ======\n"
              << "1) Ogrenci ekle\n"
              << "2) Ders tanimla\n"
              << "3) Derse kaydet\n"
              << "4) Not gir\n"
              << "5) Karne goster\n"
              << "6) Ders raporu\n"
              << "7) Ornek veri yukle\n"
              << "0) Cikis\n"
              << "Seciminiz: ";
}

void ogrenciEkleMenusu(okul::NotDefteri& defter) {
    const std::string no = satirOku("Ogrenci no: ");
    const std::string ad = satirOku("Ad: ");
    const std::string soyad = satirOku("Soyad: ");

    if (defter.ogrenciEkle(okul::Ogrenci{no, ad, soyad})) {
        std::cout << "Ogrenci eklendi.\n";
    } else {
        std::cout << "Ogrenci eklenemedi (gecersiz veya kayitli).\n";
    }
}

void dersTanimlaMenusu(okul::NotDefteri& defter) {
    const std::string kod = satirOku("Ders kodu: ");
    const std::string ad = satirOku("Ders adi: ");
    const int kredi = tamSayiOku("Kredi: ");

    auto ders = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{kod, ad, kredi});

    if (defter.dersTanimla(ders)) {
        std::cout << "Ders tanimlandi.\n";
    } else {
        std::cout << "Ders tanimlanamadi.\n";
    }
}

void derseKaydetMenusu(okul::NotDefteri& defter) {
    const std::string no = satirOku("Ogrenci no: ");
    const std::string kod = satirOku("Ders kodu: ");

    if (defter.derseKaydet(no, kod)) {
        std::cout << "Kayit olusturuldu.\n";
    } else {
        std::cout << "Kayit basarisiz (ogrenci/ders yok veya zaten kayitli).\n";
    }
}

void notGirMenusu(okul::NotDefteri& defter) {
    const std::string no = satirOku("Ogrenci no: ");
    const std::string kod = satirOku("Ders kodu: ");

    okul::DersKaydi* kayit = defter.kayitBul(no, kod);
    if (!kayit) {
        std::cout << "Ders kaydi bulunamadi.\n";
        return;
    }

    const int tur = tamSayiOku("Tur (1: Sinav, 2: Odev, 3: Proje): ");
    const std::string ad = satirOku("Degerlendirme adi: ");
    const double agirlik = ondalikOku("Agirlik (or. 40): ");

    if (tur == 1) {
        const double puan = ondalikOku("Puan (0-100): ");
        *kayit += std::make_unique<okul::Sinav>(ad, agirlik, puan);
    } else if (tur == 2) {
        const double ham = ondalikOku("Ham puan (0-100): ");
        const int gecikme = tamSayiOku("Gecikme gunu: ");
        *kayit += std::make_unique<okul::Odev>(ad, agirlik, ham, gecikme);
    } else if (tur == 3) {
        const double rapor = ondalikOku("Rapor puani: ");
        const double sunum = ondalikOku("Sunum puani: ");
        *kayit += std::make_unique<okul::Proje>(ad, agirlik, rapor, sunum);
    } else {
        std::cout << "Gecersiz tur.\n";
        return;
    }
    std::cout << "Not eklendi.\n";
}

void karneGosterMenusu(const okul::NotDefteri& defter) {
    const std::string no = satirOku("Ogrenci no: ");
    if (defter.ogrenciBul(no) == nullptr) {
        std::cout << "Ogrenci bulunamadi.\n";
        return;
    }
    auto karne = defter.karneOlustur(no);
    std::cout << "--- Karne: " << karne.ogrenci() << " ---\n"
              << "GANO: " << karne.gano() << "\n";
}

void dersRaporuMenusu(const okul::NotDefteri& defter) {
    const std::string kod = satirOku("Rapor icin ders kodu: ");
    auto ders = defter.dersBul(kod);
    if (!ders) {
        std::cout << "Ders bulunamadi.\n";
        return;
    }
    std::cout << "Ders: " << kod << " - rapor hazir (NotDefteri ozeti baglanacak).\n";
}

} // namespace

int main() {
    okul::NotDefteri defter;

    while (true) {
        menuyuYazdir();
        const int secim = tamSayiOku("");

        switch (secim) {
            case 0:
                return 0;
            case 1:
                ogrenciEkleMenusu(defter);
                break;
            case 2:
                dersTanimlaMenusu(defter);
                break;
            case 3:
                derseKaydetMenusu(defter);
                break;
            case 4:
                notGirMenusu(defter);
                break;
            case 5:
                karneGosterMenusu(defter);
                break;
            case 6:
                dersRaporuMenusu(defter);
                break;
            case 7:
                defter.ornekVeriEkle();
                std::cout << "Ornek veri yuklendi.\n";
                break;
            default:
                std::cout << "Gecersiz secim.\n";
                break;
        }
    }
}
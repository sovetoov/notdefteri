#include <cassert>
#include <iostream>
#include <sstream>

#include "ogrenci.hpp"
#include <cmath>
#include <memory>

#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"
#include <type_traits>

#include "ders_kaydi.hpp"
#include <cassert>
#include <utility>
#include <vector>

#include "liste.hpp"
#include "ogrenci.hpp"

static void testListeOgrenci() {
    using okul::Liste;
    using okul::Ogrenci;

    Liste<Ogrenci> bos;
    assert(bos.bosMu());
    assert(bos.boyut() == 0);

    std::size_t sayac = 0;
    for (const auto& o : bos) {
        (void)o;
        ++sayac;
    }
    assert(sayac == 0);

    Liste<Ogrenci> liste;
    Ogrenci o1{"202612345", "Ayse", "Yilmaz"};
    Ogrenci o2{"202612346", "Ali", "Demir"};
    Ogrenci o3{"202612347", "Zeynep", "Kaya"};

    liste.ekleSona(o1);
    assert(!liste.bosMu());
    assert(liste.boyut() == 1);

    liste.ekleSona(o2);
    liste.ekleSona(o3);
    assert(liste.boyut() == 3);

    std::vector<Ogrenci> okunan;
    for (const auto& o : liste) {
        okunan.push_back(o);
    }
    assert(okunan.size() == 3);
    assert(okunan[0] == o1);
    assert(okunan[1] == o2);
    assert(okunan[2] == o3);

    Liste<Ogrenci> tasinan = std::move(liste);
    assert(tasinan.boyut() == 3);
    assert(liste.bosMu());
}

using okul::Ogrenci;
static bool yakin(double a, double b) { return std::abs(a - b) < 1e-9; }

static void testDegerlendirme() {
    using namespace okul;

    assert(yakin(Sinav("Ara Sınav", 40, 78).puan(), 78));
    assert(yakin(Odev("Lab", 20, 90, 1).puan(), 80));    // 1 gün gecikme: -10
    assert(yakin(Odev("Lab", 20, 90, 0).puan(), 90));    // gecikme yok
    assert(yakin(Odev("Lab", 20, 15, 3).puan(), 0));     // negatife düşmez
    assert(yakin(Proje("Dönem", 40, 85, 90).puan(), 88)); // 0.4*85 + 0.6*90

    // çokbiçimlilik: taban işaretçisi üzerinden doğru kural çalışır
    std::unique_ptr<Degerlendirme> d = std::make_unique<Odev>("Lab", 20, 90, 1);
    assert(yakin(d->puan(), 80));
    assert(d->tur() == "Ödev");
    assert(yakin(d->agirlik(), 20));
}
static void testDersKaydi() {
    using namespace okul;

    auto yg = std::make_shared<const DersTanimi>(
        DersTanimi{"BILB2001", "Yazılım Geliştirme I", 5});

    // boş kayıt: ortalama 0 (sınır durumu)
    DersKaydi bos(yg);
    assert(yakin(bos.ortalama(), 0));
    assert(!bos.agirlikTamMi());  // toplam 0

    // örnek oturum: 78*0.4 + 80*0.2 + 88*0.4 = 82.4
    DersKaydi k(yg);
    k += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    k += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    k += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);
    assert(yakin(k.ortalama(), 82.4));
    assert(yakin(k.agirlikToplami(), 100));
    assert(k.agirlikTamMi());
    assert(k.bilesenler().size() == 3);
    assert(k.ders().kredi == 5);

    // ağırlık toplamı 100 değil
    DersKaydi eksik(yg);
    eksik += std::make_unique<Sinav>("Final", 50, 60);
    assert(!eksik.agirlikTamMi());

    // shared_ptr: tanım paylaşılır, kopyalanmaz
    assert(yg.use_count() == 4);  // yg + bos + k + eksik
    {
        DersKaydi baska(yg);
        assert(yg.use_count() == 5);
        assert(&baska.ders() == &k.ders());  // aynı nesne
    }
    assert(yg.use_count() == 4);

    // unique_ptr yüzünden kayıt kopyalanamaz, taşınabilir
    static_assert(!std::is_copy_constructible_v<DersKaydi>);
    static_assert(std::is_move_constructible_v<DersKaydi>);
}
int main() {

    // doğrulama
    assert(Ogrenci("202612345", "Ayşe", "Yılmaz").gecerliMi());
    assert(!Ogrenci("12", "", "Yılmaz").gecerliMi());          // короткий номер, пустое имя
    assert(!Ogrenci("20261234a", "Ayşe", "Yılmaz").gecerliMi()); // буква в номере
    assert(!Ogrenci("2026123456", "Ayşe", "Yılmaz").gecerliMi()); // 10 цифр
    assert(!Ogrenci("202612345", "", "Yılmaz").gecerliMi());   // пустое имя

    // karşılaştırma: sadece numara
    Ogrenci a("202612345", "Ayşe", "Yılmaz");
    Ogrenci b("202612345", "Başka", "Kişi");
    Ogrenci c("202612346", "Mehmet", "Kaya");
    assert(a == b);
    assert(a < c);

    // yazdırma
    std::ostringstream ss;
    ss << a;
    assert(ss.str() == "Ayşe Yılmaz (202612345)");
    testDegerlendirme();
    testDersKaydi();
    std::cout << "Tüm testler geçti\n";
    testListeOgrenci();
}
#include "ogrenci.hpp"

#include <algorithm>
#include <cctype>
#include <ostream>
#include <utility>

namespace okul {

    Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad)
        : no_(std::move(no)), ad_(std::move(ad)), soyad_(std::move(soyad)) {}

    bool Ogrenci::gecerliMi() const {
        bool dokuzRakam = no_.size() == 9 &&
            std::all_of(no_.begin(), no_.end(),
                        [](unsigned char c) { return std::isdigit(c) != 0; });
        return dokuzRakam && !ad_.empty();
    }

    std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
        return os << o.ad_ << ' ' << o.soyad_ << " (" << o.no_ << ')';
    }

}  // namespace okul
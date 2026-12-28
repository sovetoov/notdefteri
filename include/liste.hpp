#pragma once

#include <cstddef>
#include <iterator>
#include <memory>
#include <utility>

namespace okul {

template <typename T>
class Liste {
private:
    struct Dugum {
        T veri;
        std::unique_ptr<Dugum> sonraki;

        explicit Dugum(T v) : veri(std::move(v)) {}
    };

public:
    template <bool IsConst>
    class Yineleyici {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = std::conditional_t<IsConst, const T*, T*>;
        using reference = std::conditional_t<IsConst, const T&, T&>;

        using DugumPtr = std::conditional_t<IsConst, const Dugum*, Dugum*>;

        explicit Yineleyici(DugumPtr dugum = nullptr) : dugum_(dugum) {}

        reference operator*() const { return dugum_->veri; }
        pointer operator->() const { return &dugum_->veri; }

        Yineleyici& operator++() {
            if (dugum_) {
                dugum_ = dugum_->sonraki.get();
            }
            return *this;
        }

        Yineleyici operator++(int) {
            Yineleyici onceki = *this;
            ++(*this);
            return onceki;
        }

        friend bool operator==(const Yineleyici& a, const Yineleyici& b) {
            return a.dugum_ == b.dugum_;
        }

        friend bool operator!=(const Yineleyici& a, const Yineleyici& b) {
            return !(a == b);
        }

    private:
        DugumPtr dugum_ = nullptr;
    };

    using iterator = Yineleyici<false>;
    using const_iterator = Yineleyici<true>;
    Liste()=default;
    Liste(Liste&& other) noexcept
        : bas_(std::move(other.bas_))
        , son_(other.son_)
        , boyut_(other.boyut_) {
        other.son_ = nullptr;
        other.boyut_ = 0;
    }

    Liste& operator=(Liste&& other) noexcept {
        if (this != &other) {
            bas_ = std::move(other.bas_);
            son_ = other.son_;
            boyut_ = other.boyut_;
            other.son_ = nullptr;
            other.boyut_ = 0;
        }
        return *this;
    }

    void ekleSona(T deger) {
        auto yeni = std::make_unique<Dugum>(std::move(deger));
        Dugum* ham = yeni.get();

        if (!bas_) {
            bas_ = std::move(yeni);
            son_ = ham;
        } else {
            son_->sonraki = std::move(yeni);
            son_ = ham;
        }
        ++boyut_;
    }

    std::size_t boyut() const noexcept { return boyut_; }
    bool bosMu() const noexcept { return boyut_ == 0; }

    iterator begin() noexcept { return iterator(bas_.get()); }
    iterator end() noexcept { return iterator(nullptr); }

    const_iterator begin() const noexcept { return const_iterator(bas_.get()); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }

    const_iterator cbegin() const noexcept { return const_iterator(bas_.get()); }
    const_iterator cend() const noexcept { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr; // невладеющий указатель на хвост для O(1)
    std::size_t boyut_ = 0;
};

template <typename T>
using ListeYineleyici = typename Liste<T>::iterator;

} // namespace okul
#ifndef MISSOES_ACERVO_MISSOES_HPP
#define MISSOES_ACERVO_MISSOES_HPP

#include "missoes/missao.hpp"

#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <ostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace missoes {

template <typename T>
class Acervo final : private std::vector<T> {
private:
    static_assert(!std::is_pointer_v<T>,
                  "Acervo nao aceita ponteiro cru porque precisa expressar a posse do item");
    static_assert(std::is_move_constructible_v<T>,
                  "Acervo exige itens moveis para transferi-los sem copias desnecessarias");

    using Container = std::vector<T>;

public:
    using Container::empty;
    using Container::size;

    Acervo& operator+=(T item) {
        this->push_back(std::move(item));
        return *this;
    }

    std::optional<std::reference_wrapper<const T>> ultimo() const noexcept {
        if (this->empty()) {
            return std::nullopt;
        }
        return std::cref(this->back());
    }

    std::string descreverUltimo() const {
        if (this->empty()) {
            return "acervo vazio";
        }

        if constexpr (std::is_same_v<T, std::unique_ptr<Missao>>) {
            return this->back()->descricao();
        } else {
            return this->back();
        }
    }

    void exibir(std::ostream& saida) const {
        for (const auto& item : *this) {
            if constexpr (std::is_same_v<T, std::unique_ptr<Missao>>) {
                saida << "  " << *item << '\n';
            } else {
                saida << "  " << item << '\n';
            }
        }
    }
};

using AcervoMissoes = Acervo<std::unique_ptr<Missao>>;
using DiarioOperacional = Acervo<std::string>;

}  // namespace missoes

#endif


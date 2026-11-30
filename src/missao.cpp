#include "missoes/missao.hpp"

#include <ostream>
#include <utility>

namespace missoes {

Missao::Missao(std::string nome, const int duracao_dias)
    : nome_(std::move(nome)), duracao_dias_(duracao_dias) {}

std::string Missao::descricao() const {
    return tipo() + " " + nome_ + " | " + objetivo() + " | duracao=" +
           std::to_string(duracao_dias_) + " dias";
}

const std::string& Missao::nome() const noexcept {
    return nome_;
}

int Missao::duracaoDias() const noexcept {
    return duracao_dias_;
}

std::ostream& operator<<(std::ostream& saida, const Missao& missao) {
    return saida << missao.descricao();
}

}  // namespace missoes


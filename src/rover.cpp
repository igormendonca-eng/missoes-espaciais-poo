#include "missoes/rover.hpp"

#include <utility>

namespace missoes {

Rover::Rover(std::string nome, const int duracao_dias, std::string regiao)
    : Missao(std::move(nome), duracao_dias), regiao_(std::move(regiao)) {}

std::string Rover::tipo() const {
    return "Rover";
}

std::string Rover::objetivo() const {
    return "mapear a regiao " + regiao_;
}

}  // namespace missoes


#include "missoes/rover.hpp"

#include <utility>

namespace missoes {

int Rover::vivos_ = 0;
int Rover::criados_ = 0;

Rover::Rover(std::string nome, const int duracao_dias, std::string regiao)
    : Missao(std::move(nome), duracao_dias), regiao_(std::move(regiao)) {
    ++vivos_;
    ++criados_;
}

Rover::~Rover() {
    --vivos_;
}

std::string Rover::tipo() const {
    return "Rover";
}

std::string Rover::objetivo() const {
    return "mapear a regiao " + regiao_;
}

int Rover::vivos() noexcept {
    return vivos_;
}

int Rover::criados() noexcept {
    return criados_;
}

}  // namespace missoes


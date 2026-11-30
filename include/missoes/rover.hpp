#ifndef MISSOES_ROVER_HPP
#define MISSOES_ROVER_HPP

#include "missoes/missao.hpp"

#include <string>

namespace missoes {

class Rover final : public Missao {
public:
    Rover(std::string nome, int duracao_dias, std::string regiao);
    ~Rover() override;

    std::string tipo() const override;
    std::string objetivo() const override;

    static int vivos() noexcept;
    static int criados() noexcept;

private:
    std::string regiao_;
    static int vivos_;
    static int criados_;
};

}  // namespace missoes

#endif


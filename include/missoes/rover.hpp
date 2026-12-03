#ifndef MISSOES_ROVER_HPP
#define MISSOES_ROVER_HPP

#include "missoes/contador_instancias.hpp"
#include "missoes/missao.hpp"

#include <string>

namespace missoes {

class Rover final : public Missao, public ContadorInstancias<Rover> {
public:
    Rover(std::string nome, int duracao_dias, std::string regiao);

    std::string tipo() const override;
    std::string objetivo() const override;

private:
    std::string regiao_;
};

}  // namespace missoes

#endif


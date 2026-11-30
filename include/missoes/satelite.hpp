#ifndef MISSOES_SATELITE_HPP
#define MISSOES_SATELITE_HPP

#include "missoes/missao.hpp"

#include <string>

namespace missoes {

class Satelite final : public Missao {
public:
    Satelite(std::string nome, int duracao_dias, double altitude_km);

    std::string tipo() const override;
    std::string objetivo() const override;

private:
    double altitude_km_;
};

}  // namespace missoes

#endif


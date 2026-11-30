#ifndef MISSOES_SONDA_HPP
#define MISSOES_SONDA_HPP

#include "missoes/missao.hpp"
#include "missoes/telemetria.hpp"

#include <string>

namespace missoes {

class Sonda final : public Missao, public Telemetria {
public:
    Sonda(std::string nome, int duracao_dias, std::string destino, bool sinal_ativo);

    std::string tipo() const override;
    std::string objetivo() const override;
    std::string enviarTelemetria() const override;
    bool possuiSinal() const noexcept override;

private:
    std::string destino_;
    bool sinal_ativo_;
};

}  // namespace missoes

#endif


#include "missoes/sonda.hpp"

#include <utility>

namespace missoes {

Sonda::Sonda(std::string nome, const int duracao_dias, std::string destino,
             const bool sinal_ativo)
    : Missao(std::move(nome), duracao_dias),
      destino_(std::move(destino)),
      sinal_ativo_(sinal_ativo) {}

std::string Sonda::tipo() const {
    return "Sonda";
}

std::string Sonda::objetivo() const {
    return "investigar " + destino_;
}

std::string Sonda::enviarTelemetria() const {
    return sinal_ativo_ ? "telemetria recebida de " + destino_
                        : "sinal indisponivel em " + destino_;
}

bool Sonda::possuiSinal() const noexcept {
    return sinal_ativo_;
}

}  // namespace missoes


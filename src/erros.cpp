#include "missoes/erros.hpp"

#include <cctype>
#include <limits>
#include <string>

namespace missoes {

std::string_view descrever(const MotivoDuracao motivo) noexcept {
    switch (motivo) {
        case MotivoDuracao::entrada_vazia:
            return "a duracao nao foi informada";
        case MotivoDuracao::formato_invalido:
            return "a duracao deve conter apenas algarismos";
        case MotivoDuracao::duracao_zero:
            return "a duracao deve ser maior que zero";
        case MotivoDuracao::limite_excedido:
            return "a duracao excede o limite operacional";
    }
    return "motivo desconhecido";
}

DadosMissaoInvalidos::DadosMissaoInvalidos(const MotivoDuracao motivo)
    : ErroMissao(std::string("dados da missao invalidos: ") +
                 std::string(descrever(motivo))),
      motivo_(motivo) {}

MotivoDuracao DadosMissaoInvalidos::motivo() const noexcept {
    return motivo_;
}

RecursoMissaoIndisponivel::RecursoMissaoIndisponivel(const int codigo_recurso)
    : ErroMissao("recurso de telemetria indisponivel"),
      codigo_recurso_(codigo_recurso) {}

int RecursoMissaoIndisponivel::codigoRecurso() const noexcept {
    return codigo_recurso_;
}

ResultadoDuracao interpretarDuracao(const std::string_view entrada) noexcept {
    if (entrada.empty()) {
        return MotivoDuracao::entrada_vazia;
    }

    int valor = 0;
    for (const char caractere : entrada) {
        const auto codigo = static_cast<unsigned char>(caractere);
        if (std::isdigit(codigo) == 0) {
            return MotivoDuracao::formato_invalido;
        }
        const int digito = caractere - '0';
        if (valor > (std::numeric_limits<int>::max() - digito) / 10) {
            return MotivoDuracao::limite_excedido;
        }
        valor = valor * 10 + digito;
    }

    if (valor == 0) {
        return MotivoDuracao::duracao_zero;
    }
    if (valor > 3650) {
        return MotivoDuracao::limite_excedido;
    }
    return valor;
}

int exigirDuracao(const std::string_view entrada) {
    const ResultadoDuracao resultado = interpretarDuracao(entrada);
    if (const auto* valor = std::get_if<int>(&resultado)) {
        return *valor;
    }
    throw DadosMissaoInvalidos(std::get<MotivoDuracao>(resultado));
}

void exigirCanalTelemetria(const int codigo_recurso, const bool disponivel) {
    if (!disponivel) {
        throw RecursoMissaoIndisponivel(codigo_recurso);
    }
}

}  // namespace missoes

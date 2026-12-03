#ifndef MISSOES_ERROS_HPP
#define MISSOES_ERROS_HPP

#include <stdexcept>
#include <string_view>
#include <variant>

namespace missoes {

enum class MotivoDuracao {
    entrada_vazia,
    formato_invalido,
    duracao_zero,
    limite_excedido
};

std::string_view descrever(MotivoDuracao motivo) noexcept;

class ErroMissao : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class DadosMissaoInvalidos final : public ErroMissao {
public:
    explicit DadosMissaoInvalidos(MotivoDuracao motivo);
    MotivoDuracao motivo() const noexcept;

private:
    MotivoDuracao motivo_;
};

class RecursoMissaoIndisponivel final : public ErroMissao {
public:
    explicit RecursoMissaoIndisponivel(int codigo_recurso);
    int codigoRecurso() const noexcept;

private:
    int codigo_recurso_;
};

using ResultadoDuracao = std::variant<int, MotivoDuracao>;

ResultadoDuracao interpretarDuracao(std::string_view entrada) noexcept;
int exigirDuracao(std::string_view entrada);
void exigirCanalTelemetria(int codigo_recurso, bool disponivel);

}  // namespace missoes

#endif

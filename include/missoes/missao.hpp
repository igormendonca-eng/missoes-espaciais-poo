#ifndef MISSOES_MISSAO_HPP
#define MISSOES_MISSAO_HPP

#include <iosfwd>
#include <string>

namespace missoes {

class Missao {
public:
    Missao(std::string nome, int duracao_dias);
    virtual ~Missao() = default;

    Missao(const Missao&) = delete;
    Missao& operator=(const Missao&) = delete;

    virtual std::string tipo() const = 0;
    virtual std::string objetivo() const = 0;

    std::string descricao() const;
    const std::string& nome() const noexcept;
    int duracaoDias() const noexcept;

private:
    std::string nome_;
    int duracao_dias_;
};

std::ostream& operator<<(std::ostream& saida, const Missao& missao);

}  // namespace missoes

#endif


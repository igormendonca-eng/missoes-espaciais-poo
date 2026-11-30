#ifndef MISSOES_ACERVO_MISSOES_HPP
#define MISSOES_ACERVO_MISSOES_HPP

#include "missoes/missao.hpp"

#include <cstddef>
#include <memory>
#include <ostream>
#include <vector>

namespace missoes {

class AcervoMissoes final : private std::vector<std::unique_ptr<Missao>> {
private:
    using Container = std::vector<std::unique_ptr<Missao>>;

public:
    using Container::empty;
    using Container::size;

    AcervoMissoes& operator+=(std::unique_ptr<Missao> missao);
    void exibir(std::ostream& saida) const;
};

}  // namespace missoes

#endif


#include "missoes/acervo_missoes.hpp"

#include <utility>

namespace missoes {

AcervoMissoes& AcervoMissoes::operator+=(std::unique_ptr<Missao> missao) {
    push_back(std::move(missao));
    return *this;
}

void AcervoMissoes::exibir(std::ostream& saida) const {
    for (const auto& missao : *this) {
        saida << "  " << *missao << '\n';
    }
}

}  // namespace missoes


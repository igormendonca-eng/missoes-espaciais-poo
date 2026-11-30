#include "missoes/acervo_missoes.hpp"
#include "missoes/contrato.hpp"
#include "missoes/rover.hpp"
#include "missoes/satelite.hpp"
#include "missoes/sonda.hpp"

#include <iostream>
#include <memory>

int main() {
    using missoes::AcervoMissoes;
    using missoes::Rover;
    using missoes::Satelite;
    using missoes::Sonda;

    std::cout << "=== 1. o acervo polimorfico ===\n";
    {
        AcervoMissoes acervo;
        acervo += std::make_unique<Sonda>("Aurora", 730, "Europa", true);
        acervo += std::make_unique<Rover>("Horizonte", 420, "Cratera Jezero");
        acervo += std::make_unique<Satelite>("Sentinela", 1825, 550.0);
        acervo.exibir(std::cout);
    }

    std::cout << "\n=== 2. os operadores ===\n";
    AcervoMissoes selecao;
    selecao += std::make_unique<Satelite>("Atlas", 365, 700.0);
    selecao.exibir(std::cout);

    std::cout << "\n=== 3. os contadores ===\n";
    {
        auto rover_a = std::make_unique<Rover>("Ares", 300, "Valles Marineris");
        auto rover_b = std::make_unique<Rover>("Gaia", 180, "Planicie Utopia");
        std::cout << "  dentro do escopo: vivos=" << Rover::vivos()
                  << " criados=" << Rover::criados() << '\n';
    }
    std::cout << "  depois do escopo: vivos=" << Rover::vivos() << '\n';
    std::cout << "vivos=" << Rover::vivos() << '\n';
}


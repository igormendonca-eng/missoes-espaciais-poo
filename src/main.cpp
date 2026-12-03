#include "missoes/acervo_missoes.hpp"
#include "missoes/contrato.hpp"
#include "missoes/erros.hpp"
#include "missoes/rover.hpp"
#include "missoes/satelite.hpp"
#include "missoes/sonda.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <variant>

namespace {

void mostrarDuracao(const std::string& entrada) {
    const missoes::ResultadoDuracao resultado = missoes::interpretarDuracao(entrada);
    std::cout << "  entrada='" << entrada << "': ";
    if (const auto* valor = std::get_if<int>(&resultado)) {
        std::cout << *valor << " dias\n";
    } else {
        std::cout << missoes::descrever(std::get<missoes::MotivoDuracao>(resultado))
                  << '\n';
    }
}

}  // namespace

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
    {
        AcervoMissoes selecao;
        selecao += std::make_unique<Satelite>("Atlas", 365, 700.0);
        selecao.exibir(std::cout);
    }

    std::cout << "\n=== 3. os contadores ===\n";
    {
        auto rover_a = std::make_unique<Rover>("Ares", 300, "Valles Marineris");
        auto rover_b = std::make_unique<Rover>("Gaia", 180, "Planicie Utopia");
        std::cout << "  Rover: vivos=" << Rover::vivos()
                  << " criados=" << Rover::criados() << '\n';
    }

    std::cout << "\n=== 4. os templates ===\n";
    missoes::DiarioOperacional diario;
    diario += "janela de lancamento confirmada";
    diario += "telemetria recebida";
    std::cout << "  ultimo registro: " << diario.descreverUltimo() << '\n';
    {
        AcervoMissoes acervo_template;
        acervo_template += std::make_unique<Satelite>("Atlas", 365, 700.0);
        std::cout << "  ultima missao: " << acervo_template.descreverUltimo() << '\n';
        auto satelite = std::make_unique<Satelite>("Orion", 500, 620.0);
        std::cout << "  Rover: vivos=" << Rover::vivos()
                  << " criados=" << Rover::criados() << '\n';
        std::cout << "  Satelite: vivos=" << Satelite::vivos()
                  << " criados=" << Satelite::criados() << '\n';
    }

    std::cout << "\n=== 5. os erros ===\n";
    mostrarDuracao("720");
    mostrarDuracao("");
    mostrarDuracao("12x");
    mostrarDuracao("5000");

    missoes::DiarioOperacional diario_vazio;
    const auto ultimo = diario_vazio.ultimo();
    std::cout << "  diario vazio: " << (ultimo ? "registro encontrado" : "nullopt")
              << '\n';

    const std::string entrada_ruim = "12x";
    const auto resposta = missoes::interpretarDuracao(entrada_ruim);
    std::cout << "  interpretar '" << entrada_ruim << "': "
              << missoes::descrever(std::get<missoes::MotivoDuracao>(resposta)) << '\n';
    try {
        static_cast<void>(missoes::exigirDuracao(entrada_ruim));
    } catch (const missoes::DadosMissaoInvalidos& erro) {
        std::cout << "  exigir '" << entrada_ruim << "': excecao: " << erro.what()
                  << '\n';
    }

    try {
        missoes::exigirCanalTelemetria(404, false);
    } catch (const missoes::RecursoMissaoIndisponivel& erro) {
        std::cout << "  telemetria: recurso " << erro.codigoRecurso()
                  << " indisponivel\n";
    }

    const int vivos = Rover::vivos() + Satelite::vivos();
    std::cout << "vivos=" << vivos << '\n';
}


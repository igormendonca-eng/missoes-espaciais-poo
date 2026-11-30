#include "missoes/satelite.hpp"

#include <sstream>
#include <utility>

namespace missoes {

Satelite::Satelite(std::string nome, const int duracao_dias, const double altitude_km)
    : Missao(std::move(nome), duracao_dias), altitude_km_(altitude_km) {}

std::string Satelite::tipo() const {
    return "Satelite";
}

std::string Satelite::objetivo() const {
    std::ostringstream texto;
    texto << "observar a Terra a " << altitude_km_ << " km";
    return texto.str();
}

}  // namespace missoes


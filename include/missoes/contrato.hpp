#ifndef MISSOES_CONTRATO_HPP
#define MISSOES_CONTRATO_HPP

#include "missoes/acervo_missoes.hpp"
#include "missoes/missao.hpp"
#include "missoes/rover.hpp"
#include "missoes/satelite.hpp"
#include "missoes/sonda.hpp"
#include "missoes/telemetria.hpp"

#include <memory>
#include <type_traits>
#include <vector>

static_assert(std::is_abstract_v<missoes::Missao>,
              "Missao deve ser uma base abstrata");
static_assert(std::has_virtual_destructor_v<missoes::Missao>,
              "Missao deve ter destrutor virtual");
static_assert(!std::is_copy_constructible_v<missoes::Missao>,
              "Missao nao deve ser copiavel por valor");
static_assert(std::is_abstract_v<missoes::Telemetria>,
              "Telemetria deve ser uma interface abstrata");
static_assert(sizeof(missoes::Telemetria) == sizeof(void*),
              "Telemetria nao deve armazenar dados de instancia");
static_assert(!std::is_abstract_v<missoes::Sonda> && std::is_final_v<missoes::Sonda>,
              "Sonda deve ser concreta e final");
static_assert(std::is_convertible_v<missoes::Sonda*, missoes::Missao*>,
              "Sonda deve herdar publicamente de Missao");
static_assert(std::is_base_of_v<missoes::Missao, missoes::Sonda>,
              "Sonda deve derivar de Missao");
static_assert(std::is_base_of_v<missoes::Telemetria, missoes::Sonda>,
              "Sonda deve cumprir o contrato de Telemetria");
static_assert(std::is_final_v<missoes::Rover> && std::is_final_v<missoes::Satelite>,
              "As missoes concretas devem ser finais");
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<missoes::Missao>>,
                               missoes::AcervoMissoes>,
              "AcervoMissoes deve derivar do vetor usado como armazenamento");
static_assert(!std::is_convertible_v<missoes::AcervoMissoes*,
                                     std::vector<std::unique_ptr<missoes::Missao>>*>,
              "A heranca do contêiner deve ser privada");
static_assert(std::is_base_of_v<missoes::ContadorInstancias<missoes::Rover>,
                               missoes::Rover>,
              "Rover deve usar seu proprio contador CRTP");
static_assert(std::is_base_of_v<missoes::ContadorInstancias<missoes::Satelite>,
                               missoes::Satelite>,
              "Satelite deve usar seu proprio contador CRTP");

#endif


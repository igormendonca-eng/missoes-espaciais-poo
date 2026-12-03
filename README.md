# Sistema de missões espaciais

O projeto representa um acervo de missões espaciais com diferentes comportamentos. `Sonda`, `Rover` e `Satelite` compartilham a base abstrata `Missao`, mas cada tipo descreve seu objetivo de maneira própria. A classe `Sonda` também cumpre o contrato independente de `Telemetria`, demonstrando herança múltipla sem estado duplicado.

O template `Acervo<T>` mantém tanto missões com posse exclusiva por `std::unique_ptr` quanto registros textuais do diário operacional. O projeto também demonstra herança privada de contêiner, CRTP para contadores independentes, operadores sobrecarregados, `std::optional`, `std::variant`, exceções de domínio e contratos de compilação com `static_assert`.

## Compilar e executar

É necessário CMake 3.16 ou superior e um compilador com suporte a C++17.

```bash
make            # configura e compila
make roda       # compila e executa a demonstracao
make verifica   # recompila com o portao, executa e valida vivos=0
make limpa      # remove a pasta build
```

## Classes e formas de herança

| Classe | Papel no domínio | Forma de herança |
|---|---|---|
| `Missao` | Base comum que define a moldura de descrição | Base abstrata |
| `Telemetria` | Contrato para objetos que transmitem dados | Interface pura, sem estado |
| `Sonda` | Missão de investigação com transmissão de dados | Pública múltipla: `Missao` e `Telemetria` |
| `Rover` | Missão de exploração de superfície e classe contada | Pública: `Missao` |
| `Satelite` | Missão de observação orbital | Pública: `Missao` |
| `Acervo<T>` | Coleção genérica com consulta e apresentação próprias | Privada: `std::vector<T>` |
| `ContadorInstancias<T>` | Contador independente para cada classe concreta | CRTP público em `Rover` e `Satelite` |
| `ErroMissao` | Raiz dos erros irrecuperáveis do domínio | Pública: `std::runtime_error` |

## Saída de `make roda`

```text
=== 1. o acervo polimorfico ===
  Sonda Aurora | investigar Europa | duracao=730 dias
  Rover Horizonte | mapear a regiao Cratera Jezero | duracao=420 dias
  Satelite Sentinela | observar a Terra a 550 km | duracao=1825 dias

=== 2. os operadores ===
  Satelite Atlas | observar a Terra a 700 km | duracao=365 dias

=== 3. os contadores ===
  Rover: vivos=2 criados=3

=== 4. os templates ===
  ultimo registro: telemetria recebida
  ultima missao: Satelite Atlas | observar a Terra a 700 km | duracao=365 dias
  Rover: vivos=0 criados=3
  Satelite: vivos=2 criados=4

=== 5. os erros ===
  entrada='720': 720 dias
  entrada='': a duracao nao foi informada
  entrada='12x': a duracao deve conter apenas algarismos
  entrada='5000': a duracao excede o limite operacional
  diario vazio: nullopt
  interpretar '12x': a duracao deve conter apenas algarismos
  exigir '12x': excecao: dados da missao invalidos: a duracao deve conter apenas algarismos
  telemetria: recurso 404 indisponivel
vivos=0
```

## Estrutura

```text
include/missoes/   classes, templates, erros e contrato.hpp
src/               implementacoes e main.cpp
CMakeLists.txt      configuracao do CMake e portao de avisos
Makefile            atalhos finos para o CMake
DECISAO.md          justificativas das escolhas de projeto
```


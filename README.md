# Sistema de missões espaciais

O projeto representa um acervo de missões espaciais com diferentes comportamentos. `Sonda`, `Rover` e `Satelite` compartilham a base abstrata `Missao`, mas cada tipo descreve seu objetivo de maneira própria. A classe `Sonda` também cumpre o contrato independente de `Telemetria`, demonstrando herança múltipla sem estado duplicado.

O acervo mantém posse exclusiva das missões com `std::unique_ptr` e percorre todos os objetos por ponteiros para a base, sem testar tipos concretos. O desenho também demonstra herança privada de um contêiner, operadores sobrecarregados, contadores estáticos e um contrato de compilação com `static_assert`.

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
| `AcervoMissoes` | Coleção e dona exclusiva das missões | Privada: `std::vector<std::unique_ptr<Missao>>` |

## Saída de `make roda`

```text
=== 1. o acervo polimorfico ===
  Sonda Aurora | investigar Europa | duracao=730 dias
  Rover Horizonte | mapear a regiao Cratera Jezero | duracao=420 dias
  Satelite Sentinela | observar a Terra a 550 km | duracao=1825 dias

=== 2. os operadores ===
  Satelite Atlas | observar a Terra a 700 km | duracao=365 dias

=== 3. os contadores ===
  dentro do escopo: vivos=2 criados=3
  depois do escopo: vivos=0
vivos=0
```

## Estrutura

```text
include/missoes/   cabecalhos, um por classe, e contrato.hpp
src/               implementacoes e main.cpp
CMakeLists.txt      configuracao do CMake e portao de avisos
Makefile            atalhos finos para o CMake
DECISAO.md          justificativas das escolhas de projeto
```


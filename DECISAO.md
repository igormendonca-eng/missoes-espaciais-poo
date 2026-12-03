# Decisões de projeto

## 1. Por que a base é abstrata?

`Missao` reúne os dados e a moldura comuns, mas uma missão genérica não possui um tipo operacional nem um objetivo concreto. Dar implementações padrão a `tipo()` e `objetivo()` permitiria criar descrições vagas e esconderia a obrigação de cada missão explicar o que faz. Por isso, essas duas operações são puramente virtuais, enquanto `descricao()` é a moldura não virtual que as combina.

## 2. Por que cada herança tem essa forma?

A herança de `Sonda`, `Rover` e `Satelite` em relação a `Missao` é pública porque cada um desses objetos pode substituir uma missão no acervo. `Sonda` também herda publicamente de `Telemetria`: além de ser uma missão, ela cumpre o contrato de transmitir dados e informar a disponibilidade de sinal, sem duplicar estado entre as bases. A instanciação `Acervo<std::unique_ptr<Missao>>`, abreviada por `AcervoMissoes`, herda privadamente do vetor porque o acervo é feito com um contêiner, mas não é um vetor de uso geral; somente `size()` e `empty()` são reexpostos, impedindo operações sem significado no domínio, como inserir uma missão em uma posição arbitrária ou redimensionar o armazenamento com elementos nulos.

## 3. Quem é dono de quê?

`AcervoMissoes` é o único dono das missões inseridas nele, o que está expresso por `std::vector<std::unique_ptr<Missao>>`. As instâncias são criadas com `std::make_unique`, transferidas ao acervo por `operator+=` e destruídas automaticamente quando o acervo sai de escopo. O destrutor virtual de `Missao` garante que a destruição por ponteiro da base alcance o destrutor da classe concreta.

## 4. Por que cada operador é membro ou livre?

`operator<<` é livre porque o operando da esquerda é um `std::ostream`, classe que o projeto não pode modificar; ele apenas consulta a missão e devolve o próprio fluxo. `operator+=` é membro de `AcervoMissoes` porque altera o acervo que está à esquerda, recebe a posse de uma missão e devolve `AcervoMissoes&`, permitindo o comportamento esperado para operadores de atribuição composta.

# Unidade III

## 5. Por que a classe virou um template?

O acervo deixou de existir apenas para missões porque a mesma estrutura de coleção, consulta do último elemento e apresentação também era necessária para o diário operacional. Sem `Acervo<T>`, seria preciso copiar a classe para guardar `std::unique_ptr<Missao>`, depois copiá-la novamente para `std::string` e manter implementações iguais separadamente.

## 6. Qual a razão de domínio de cada restrição?

O primeiro `static_assert` recusa ponteiros crus porque o acervo precisa deixar explícito quem possui cada item; aceitar `Missao*` permitiria referências pendentes ou destruição duplicada. O segundo exige um tipo movível porque registrar um item transfere-o para o acervo, inclusive quando ele possui exclusivamente uma missão e não pode ser copiado.

## 7. Por que cada operação de erro tem a forma que tem?

`ultimo()` devolve `std::optional` porque um acervo vazio é uma resposta normal e quem chama pode continuar sem registro. `interpretarDuracao()` devolve `std::variant<int, MotivoDuracao>` porque a interface precisa informar por que a duração foi recusada para que o chamador escolha sua resposta. `exigirDuracao()` lança `DadosMissaoInvalidos` porque prometeu devolver uma duração válida e não existe valor que cumpra essa promessa; `exigirCanalTelemetria()` aplica a mesma ideia à indisponibilidade de um recurso externo.

## 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?

`ContadorInstancias<T>` não representa uma missão nem é usado por ponteiro para a base; ele apenas injeta estado e comportamento de contagem em cada tipo concreto, por isso um destrutor virtual acrescentaria custo sem permitir um uso válido. O construtor protegido impede a criação de um contador solto e garante que ele só nasça como parte de `Rover`, `Satelite` ou outro tipo que adote corretamente o CRTP.

## O que o compilador disse

### Quebra 1 — tipo proibido pelo template

Ao instanciar `Acervo<int*>`, disparou o primeiro `static_assert`:

```text
In file included from quebra1.cpp:1:
include/missoes/acervo_missoes.hpp: In instantiation of ‘class missoes::Acervo<int*>’:
quebra1.cpp:2:23:   required from here
include/missoes/acervo_missoes.hpp:21:25: error: static assertion failed: Acervo nao aceita ponteiro cru porque precisa expressar a posse do item
   21 |     static_assert(!std::is_pointer_v<T>,
      |                    ~~~~~^~~~~~~~~~~~~~~
include/missoes/acervo_missoes.hpp:21:25: note: ‘!(bool)std::is_pointer_v<int*>’ evaluates to false
```

### Quebra 2 — troca de if constexpr por if

Com `if` comum, os dois ramos precisaram compilar para os dois tipos. O ramo de texto não vale para `std::unique_ptr<Missao>`, e o ramo que usa `->descricao()` não vale para `std::string`:

```text
In file included from quebra2.cpp:1:
include/missoes/acervo_missoes.hpp: In instantiation of ‘std::string missoes::Acervo<T>::descreverUltimo() const [with T = std::unique_ptr<missoes::Missao>; std::string = std::__cxx11::basic_string<char>]’:
quebra2.cpp:11:26:   required from here
   11 |   (void)m.descreverUltimo();
      |         ~~~~~~~~~~~~~~~~~^~
include/missoes/acervo_missoes.hpp:52:31: error: could not convert ‘((const missoes::Acervo<std::unique_ptr<missoes::Missao> >*)this)->missoes::Acervo<std::unique_ptr<missoes::Missao> >::std::vector<std::unique_ptr<missoes::Missao>, std::allocator<std::unique_ptr<missoes::Missao> > >.std::vector<std::unique_ptr<missoes::Missao>, std::allocator<std::unique_ptr<missoes::Missao> > >::back()’ from ‘const __gnu_cxx::__alloc_traits<std::allocator<std::unique_ptr<missoes::Missao> >, std::unique_ptr<missoes::Missao> >::value_type’ {aka ‘const std::unique_ptr<missoes::Missao>’} to ‘std::string’ {aka ‘std::__cxx11::basic_string<char>’}
   52 |             return this->back();
      |                               ^
      |                               |
      |                               const __gnu_cxx::__alloc_traits<std::allocator<std::unique_ptr<missoes::Missao> >, std::unique_ptr<missoes::Missao> >::value_type {aka const std::unique_ptr<missoes::Missao>}

include/missoes/acervo_missoes.hpp: In instantiation of ‘std::string missoes::Acervo<T>::descreverUltimo() const [with T = std::__cxx11::basic_string<char>; std::string = std::__cxx11::basic_string<char>]’:
quebra2.cpp:12:26:   required from here
   12 |   (void)d.descreverUltimo();
      |         ~~~~~~~~~~~~~~~~~^~
include/missoes/acervo_missoes.hpp:50:20: error: base operand of ‘->’ has non-pointer type ‘const __gnu_cxx::__alloc_traits<std::allocator<std::__cxx11::basic_string<char> >, std::__cxx11::basic_string<char> >::value_type’ {aka ‘const std::__cxx11::basic_string<char>’}
   50 |             return this->back()->descricao();
      |                    ^~~~
```

### Quebra 3 — motivo novo sem tratamento

Depois de acrescentar `combustivel_insuficiente` a `MotivoDuracao` sem criar um caso no `switch`, o portão transformou o aviso em erro:

```text
src/erros.cpp: In function ‘std::string_view missoes::descrever(MotivoDuracao)’:
src/erros.cpp:10:12: error: enumeration value ‘combustivel_insuficiente’ not handled in switch [-Werror=switch]
   10 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
```

## Uso de assistente de IA

Foi utilizado o ChatGPT para revisar os requisitos, propor a estrutura de templates e tratamento de erros e reproduzir as três quebras temporárias. Na Unidade II, uma sugestão inicial tratava a segunda base apenas como rótulo e foi substituída pela interface `Telemetria`. Na Unidade III, uma primeira prova da quebra do `if constexpr` também tentava construir a classe abstrata `Missao`, gerando um erro que não pertencia ao requisito; o teste foi corrigido para usar um `unique_ptr` vazio e registrar somente os erros causados pelos dois ramos incompatíveis. Todo o código final foi recompilado com C++17, os avisos do portão e `-Werror`, terminando com `vivos=0`.


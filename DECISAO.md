# Decisões de projeto

## 1. Por que a base é abstrata?

`Missao` reúne os dados e a moldura comuns, mas uma missão genérica não possui um tipo operacional nem um objetivo concreto. Dar implementações padrão a `tipo()` e `objetivo()` permitiria criar descrições vagas e esconderia a obrigação de cada missão explicar o que faz. Por isso, essas duas operações são puramente virtuais, enquanto `descricao()` é a moldura não virtual que as combina.

## 2. Por que cada herança tem essa forma?

A herança de `Sonda`, `Rover` e `Satelite` em relação a `Missao` é pública porque cada um desses objetos pode substituir uma missão no acervo. `Sonda` também herda publicamente de `Telemetria`: além de ser uma missão, ela cumpre o contrato de transmitir dados e informar a disponibilidade de sinal, sem duplicar estado entre as bases. A herança de `AcervoMissoes` sobre `std::vector<std::unique_ptr<Missao>>` é privada porque o acervo é feito com um vetor, mas não é um vetor de uso geral; somente `size()` e `empty()` são reexpostos, impedindo operações sem significado no domínio, como inserir uma missão em uma posição arbitrária ou redimensionar o armazenamento com elementos nulos.

## 3. Quem é dono de quê?

`AcervoMissoes` é o único dono das missões inseridas nele, o que está expresso por `std::vector<std::unique_ptr<Missao>>`. As instâncias são criadas com `std::make_unique`, transferidas ao acervo por `operator+=` e destruídas automaticamente quando o acervo sai de escopo. O destrutor virtual de `Missao` garante que a destruição por ponteiro da base alcance o destrutor da classe concreta.

## 4. Por que cada operador é membro ou livre?

`operator<<` é livre porque o operando da esquerda é um `std::ostream`, classe que o projeto não pode modificar; ele apenas consulta a missão e devolve o próprio fluxo. `operator+=` é membro de `AcervoMissoes` porque altera o acervo que está à esquerda, recebe a posse de uma missão e devolve `AcervoMissoes&`, permitindo o comportamento esperado para operadores de atribuição composta.

## Uso de assistente de IA

Foi utilizado o ChatGPT para revisar os requisitos, propor a estrutura inicial de arquivos e conferir o portão de avisos. Uma sugestão inicial tratava a segunda base apenas como um rótulo de categoria; isso não atendia ao requisito de contrato do domínio. A ideia foi descartada e substituída pela interface `Telemetria`, cujas operações representam capacidades verificáveis. Todo o código foi compilado com os mesmos avisos e `-Werror` definidos no CMake, e a execução terminou com `vivos=0`.


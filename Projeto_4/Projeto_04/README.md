# Projeto 4 - SecureBank Pro: Módulo de Auditoria de Transações Bancárias (C++)

Resolução do **Ticket #704** (Projeto Avaliativo 4: Modularização, Modificadores de Acesso e Funções Amigas).

## Estrutura do projeto

```text
Projeto_4/
├── docs/
│   └── Diagrama_Auditoria_UML.png   # Diagrama de classes com visibilidade (-, #, +) e relações de amizade
├── src/
│   ├── ContaBancaria.h / .cpp       # titular e cpf (private), saldo (protected)
│   ├── Transacao.h / .cpp           # valor e data (private) + definição da friend validarTransacao
│   └── main.cpp                     # Simulação: cria uma conta e audita 3 transações
└── README.md
```

## Como compilar e executar

Na pasta `Projeto_4/src`:

```bash
g++ -std=c++17 -Wall -Wextra -o securebank main.cpp ContaBancaria.cpp Transacao.cpp
./securebank          # no Windows: securebank.exe
```

### Saída esperada

```text
=== SecureBank Pro - Auditoria de Transacoes ===

Titular: Maria da Silva
CPF: ***.456.789-**

Transacao em 29/11/2026 no valor de R$ 250.00
Resultado: APROVADA - transacao legitima.

Transacao em 29/11/2026 no valor de R$ 1500.00
Resultado: REPROVADA - valor invalido ou maior que o saldo.

Transacao em 29/11/2026 no valor de R$ -50.00
Resultado: REPROVADA - valor invalido ou maior que o saldo.
```

## Decisões de projeto

### Modularização
Cada classe tem seu `.h` (interface) e seu `.cpp` (implementação). Todos os headers usam guardas de inclusão (`#ifndef` / `#define` / `#endif`) para evitar inclusão duplicada. `ContaBancaria.h` usa uma declaração antecipada (`class Transacao;`) em vez de incluir `Transacao.h`, evitando dependência circular entre os headers.

### Modificadores de acesso

| Membro | Modificador | Motivo |
| --- | --- | --- |
| `ContaBancaria::titular`, `cpf` | `private` | Dados sensíveis do cliente; só a própria classe e a função amiga acessam. |
| `ContaBancaria::saldo` | `protected` | Futuras subclasses (ex.: conta de investimento) precisam acessar o saldo diretamente, sem abrir o dado para o resto do sistema. |
| `Transacao::valor`, `data` | `private` | Uma transação não pode ser alterada de fora depois de criada. |
| Construtores e métodos de exibição | `public` | Interface de uso das classes. |

Não existem getters para `saldo` nem para `valor`: a única forma de ler esses dados fora das classes é pela função amiga.

## Por que usar `friend` neste caso?

A auditoria precisa **comparar** o `valor` da transação (privado em `Transacao`) com o `saldo` da conta (protegido em `ContaBancaria`). Sem `friend`, haveria duas saídas ruins:

1. **Criar getters públicos (`getSaldo()` e `getValor()`)**: qualquer parte do sistema passaria a poder ler o saldo e o valor, o que enfraquece o encapsulamento exigido pelas normas bancárias.
2. **Colocar a validação dentro de uma das classes**: a classe passaria a conhecer regras de auditoria que não são responsabilidade dela, misturando responsabilidades.

Com `friend`, a função `validarTransacao` (que **não é membro de nenhuma classe**) recebe permissão especial e explícita, concedida pelas próprias classes, para ler apenas o que precisa. O acesso fica restrito a **uma única função**, fácil de localizar e auditar, e o restante do sistema continua sem enxergar esses dados.

Também é importante lembrar que a amizade em C++ **não é simétrica nem herdada**: a função amiga acessa as classes que a declararam como `friend`, mas isso não dá acesso a nenhuma outra classe do projeto.

### Cuidado ao usar
`friend` quebra o encapsulamento de forma controlada. Por isso foi usado em apenas um ponto, onde existe uma necessidade real de negócio (auditoria que cruza dados de duas classes).

## Regra de validação implementada

`validarTransacao(conta, transacao)` retorna `true` somente se:

- o `valor` da transação for maior que zero; e
- o `valor` não for maior que o `saldo` atual da conta.

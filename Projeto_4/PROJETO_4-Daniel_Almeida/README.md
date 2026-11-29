# Projeto 4 — Módulo de Auditoria de Transações Bancárias (SecureBank Pro)

- **Autor:** [Seu Nome Completo]
- **Ticket:** #704 (SecureBank Pro)
- **Tema:** Modularização, Modificadores de Acesso e Funções Amigas em C++

O projeto simula um módulo de auditoria bancária. Uma função externa, `validarTransacao`, verifica se uma transação é legítima (o valor não pode ser maior que o saldo da conta). Ela faz isso **sem que os dados sensíveis da conta fiquem expostos para o resto do sistema**: nenhuma das classes possui getters, e somente a função amiga consegue ler `saldo` e `valor`.

---

## Estrutura de arquivos

```
Projeto_4/
├── README.md                          # Enunciado do professor (não alterado)
└── PROJETO_4-Daniel_Almeida/          # Esta entrega
    ├── docs/
    │   └── Diagrama_Auditoria_UML.png # Diagrama de classes (visibilidade e friend)
    ├── src/
    │   ├── ContaBancaria.h            # Declaração da classe (private/protected/public)
    │   ├── ContaBancaria.cpp          # Implementação do construtor e de exibirDados()
    │   ├── Transacao.h                # Declaração da classe e da função amiga
    │   ├── Transacao.cpp              # Implementação de Transacao e de validarTransacao
    │   └── main.cpp                   # Orquestração do teste de auditoria
    └── README.md                      # Este arquivo
```

Dentro da pasta da entrega, a estrutura segue a exigida no enunciado (`docs/`, `src/` e `README.md`). Cada header usa **guardas de inclusão** (`#ifndef` / `#define` / `#endif`) para impedir que seja incluído duas vezes na mesma unidade de compilação.

## Como compilar e executar

A partir da pasta `PROJETO_4-Daniel_Almeida`:

```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp src/ContaBancaria.cpp \
    src/Transacao.cpp -o auditoria
./auditoria
```

O código compila sem nenhum aviso com `-Wall -Wextra`. As mensagens do programa não usam acentos para evitar problemas de codificação no terminal do Windows.

### Saída esperada (trecho)

```
Conta cadastrada:
Titular: Maria Oliveira
CPF:     ***.456.789-**

--- Transacao 1: valor dentro do saldo ---
Valor: R$ 500.00
Data:  29/11/2026
[AUDITORIA] Saldo disponivel: R$ 1500.00 | Valor solicitado: R$ 500.00
[AUDITORIA] APROVADA: transacao legitima.
Resultado: transacao liberada

--- Transacao 2: valor acima do saldo ---
...
[AUDITORIA] REPROVADA: valor maior que o saldo atual.
Resultado: transacao bloqueada
```

O `main.cpp` testa três cenários: uma transação válida, uma acima do saldo e uma com valor negativo.

---

## Por que usar `friend` neste caso

A auditoria precisa ler dois dados protegidos: o `saldo` da conta (**protected**) e o `valor` da transação (**private**). As alternativas a `friend` seriam piores:

| Alternativa | Problema |
| :-- | :-- |
| Tornar `saldo` e `valor` públicos | Qualquer parte do sistema poderia ler **e alterar** os dados. Quebra o encapsulamento por completo. |
| Criar getters públicos (`getSaldo()`, `getValor()`) | O saldo passaria a ser legível por **qualquer** código do sistema, não só pela auditoria. É justamente o que o ticket pede para evitar. |
| Tornar `validarTransacao` método de uma das classes | Ela continuaria precisando do dado privado da *outra* classe, e auditar não é responsabilidade nem da conta nem da transação. |

Com `friend`, **a própria classe decide quem pode acessar seus membros internos**, e libera o acesso para **uma única função**, identificada pelo nome e pela assinatura completa:

```cpp
friend bool validarTransacao(const ContaBancaria& conta, const Transacao& transacao);
```

Pontos técnicos importantes:

- **A declaração aparece nas duas classes.** Amizade só dá acesso à classe que a declara. Como a função lê `conta.saldo` e `transacao.valor`, ela precisa ser amiga de `ContaBancaria` **e** de `Transacao`.
- **`validarTransacao` não é membro de nenhuma classe.** Por isso a definição em `Transacao.cpp` não tem `ContaBancaria::` nem `Transacao::` antes do nome, e a chamada no `main` é `validarTransacao(conta, transacao)`, sem `objeto.` antes.
- **Nenhum getter é usado.** A função acessa `conta.saldo` e `transacao.valor` diretamente.
- **Declarações antecipadas (forward declarations).** `ContaBancaria.h` declara `class Transacao;` e `Transacao.h` declara `class ContaBancaria;`. Isso basta para escrever a assinatura da função amiga e evita a inclusão circular entre os headers. O `#include` completo das duas classes só acontece em `Transacao.cpp`, onde o código realmente lê os atributos.
- **A amizade é controlada:** ela não é herdada, não é transitiva e não é recíproca. Só `validarTransacao` ganha acesso. Nem o `main` nem outras funções conseguem ler o saldo (a linha `std::cout << conta.saldo;` comentada no `main.cpp` gera erro de compilação).

## Por que `saldo` é `protected` (e não `private`)

`titular` e `cpf` são dados pessoais que nenhuma outra classe precisa manipular, por isso são **private**. Já o `saldo` é **protected**, porque o sistema prevê **subclasses de investimento** (por exemplo, uma conta de investimento que aplica rendimentos) que precisarão ler e atualizar o saldo diretamente dentro de seus próprios métodos. Para o restante do sistema, `protected` funciona exatamente como `private`: o `main` e as demais classes continuam sem acesso ao saldo.

---

## Diagrama UML

![Diagrama de classes UML do módulo de auditoria](docs/Diagrama_Auditoria_UML.png)

### Como ler o diagrama

- Cada classe é um retângulo com três compartimentos: **nome**, **atributos** e **métodos**.
- Marcadores de visibilidade: **`-` privado (private)**, **`#` protegido (protected)** e **`+` público (public)**. No PNG eles também aparecem coloridos (vermelho, laranja e verde).
- Atributos seguem o formato `nome : tipo`, e métodos seguem `nome(parâmetro : tipo, ...) : tipoDeRetorno`.
- `{query}` é a notação UML para método `const` (não altera o objeto).
- A **seta tracejada com o estereótipo `«friend»`** indica que `validarTransacao` recebeu acesso aos membros private/protected da classe apontada.
- Junto de cada caixa está indicado em quais arquivos `.h` / `.cpp` o elemento foi declarado e implementado.
- As notas amarelas explicam o uso de `protected` em `saldo` e a regra de auditoria.

### Elementos representados

**Classe `ContaBancaria`** (`src/ContaBancaria.h` / `src/ContaBancaria.cpp`)

| Membro | Visibilidade | Tipo / assinatura | Descrição |
| :-- | :-: | :-- | :-- |
| `titular` | `-` private | `std::string` | Nome do titular (dado sensível) |
| `cpf` | `-` private | `std::string` | CPF do titular (dado sensível, exibido mascarado) |
| `saldo` | `#` protected | `double` | Saldo atual, lido pela função amiga e acessível a futuras subclasses |
| `ContaBancaria(...)` | `+` public | construtor: `titular : const std::string&`, `cpf : const std::string&`, `saldoInicial : double` | Inicializa os três atributos |
| `exibirDados()` | `+` public | retorno `void`, método `const` | Exibe titular e CPF mascarado (não exibe o saldo) |

**Classe `Transacao`** (`src/Transacao.h` / `src/Transacao.cpp`)

| Membro | Visibilidade | Tipo / assinatura | Descrição |
| :-- | :-: | :-- | :-- |
| `valor` | `-` private | `double` | Valor da transação em reais |
| `data` | `-` private | `std::string` | Data da transação (dd/mm/aaaa) |
| `Transacao(...)` | `+` public | construtor: `valor : double`, `data : const std::string&` | Inicializa os dois atributos |
| `exibirDados()` | `+` public | retorno `void`, método `const` | Exibe valor e data |

**Função amiga `validarTransacao`** (declarada em `src/Transacao.h`, definida em `src/Transacao.cpp`)

| Elemento | Visibilidade | Tipo / assinatura | Descrição |
| :-- | :-: | :-- | :-- |
| `validarTransacao(...)` | sem marcador (não é membro de classe) | parâmetros `conta : const ContaBancaria&`, `transacao : const Transacao&`; retorno `bool` | Retorna `true` somente se `0 < valor <= saldo` |

No diagrama ela aparece em uma caixa própria com o estereótipo `«friend function»`. Ela não recebe marcador `-`, `#` ou `+` porque visibilidade só se aplica a membros de classe, e ela é uma função livre.

**Relações**

| Origem | Destino | Tipo | Significado |
| :-- | :-- | :-- | :-- |
| `validarTransacao` | `ContaBancaria` | dependência `«friend»` | Lê `saldo` (`#`) diretamente, sem getter |
| `validarTransacao` | `Transacao` | dependência `«friend»` | Lê `valor` (`-`) diretamente, sem getter |

### Versão do diagrama em texto (Mermaid)

O mesmo diagrama em formato de texto. O GitHub o desenha automaticamente, e ele também pode ser conferido linha a linha no código-fonte deste README:

```mermaid
classDiagram
    direction TB

    class ContaBancaria {
        -titular : std::string
        -cpf : std::string
        #saldo : double
        +ContaBancaria(titular : const std::string&, cpf : const std::string&, saldoInicial : double)
        +exibirDados() void
    }

    class Transacao {
        -valor : double
        -data : std::string
        +Transacao(valor : double, data : const std::string&)
        +exibirDados() void
    }

    class validarTransacao {
        <<friend function>>
        validarTransacao(conta : const ContaBancaria&, transacao : const Transacao&) bool
    }

    validarTransacao ..> ContaBancaria : «friend» lê saldo
    validarTransacao ..> Transacao : «friend» lê valor
```

---

## Atendimento aos critérios de avaliação

| Critério | Onde verificar |
| :-- | :-- |
| **Modularização** | Cada classe tem seu `.h` (declaração) e `.cpp` (implementação), e todos os headers têm guardas de inclusão (`CONTABANCARIA_H`, `TRANSACAO_H`). |
| **Modificadores de acesso** | `titular` e `cpf` são `private`, `saldo` é `protected`, e o construtor e `exibirDados()` são `public` (`ContaBancaria.h`). `valor` e `data` são `private` (`Transacao.h`). |
| **Função amiga** | `validarTransacao` é declarada `friend` em `ContaBancaria.h` e em `Transacao.h`, não é membro de nenhuma classe e lê `conta.saldo` e `transacao.valor` sem getters (`Transacao.cpp`). |
| **UML e boas práticas** | `docs/Diagrama_Auditoria_UML.png`, mais a descrição em tabelas e a versão Mermaid acima. |
| **CONTRIBUTING.md** | Indentação de 4 espaços, linhas com no máximo 80 caracteres, classes em `CamelCase`, métodos e atributos em `camelCase`, e comentários de documentação no estilo Javadoc (`/** @brief @param @return */`) em todas as classes e métodos. O código compila sem avisos com `-Wall -Wextra`. |

# Projeto 4 — Módulo de Auditoria de Transações Bancárias (SecureBank Pro)

Implementação em C++ do módulo de auditoria financeira utilizando modularização (`.h` e `.cpp`) e controle de visibilidade (`private`, `protected` e `public`) e funções amigas (`friend`).

## Estrutura do Projeto

- `docs/Diagrama_Auditoria_UML.png`: Diagrama de classes UML com notação de visibilidade (`-`, `#`, `+`) e relação de amizade (`<<friend>>`).
- `src/ContaBancaria.h` / `src/ContaBancaria.cpp`: Definição e implementação da conta bancária (`titular` e `cpf` privados; `saldo` protegido).
- `src/Transacao.h` / `src/Transacao.cpp`: Definição da transação financeira (`valor` e `data` privados) e implementação da função amiga `validarTransacao`.
- `src/main.cpp`: Orquestração da simulação de auditoria com cenários de aprovação e bloqueio.

## Justificativa Técnica: Uso de `friend` e `protected`

### Por que utilizar uma Função Amiga (`friend`) neste caso?
No contexto bancário do **SecureBank Pro**, o saldo da conta e os detalhes da transação são dados sensíveis que não devem ficar expostos publicamente através de métodos *getters* irrestritos para qualquer componente do sistema. Ao declarar `validarTransacao` como `friend` de `ContaBancaria` e `Transacao`, concede-se acesso direto e controlado exclusivamente ao módulo externo de auditoria para validar a legitimidade da operação sem quebrar o encapsulamento perante o restante da aplicação.

### Por que `saldo` é `protected`?
O atributo `saldo` foi definido como `protected` na classe `ContaBancaria` para impedir o acesso externo direto, mantendo-o acessível às futuras subclasses especializadas (como contas de investimento ou poupança) que herdem de `ContaBancaria` e precisem operar diretamente sobre o saldo.

## Compilação e Execução

```bash
g++ src/main.cpp src/ContaBancaria.cpp src/Transacao.cpp -o auditoria_app
./auditoria_app
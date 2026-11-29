/**
 * @file main.cpp
 * @brief Orquestra o teste de auditoria do SecureBank Pro.
 *
 * Cria uma conta, cria tentativas de transação e chama a função amiga
 * validarTransacao para cada uma.
 *
 * Compilação (a partir da pasta do projeto):
 *   g++ -std=c++17 -Wall -Wextra src/main.cpp \
 *       src/ContaBancaria.cpp src/Transacao.cpp -o auditoria
 */

#include "ContaBancaria.h"
#include "Transacao.h"

#include <iostream>
#include <string>

/**
 * @brief Exibe uma transação e a envia para a auditoria.
 * @param conta Conta de onde sairá o valor.
 * @param transacao Transação a ser auditada.
 * @param titulo Título exibido antes do resultado.
 */
static void auditar(const ContaBancaria& conta,
                    const Transacao& transacao,
                    const std::string& titulo) {
    std::cout << "\n--- " << titulo << " ---\n";
    transacao.exibirDados();

    // Chamada da função amiga: sem "conta." nem "transacao." antes do
    // nome, pois ela não é membro de nenhuma das classes.
    bool aprovada = validarTransacao(conta, transacao);

    std::cout << "Resultado: "
              << (aprovada ? "transacao liberada" : "transacao bloqueada")
              << '\n';
}

/**
 * @brief Ponto de entrada do programa.
 * @return 0 quando a execução termina normalmente.
 */
int main() {
    std::cout << "===== SecureBank Pro - Modulo de Auditoria =====\n\n";

    // 1. Criação da conta bancária
    ContaBancaria conta("Maria Oliveira", "123.456.789-00", 1500.00);
    std::cout << "Conta cadastrada:\n";
    conta.exibirDados();

    // A linha abaixo NÃO compila, pois saldo é protected:
    // std::cout << conta.saldo;

    // 2. Tentativas de transação
    Transacao transacaoValida(500.00, "29/11/2026");
    Transacao transacaoAcimaDoSaldo(2000.00, "29/11/2026");
    Transacao transacaoNegativa(-50.00, "29/11/2026");

    // 3. Validação pela função amiga
    auditar(conta, transacaoValida,
            "Transacao 1: valor dentro do saldo");
    auditar(conta, transacaoAcimaDoSaldo,
            "Transacao 2: valor acima do saldo");
    auditar(conta, transacaoNegativa,
            "Transacao 3: valor negativo");

    std::cout << "\n===== Fim da auditoria =====\n";
    return 0;
}

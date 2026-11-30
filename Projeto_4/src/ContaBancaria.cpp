/**
 * @file ContaBancaria.cpp
 * @brief Implementação dos métodos públicos da classe ContaBancaria.
 *
 * Projeto: SecureBank Pro - Módulo de Auditoria (Ticket #704).
 */

#include "ContaBancaria.h"

#include <iostream>

/**
 * @brief Cria uma conta bancária usando lista de inicialização.
 * @param titular Nome do titular da conta.
 * @param cpf CPF do titular.
 * @param saldoInicial Saldo inicial da conta, em reais.
 */
ContaBancaria::ContaBancaria(const std::string& titular,
                             const std::string& cpf,
                             double saldoInicial)
    : titular(titular), cpf(cpf), saldo(saldoInicial) {
}

/**
 * @brief Exibe titular e CPF mascarado.
 *
 * Exemplo: 123.456.789-00 é exibido como ***.456.789-**.
 * O CPF completo nunca sai da classe.
 */
void ContaBancaria::exibirDados() const {
    std::string cpfMascarado = cpf;

    if (cpfMascarado.size() >= 5) {
        cpfMascarado.replace(0, 3, "***");
        cpfMascarado.replace(cpfMascarado.size() - 2, 2, "**");
    }

    std::cout << "Titular: " << titular << '\n';
    std::cout << "CPF:     " << cpfMascarado << '\n';
}

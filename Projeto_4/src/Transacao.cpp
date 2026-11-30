/**
 * @file Transacao.cpp
 * @brief Implementação de Transacao e da função amiga validarTransacao.
 *
 * Projeto: SecureBank Pro - Módulo de Auditoria (Ticket #704).
 */

#include "Transacao.h"
#include "ContaBancaria.h"  // Necessário para acessar conta.saldo

#include <iomanip>
#include <iostream>

/**
 * @brief Cria uma transação usando lista de inicialização.
 * @param valor Valor da transação, em reais.
 * @param data Data da transação no formato dd/mm/aaaa.
 */
Transacao::Transacao(double valor, const std::string& data)
    : valor(valor), data(data) {
}

/**
 * @brief Exibe valor e data da transação.
 */
void Transacao::exibirDados() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Valor: R$ " << valor << '\n';
    std::cout << "Data:  " << data << '\n';
}

/**
 * @brief Audita uma transação (função amiga, não é membro de classe).
 *
 * Por não ser membro, não há "ContaBancaria::" nem "Transacao::" antes
 * do nome. Como é friend das duas classes, lê diretamente conta.saldo
 * (protected) e transacao.valor (private), sem nenhum getter.
 *
 * @param conta Conta de onde sairá o valor.
 * @param transacao Transação a ser validada.
 * @return true se 0 < valor <= saldo; false caso contrário.
 */
bool validarTransacao(const ContaBancaria& conta,
                      const Transacao& transacao) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "[AUDITORIA] Saldo disponivel: R$ " << conta.saldo
              << " | Valor solicitado: R$ " << transacao.valor << '\n';

    if (transacao.valor <= 0.0) {
        std::cout << "[AUDITORIA] REPROVADA: o valor da transacao "
                     "deve ser positivo.\n";
        return false;
    }

    if (transacao.valor > conta.saldo) {
        std::cout << "[AUDITORIA] REPROVADA: valor maior que o saldo "
                     "atual.\n";
        return false;
    }

    std::cout << "[AUDITORIA] APROVADA: transacao legitima.\n";
    return true;
}

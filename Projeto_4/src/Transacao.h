/**
 * @file Transacao.h
 * @brief Declaração da classe Transacao e da função amiga
 *        validarTransacao.
 *
 * Projeto: SecureBank Pro - Módulo de Auditoria (Ticket #704).
 */

#ifndef TRANSACAO_H
#define TRANSACAO_H

#include <string>

// Declaração antecipada: basta saber que ContaBancaria existe para
// declarar a função amiga.
class ContaBancaria;

/**
 * @brief Representa uma transação financeira a ser auditada.
 *
 * Organização dos modificadores de acesso:
 * - private: valor e data;
 * - public: construtor e exibirDados().
 */
class Transacao {
private:
    double valor;      // Valor da transação, em reais
    std::string data;  // Data da transação (dd/mm/aaaa)

public:
    /**
     * @brief Cria uma transação.
     * @param valor Valor da transação, em reais.
     * @param data Data da transação no formato dd/mm/aaaa.
     */
    Transacao(double valor, const std::string& data);

    /**
     * @brief Exibe valor e data da transação.
     */
    void exibirDados() const;

    /**
     * @brief Concede à função validarTransacao acesso aos membros
     *        private desta classe.
     *
     * A função não é membro de Transacao.
     */
    friend bool validarTransacao(const ContaBancaria& conta,
                                 const Transacao& transacao);
};

/**
 * @brief Audita uma transação (função amiga, não é membro de classe).
 *
 * Regra: a transação só é aprovada se o valor for positivo e não
 * ultrapassar o saldo atual da conta.
 *
 * @param conta Conta de onde sairá o valor.
 * @param transacao Transação a ser validada.
 * @return true se a transação for legítima; false caso contrário.
 */
bool validarTransacao(const ContaBancaria& conta,
                      const Transacao& transacao);

#endif // TRANSACAO_H

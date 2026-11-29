/**
 * @file ContaBancaria.h
 * @brief Declaração da classe ContaBancaria.
 *
 * Projeto: SecureBank Pro - Módulo de Auditoria (Ticket #704).
 */

#ifndef CONTABANCARIA_H
#define CONTABANCARIA_H

#include <string>

// Declaração antecipada: basta saber que Transacao existe para declarar
// a função amiga. Evita a inclusão circular entre os headers.
class Transacao;

/**
 * @brief Representa a conta bancária de um cliente.
 *
 * Organização dos modificadores de acesso:
 * - private: titular e cpf (dados pessoais sensíveis);
 * - protected: saldo (oculto para o sistema, mas acessível a futuras
 *   subclasses de investimento);
 * - public: construtor e exibirDados().
 */
class ContaBancaria {
private:
    std::string titular;  // Nome do titular da conta
    std::string cpf;      // CPF do titular (dado sensível)

protected:
    double saldo;         // Saldo atual da conta

public:
    /**
     * @brief Cria uma conta bancária.
     * @param titular Nome do titular da conta.
     * @param cpf CPF do titular.
     * @param saldoInicial Saldo inicial da conta, em reais.
     */
    ContaBancaria(const std::string& titular, const std::string& cpf,
                  double saldoInicial);

    /**
     * @brief Exibe titular e CPF mascarado.
     *
     * O saldo não é exibido: apenas a auditoria tem acesso a ele.
     */
    void exibirDados() const;

    /**
     * @brief Concede à função validarTransacao acesso aos membros
     *        private e protected desta classe.
     *
     * A função não é membro de ContaBancaria.
     */
    friend bool validarTransacao(const ContaBancaria& conta,
                                 const Transacao& transacao);
};

#endif // CONTABANCARIA_H

#ifndef CONTA_BANCARIA_H
#define CONTA_BANCARIA_H

#include <string>

// Declaração antecipada: a ContaBancaria só precisa saber que a classe
// Transacao existe para poder declarar a função amiga.
class Transacao;

class ContaBancaria {
private:
    std::string titular;  // dado sensível: ninguém fora da classe (ou amigas) lê
    std::string cpf;      // dado sensível

protected:
    double saldo;         // protected: futuras subclasses (ex.: ContaInvestimento) acessam direto

public:
    ContaBancaria(const std::string& titular, const std::string& cpf, double saldoInicial);

    // Exibe apenas dados básicos (titular e CPF mascarado). Não expõe o saldo.
    void exibirDadosBasicos() const;

    // Função amiga: NÃO é membro da classe, mas pode ler titular, cpf e saldo.
    friend bool validarTransacao(const ContaBancaria& conta, const Transacao& transacao);
};

#endif // CONTA_BANCARIA_H

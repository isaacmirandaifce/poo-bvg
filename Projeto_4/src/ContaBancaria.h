#ifndef CONTABANCARIA_H
#define CONTABANCARIA_H

#include <string>

//Declaração antecipada para evitar dependência circular entre headers
class Transacao;

//Declaração da classe ContaBancaria
class ContaBancaria {
private:
    std::string titular;
    std::string cpf;

protected:
    //Protegido para permitir acesso direto por futuras subclasses de investimento
    double saldo;

public:
    //Construtor parametrizado
    ContaBancaria(const std::string& titular, const std::string& cpf, double saldo);

    //Exibe apenas os dados básicos do cliente, mantendo o saldo protegido
    void exibirDadosBasicos();

    //Declaração da função amiga externa de auditoria
    friend bool validarTransacao(const ContaBancaria& conta, const Transacao& transacao);
};

#endif
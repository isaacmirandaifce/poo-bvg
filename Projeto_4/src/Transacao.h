#ifndef TRANSACAO_H
#define TRANSACAO_H

#include <string>

//Declaração antecipada para evitar dependência circular entre headers
class ContaBancaria;

//Declaração da classe Transacao
class Transacao {
private:
    double valor;
    std::string data;

public:
    //Construtor parametrizado
    Transacao(double valor, const std::string& data);

    //Declaração da função amiga externa de auditoria
    friend bool validarTransacao(const ContaBancaria& conta, const Transacao& transacao);
};

//Protótipo livre da função de auditoria no escopo global
bool validarTransacao(const ContaBancaria& conta, const Transacao& transacao);

#endif
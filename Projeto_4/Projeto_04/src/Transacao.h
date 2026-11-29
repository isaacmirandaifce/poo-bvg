#ifndef TRANSACAO_H
#define TRANSACAO_H

#include <string>

#include "ContaBancaria.h"

class Transacao {
private:
    double valor;
    std::string data;

public:
    Transacao(double valor, const std::string& data);

    // Exibe um resumo da transação (valor e data).
    void exibirResumo() const;

    // Função amiga: precisa ler o 'valor' privado para auditar a transação.
    friend bool validarTransacao(const ContaBancaria& conta, const Transacao& transacao);
};

// Protótipo da função amiga (não é membro de nenhuma classe).
// Declarar apenas dentro da classe não a torna visível para o restante do código.
bool validarTransacao(const ContaBancaria& conta, const Transacao& transacao);

#endif // TRANSACAO_H

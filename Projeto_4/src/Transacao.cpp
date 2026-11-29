#include "Transacao.h"
#include "ContaBancaria.h"
#include <iostream>

//Construtor parametrizado
Transacao::Transacao(double valor, const std::string& data) {
    this->valor = valor;
    this->data = data;
}

//Função amiga livre: acessa diretamente os membros privados/protegidos sem getters
bool validarTransacao(const ContaBancaria& conta, const Transacao& transacao) {
    std::cout << "[AUDITORIA] Verificando transacao em " << transacao.data
              << " no valor de R$ " << transacao.valor << "..." << std::endl;

    if (transacao.valor <= 0.0) {
        std::cout << "[AUDITORIA] REPROVADA: O valor da transacao deve ser POSITIVO!" << std::endl;
        return false;
    }

    if (transacao.valor > conta.saldo) {
        std::cout << "[AUDITORIA] REPROVADA: Saldo insuficiente (Saldo atual: R$ "
                  << conta.saldo << ")." << std::endl;
        return false;
    }

    std::cout << "[AUDITORIA] APROVADA: Transacao legitima dentro do saldo!" << std::endl;
    return true;
}
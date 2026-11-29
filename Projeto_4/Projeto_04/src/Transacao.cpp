#include "Transacao.h"

#include <iomanip>
#include <iostream>

Transacao::Transacao(double valor, const std::string& data)
    : valor(valor), data(data) {
}

void Transacao::exibirResumo() const {
    std::cout << "Transacao em " << data
              << " no valor de R$ " << std::fixed << std::setprecision(2) << valor << "\n";
}

// Lógica de auditoria: a transação é legítima se o valor for positivo
// e não for maior que o saldo atual da conta.
// Acessa conta.saldo e transacao.valor diretamente, sem getters, graças ao 'friend'.
bool validarTransacao(const ContaBancaria& conta, const Transacao& transacao) {
    if (transacao.valor <= 0) {
        return false;
    }
    return transacao.valor <= conta.saldo;
}

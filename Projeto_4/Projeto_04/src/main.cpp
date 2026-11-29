#include <iostream>

#include "ContaBancaria.h"
#include "Transacao.h"

// Executa a auditoria e imprime o resultado.
void auditar(const ContaBancaria& conta, const Transacao& transacao) {
    transacao.exibirResumo();
    if (validarTransacao(conta, transacao)) {
        std::cout << "Resultado: APROVADA - transacao legitima.\n\n";
    } else {
        std::cout << "Resultado: REPROVADA - valor invalido ou maior que o saldo.\n\n";
    }
}

int main() {
    std::cout << "=== SecureBank Pro - Auditoria de Transacoes ===\n\n";

    ContaBancaria conta("Maria da Silva", "123.456.789-00", 1000.00);
    conta.exibirDadosBasicos();
    std::cout << "\n";

    Transacao t1(250.00, "29/11/2026");   // dentro do saldo
    Transacao t2(1500.00, "29/11/2026");  // maior que o saldo
    Transacao t3(-50.00, "29/11/2026");   // valor invalido

    auditar(conta, t1);
    auditar(conta, t2);
    auditar(conta, t3);

    return 0;
}
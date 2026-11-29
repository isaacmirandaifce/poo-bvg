#include <iostream>
#include <iomanip>
#include "ContaBancaria.h"
#include "Transacao.h"

int main() {
    std::cout << std::fixed << std::setprecision(2);

    //Criação da conta bancária no sistema SecureBank Pro
    ContaBancaria conta("Jason Caminos da Siva", "123.456.789-01", 1500.00);

    std::cout << "----- SECUREBANK PRO - DADOS DA CONTA -----" << std::endl;
    conta.exibirDadosBasicos();
    std::cout << "----------------------------------------------" << std::endl << std::endl;

    //Simulação 1: Transação dentro do limite do saldo
    Transacao transacaoValida(800.00, "29/11/2026");
    bool statusValida = validarTransacao(conta, transacaoValida);
    std::cout << "Status: " << (statusValida ? "AUTORIZADA" : "BLOQUEADA") << std::endl << std::endl;

    //Simulação 2: Tentativa de transação MAIOR que o saldo disponível
    Transacao transacaoBloqueada(5000.00, "29/11/2026");
    bool statusBloqueada = validarTransacao(conta, transacaoBloqueada);
    std::cout << "Status: " << (statusBloqueada ? "AUTORIZADA" : "BLOQUEADA") << std::endl;

    return 0;
}
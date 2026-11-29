#include "ContaBancaria.h"

#include <iostream>

ContaBancaria::ContaBancaria(const std::string& titular, const std::string& cpf, double saldoInicial)
    : titular(titular), cpf(cpf), saldo(saldoInicial < 0 ? 0.0 : saldoInicial) {
}

void ContaBancaria::exibirDadosBasicos() const {
    // Mascara o CPF no formato 000.000.000-00 -> ***.456.789-**
    std::string cpfMascarado = cpf;
    if (cpf.size() == 14) {
        cpfMascarado = "***" + cpf.substr(3, 8) + "-**";
    }

    std::cout << "Titular: " << titular << "\n"
              << "CPF: " << cpfMascarado << "\n";
}

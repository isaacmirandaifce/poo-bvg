#include "ContaBancaria.h"
#include <iostream>

//Construtor parametrizado
ContaBancaria::ContaBancaria(const std::string& titular, const std::string& cpf, double saldo) {
    this->titular = titular;
    this->cpf = cpf;
    this->saldo = saldo;
}

//Exibe os dados cadastrais básicos sem expor o saldo
void ContaBancaria::exibirDadosBasicos() {
    std::cout << "Titular: " << this->titular << std::endl;
    std::cout << "CPF: " << this->cpf << std::endl;
}
#include "Contato.h"
#include <iostream>

// Construtor parametrizado
Contato::Contato(const std::string& nome, const std::string& telefone) {
    this->nome = nome;
    this->telefone = telefone;
}

// Destrutor
Contato::~Contato() {
    std::cout << "LOG: Contato " << this->nome << " desalocado da memoria.\n";
}

// Métodos de exibição
void Contato::imprimirNome() {
    std::cout << "Nome: " << this->nome << std::endl;
}

void Contato::imprimirTelefone() {
    std::cout << "Telefone: " << this->telefone << std::endl;
}
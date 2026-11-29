#include <iostream>
#include <vector>
#include "Contato.h"

int main() {
    // Container dinâmico para armazenar os contatos de clientes corporativos
    std::vector<Contato> contatos;

    // Reserva capacidade prévia em memória para 3 elementos, evitando realocações internas
    // Observação: reserve() apenas aloca espaço e não cria objetos; a instanciação ocorre nas chamadas a push_back()
    contatos.reserve(3);

    // Instanciação de 3 contatos corporativos utilizando push_back()
    contatos.push_back(Contato("Rockstar Games", "(88) 3637-6666"));
    contatos.push_back(Contato("Nintendo", "(85) 3030-2026"));
    contatos.push_back(Contato("Playstation", "(11) 4002-8922"));

    std::cout << "---------- CONTATOS -----------" << std::endl;

    // Percorre o vetor utilizando size() como limite para garantir acesso seguro aos índices
    // e exibir de forma organizada o nome e o telefone de cada cliente cadastrado
    for (size_t i = 0; i < contatos.size(); i++) {
        std::cout << "Contato #" << (i + 1) << std::endl;
        contatos[i].imprimirNome();
        contatos[i].imprimirTelefone();
        std::cout << "-------------------------------" << std::endl;
    }

    return 0;
}
#include "Dispositivo.h"

//Inicializa os atributos comuns do dispositivo
Dispositivo::Dispositivo(std::string _idDispositivo, int _timestamp) {
    this->idDispositivo = _idDispositivo;
    this->timestamp = _timestamp;
}

//Implementação do destrutor virtual da classe base
Dispositivo::~Dispositivo() {
}
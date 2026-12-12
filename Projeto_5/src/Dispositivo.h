#ifndef DISPOSITIVO_H
#define DISPOSITIVO_H

#include <string>

//Classe base abstrata para os dispositivos de telemetria
class Dispositivo {
protected:
    //Atributos acessíveis pelas classes derivadas
    std::string idDispositivo;
    int timestamp;

public:
    //Construtor parametrizado
    Dispositivo(std::string _idDispositivo, int _timestamp);

    //Destrutor virtual para liberar corretamente objetos derivados via ponteiro base
    virtual ~Dispositivo();

    //Método virtual puro: impede instanciação direta de Dispositivo
    virtual void processarDados() = 0;
};

#endif
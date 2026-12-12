#ifndef SENSORGPS_H
#define SENSORGPS_H

#include <string>
#include "Dispositivo.h"

//Herança simples e virtual para evitar duplicidade da base na herança múltipla
class SensorGPS : virtual public Dispositivo {
private:
    double latitude;
    double longitude;

public:
    //Construtor parametrizado
    SensorGPS(std::string _idDispositivo, int _timestamp, double _latitude, double _longitude);

    //Sobrescrita do processamento de coordenadas geográficas
    void processarDados() override;

    //Sobrecarga de métodos (Polimorfismo Estático)
    void transmitirPayload();
    void transmitirPayload(std::string chaveCripto);
};

#endif
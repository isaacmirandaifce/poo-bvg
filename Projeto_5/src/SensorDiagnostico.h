#ifndef SENSORDIAGNOSTICO_H
#define SENSORDIAGNOSTICO_H

#include <string>
#include "Dispositivo.h"

//Herança simples e virtual p/ evitar duplicidade da base na herança múltipla
class SensorDiagnostico : virtual public Dispositivo {
private:
    int rpmMotor;
    double temperaturaFluido;

public:
    //Construtor parametrizado
    SensorDiagnostico(std::string _idDispositivo, int _timestamp, int _rpmMotor, double _temperaturaFluido);

    //Sobrescrita do processamento de telemetria OBD-II do motor
    void processarDados() override;
};

#endif
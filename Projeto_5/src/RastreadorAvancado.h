#ifndef RASTREADORAVANCADO_H
#define RASTREADORAVANCADO_H

#include <string>
#include "SensorGPS.h"
#include "SensorDiagnostico.h"

//Herança múltipla combinando geolocalização (SensorGPS) e motor (SensorDiagnostico)
class RastreadorAvancado : public SensorGPS, public SensorDiagnostico {
public:
    //Construtor unificado
    RastreadorAvancado(std::string _idDispositivo, int _timestamp, double _latitude, double _longitude, int _rpmMotor, double _temperaturaFluido);

    //Sobrescrita unificando as saídas das duas classes pai
    void processarDados() override;
};

#endif
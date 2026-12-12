#include "RastreadorAvancado.h"
#include <iostream>

using namespace std;

//Inicializa a base virtual Dispositivo e cada classe pai na ordem de herança
RastreadorAvancado::RastreadorAvancado(std::string _idDispositivo, int _timestamp, double _latitude, double _longitude, int _rpmMotor, double _temperaturaFluido)
    : Dispositivo(_idDispositivo, _timestamp),
      SensorGPS(_idDispositivo, _timestamp, _latitude, _longitude),
      SensorDiagnostico(_idDispositivo, _timestamp, _rpmMotor, _temperaturaFluido) {
}

//Resolve os escopos das classes pai para exibir localização e diagnóstico juntos
void RastreadorAvancado::processarDados() {
    cout << "--- RastreadorAvancado Telemetria Unificada ---" << endl;
    SensorGPS::processarDados();
    SensorDiagnostico::processarDados();
}
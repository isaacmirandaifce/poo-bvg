#include "SensorDiagnostico.h"
#include <iostream>

using namespace std;

//Construtor repassando dados comuns para a classe base Dispositivo
SensorDiagnostico::SensorDiagnostico(std::string _idDispositivo, int _timestamp, int _rpmMotor, double _temperaturaFluido)
    : Dispositivo(_idDispositivo, _timestamp) {
    this->rpmMotor = _rpmMotor;
    this->temperaturaFluido = _temperaturaFluido;
}

//Avalia falha de sensor (valores negativos) e saúde do motor
void SensorDiagnostico::processarDados() {
    cout << "SensorDiagnostico ID: " << this->idDispositivo
         << " | Timestamp: " << this->timestamp
         << " | RPM: " << this->rpmMotor
         << " | Temperatura: " << this->temperaturaFluido << " C ";

    if (this->timestamp < 0 || this->rpmMotor < 0 || this->temperaturaFluido < 0.0) {
        cout << "\nStatus: ERRO DE SENSOR! (Valor < 0)" << endl;
    } else if (this->temperaturaFluido > 105.0 || this->rpmMotor > 6000) {
        cout << "\nStatus: ALERTA! (Motor em RISCO)" << endl;
    } else {
        cout << "\nStatus: Motor NORMAL!" << endl;
    }
}
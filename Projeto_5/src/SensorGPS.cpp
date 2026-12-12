#include "SensorGPS.h"
#include <iostream>

using namespace std;

//Construtor repassando dados comuns para a classe base Dispositivo
SensorGPS::SensorGPS(std::string _idDispositivo, int _timestamp, double _latitude, double _longitude)
    : Dispositivo(_idDispositivo, _timestamp) {
    this->latitude = _latitude;
    this->longitude = _longitude;
}

//Exibe coordenadas e valida limites geográficos e timestamp negativo
void SensorGPS::processarDados() {
    cout << "SensorGPS - ID: " << this->idDispositivo
         << " | Timestamp: " << this->timestamp
         << " | Latitude: " << this->latitude
         << " | Longitude: " << this->longitude;

    if (this->timestamp < 0 || this->latitude < -90.0 || this->latitude > 90.0 ||
        this->longitude < -180.0 || this->longitude > 180.0) {
        cout << "\nStatus: ERRO DE LEITURA! (Coordenadas ou timestamp INVALIDOS)" << endl;
    } else {
        cout << "\nStatus: Coordenadas VALIDAS!" << endl;
    }
}

//Sobrecarga 1: transmissão aberta em texto puro
void SensorGPS::transmitirPayload() {
    cout << "GPS - ID: " << this->idDispositivo
         << " -> Latitude: " << this->latitude << ", Longitude: " << this->longitude << endl;
}

//Sobrecarga 2: transmissão segura simulando assinatura/criptografia
void SensorGPS::transmitirPayload(std::string chaveCripto) {
    cout << "GPS - Criptografado (" << chaveCripto << ") ID: " << this->idDispositivo
         << " -> Dados assinados enviados." << endl;
}
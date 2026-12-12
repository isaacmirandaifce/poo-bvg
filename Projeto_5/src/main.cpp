#include <iostream>
#include <vector>
#include "Dispositivo.h"
#include "SensorGPS.h"
#include "SensorDiagnostico.h"
#include "RastreadorAvancado.h"

using namespace std;

int main() {
    //1. Teste de Sobrecarga de Métodos com coordenadas negativas válidas
    SensorGPS *gps = new SensorGPS("DISP-001", 1001, -5.1234, -39.7321);
    gps->transmitirPayload();
    gps->transmitirPayload("CHAVE-AES-2026");
    cout << endl;

    //2. Coleção polimórfica incluindo cenários normais e testes com números negativos
    vector<Dispositivo*> dispositivos;
    dispositivos.push_back(gps);
    dispositivos.push_back(new SensorGPS("DISP-002", -10, -95.5000, -200.0000));
    dispositivos.push_back(new SensorDiagnostico("DISP-003", 1002, 3200, 90.5));
    dispositivos.push_back(new SensorDiagnostico("DISP-004", 1003, -1500, -20.5));
    dispositivos.push_back(new RastreadorAvancado("DISP-005", 1004, -3.7318, -38.5266, 6500, 110.0));
    dispositivos.push_back(new RastreadorAvancado("DISP-006", 1005, -4.3210, -40.1234, -800, 88.0));

    //3. Execução polimórfica dinâmica em tempo de execução
    for (size_t i = 0; i < dispositivos.size(); i++) {
        dispositivos[i]->processarDados();
        cout << endl;
    }

    //4. Liberação da memória alocada dinamicamente para evitar Memory Leaks
    for (size_t i = 0; i < dispositivos.size(); i++) {
        delete dispositivos[i];
    }
    dispositivos.clear();

    return 0;
}
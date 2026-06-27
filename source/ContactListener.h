#pragma once
#include <box2d.h>

class ContactListener : public b2ContactListener {
public:
    int contadorGolpesPuente;
    int contadorGolpesLocomotora;
   // bool balaEnZona;
    bool yaChocoEsteProyectil;

    ContactListener();
    void BeginContact(b2Contact* contact) override;
    void EndContact(b2Contact* contact) override;
};
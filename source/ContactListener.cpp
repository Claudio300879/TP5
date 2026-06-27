#include "ContactListener.h"
#include <cstring> 

ContactListener::ContactListener() {
    //balaEnZona = false;
    contadorGolpesPuente = 0;
    contadorGolpesLocomotora = 0;
    yaChocoEsteProyectil = false;
}

void ContactListener::BeginContact(b2Contact* contact) {
    if (yaChocoEsteProyectil) return;

    b2Fixture* fixtureA = contact->GetFixtureA();
    b2Fixture* fixtureB = contact->GetFixtureB();

    if (!fixtureA || !fixtureB) return;

    b2Body* bodyA = fixtureA->GetBody();
    b2Body* bodyB = fixtureB->GetBody();

    if (bodyA && bodyB) {
        void* dataA = reinterpret_cast<void*>(bodyA->GetUserData().pointer);
        void* dataB = reinterpret_cast<void*>(bodyB->GetUserData().pointer);

        if (dataA != nullptr && dataB != nullptr) {
            const char* tagA = reinterpret_cast<const char*>(dataA);
            const char* tagB = reinterpret_cast<const char*>(dataB);

            bool isA_Bala = (strcmp(tagA, "Bala") == 0);
            bool isB_Bala = (strcmp(tagB, "Bala") == 0);
            
            bool isA_Puente = (strcmp(tagA, "Puente") == 0);
            bool isB_Puente = (strcmp(tagB, "Puente") == 0);

            bool isA_Locomotora = (strcmp(tagA, "Locomotora") == 0);
            bool isB_Locomotora = (strcmp(tagB, "Locomotora") == 0);

            // Aumentar contador del puente
            if ((isA_Bala && isB_Puente) || (isB_Bala && isA_Puente)) {
                contadorGolpesPuente++;
                yaChocoEsteProyectil = true;
            }

            // Aumentar contador de la locomotora
            if ((isA_Bala && isB_Locomotora) || (isB_Bala && isA_Locomotora)) {
                contadorGolpesLocomotora++;
                yaChocoEsteProyectil = true;
            }

            bool isA_Objetivo = (strcmp(tagA, "Puente") == 0 || strcmp(tagA, "Locomotora") == 0);
            bool isB_Objetivo = (strcmp(tagB, "Puente") == 0 || strcmp(tagB, "Locomotora") == 0);

            if ((isA_Bala && isB_Objetivo) || (isB_Bala && isA_Objetivo)) {
               // balaEnZona = true;
                yaChocoEsteProyectil = true;
            }
        }
    }

    (void)contact;
    (void)fixtureA;
    (void)fixtureB;
}

void ContactListener::EndContact(b2Contact* contact) {
    (void)contact;
}
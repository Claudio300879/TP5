#pragma once
#include "raylib.h"
#include <box2d.h>
#include <vector>
#include "PhysicsObject.h"
#include "Bala.h"
#include "Mechanism.h"
#include "ContactListener.h"

class Game {
public:
    Game();
    ~Game();
    void Run();

    ContactListener miListenerUnificado;

private:
    void InitPhysicsForScene(int escena);
    void CleanUpScene();
    void HandleInput();
    void Update();
    void Draw();
    void SpawnProyectilEnSuelo();

    const int screenWidth = 1000;
    const int screenHeight = 600;

    int estadoJuego;
    int estadoCatapulta;
    float anguloMavix;
    float anguloRotacionBala;
    float fuerzaMultiplicadora;
    Vector2 posicionMavix;

    b2World* world;
    PhysicsObject* suelo;
    Bala* proyectilCargado;
    std::vector<Bala*> projectiles;
    Mechanism* miSistema;

    Texture2D texturaShellAmarillo;
    Texture2D texturaLocomotora;
    Texture2D texturaPuente;

    float tiempoRestante;
    bool temporizadorActivo;
    Sound sonidoReloj;

    bool mostrarCartelGanaste;
};
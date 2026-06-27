#include "PhysicsObject.h"

PhysicsObject::PhysicsObject(b2World& world, float x, float y, float w, float h, b2BodyType type, Color col) {
    width = w;
    height = h;
    color = col;

    b2BodyDef bd;
    bd.type = type;
    bd.position.Set(x, y);
    body = world.CreateBody(&bd);

    b2PolygonShape shape;
    shape.SetAsBox(w / 2.0f, h / 2.0f);

    b2FixtureDef fd;
    fd.shape = &shape;
    fd.density = 1.0f;
    fd.friction = 0.3f;

    body->CreateFixture(&fd);
}

void PhysicsObject::Draw() {
    if (!body) return;
    b2Vec2 pos = body->GetPosition();
    float angle = body->GetAngle() * RAD2DEG;

    DrawRectanglePro({ pos.x, pos.y, width, height }, { width / 2.0f, height / 2.0f }, angle, color);
}
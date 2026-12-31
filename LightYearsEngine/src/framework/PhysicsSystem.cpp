#include <box2d/b2_body.h>
#include <box2d/b2_polygon_shape.h>
#include <box2d/b2_fixture.h>

#include "framework/PhysicsSystem.h"
#include "framework/MathUtility.h"
#include "framework/Actor.h"

namespace ly
{

lyUP<PhysicsSystem> PhysicsSystem::physicsSystem{ nullptr };

//////////////////////////////////////////////////////////////////////

PhysicsSystem &PhysicsSystem::get()
{
    if (!physicsSystem)
    {
        physicsSystem = std::move(lyUP<PhysicsSystem>{ new PhysicsSystem});
    }
    return *physicsSystem;
}

//////////////////////////////////////////////////////////////////////

void PhysicsSystem::step(float deltaT)
{
    mPhysicsWorld.Step(deltaT, mVelocityIterations, mPositionIterations);
}

//////////////////////////////////////////////////////////////////////

b2Body* PhysicsSystem::addListener(Actor* listener)
{
    if (listener->isPendingDestroy())
        return nullptr;
    
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    
    // defines who is owner of body, defines what needs to be modified when anything changes in body.
    bodyDef.userData.pointer = reinterpret_cast<uintptr_t>(listener);

    bodyDef.position.Set(listener->getLocation().x * getPhysicsScale(), listener->getLocation().y * getPhysicsScale());
    bodyDef.angle = DegToRad(listener->getRotation());

    b2Body* body = mPhysicsWorld.CreateBody(&bodyDef);

    b2PolygonShape shape;

    auto bound = listener->getGlobalBounds();
    shape.SetAsBox(bound.width/2.f * getPhysicsScale(), bound.height/2.f * getPhysicsScale());

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = 1.0f;
    fixtureDef.friction = 0.3f;
    fixtureDef.isSensor = true;

    body->CreateFixture(&fixtureDef);

    return body;
}

void PhysicsSystem::removeListener(b2Body *bodyToRemove)
{
    // TODO : implement removal of physics body
}

//////////////////////////////////////////////////////////////////////

float PhysicsSystem::getPhysicsScale() const
{
    return mPhysicsScale;
}

//////////////////////////////////////////////////////////////////////

PhysicsSystem::PhysicsSystem()
    : mPhysicsWorld{ b2Vec2{0.0f, 0.0f} },
    mPhysicsScale{0.01f},
    mVelocityIterations{8},
    mPositionIterations{3}
{

}

//////////////////////////////////////////////////////////////////////

} // namespace ly

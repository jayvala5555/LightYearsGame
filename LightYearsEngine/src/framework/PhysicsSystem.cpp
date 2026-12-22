#include "framework/PhysicsSystem.h"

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

PhysicsSystem::PhysicsSystem()
    : mPhysicsWorld{ b2Vec2{0.0f, 0.0f} },
    mPhysicsScale{0.01f}
{

}

//////////////////////////////////////////////////////////////////////

} // namespace ly

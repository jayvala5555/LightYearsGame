#pragma once
#include <box2d/b2_world.h>

#include "framework/Core.h"

namespace ly
{

class Actor;
// singleton class implementation.
class PhysicsSystem
{
    
public:
    // get single global physics system reference.
    static PhysicsSystem& get();
    // step loop for physics system.
    void step(float deltaT);
    // adding new body to the physics system.
    b2Body* addBody(Actor* listener);

    // get physics system scale multiplier.
    float getPhysicsScale() const;

protected:
    // constructor.
    PhysicsSystem();

private:
    // internal single physics system variable.
    static lyUP<PhysicsSystem> physicsSystem;
    // box2D physics word holder.
    b2World mPhysicsWorld;
    // scale value.
    float mPhysicsScale;
    // how frequent update velocity loop.
    int mVelocityIterations;
    // how frequent update position loop.
    int mPositionIterations;
};
    
} // namespace ly

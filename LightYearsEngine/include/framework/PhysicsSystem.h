#pragma once
#include <box2d/b2_world.h>

#include "framework/Core.h"

namespace ly
{

// singleton class implementation.
class PhysicsSystem
{
    
public:
    // get single global physics system reference.
    static PhysicsSystem& get();

protected:
    // constructor.
    PhysicsSystem();

private:
    // internal single physics system variable.
    static lyUP<PhysicsSystem> physicsSystem;
    // box2D physics word holder.
    b2World mPhysicsWorld;
    // scale value;
    float mPhysicsScale;
};
    
} // namespace ly

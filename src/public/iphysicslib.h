#ifndef PUBLIC_PHYSICS_INTERFACE_H
#define PUBLIC_PHYSICS_INTERFACE_H

// What is exposed to the engine/third party by physics

#define PHYSICS_INTERFACE_NAME "PhysicsVersion0"

class Vector;

class IPhysicsLib
{
public:
    virtual bool Init( void ) = 0;    
    virtual void Shutdown( void ) = 0;
};

class IPhysicsBody
{
public:
    virtual Vector& GetOrigin() const = 0;
    virtual Vector& GetVelocity() const = 0;
};

#endif

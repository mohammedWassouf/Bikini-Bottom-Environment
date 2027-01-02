#pragma once

class RocketLaunchPad
{
public:
    RocketLaunchPad();

    void Launch();
    void Update(float dt);
    void Draw() const;

private:
    float flightTime;
    bool launched;
};

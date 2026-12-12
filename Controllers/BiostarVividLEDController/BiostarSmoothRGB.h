// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <cmath>
#include <cstdint>
#include <algorithm>
namespace BiostarSmoothRGB
{
    struct Color { uint8_t r, g, b; };
    enum Effect { Rainbow = 10, Breathe = 11, Cycle = 12, Transition = 13 };
    inline uint8_t Byte(double x) { return uint8_t(std::lround((std::max)(0.0, (std::min)(255.0, x)))); }
    inline Color Mix(Color a, Color b, double t)
    {
        return {Byte(a.r + (b.r - a.r)*t), Byte(a.g + (b.g - a.g)*t), Byte(a.b + (b.b - a.b)*t)};
    }
    inline double Period(unsigned speed)
    {
        return 2.0 + 58.0 * (255.0 - (std::max)(1u, (std::min)(255u, speed))) / 254.0;
    }
    inline Color Sample(int effect, double seconds, double period, const Color* colors)
    {
        double p = seconds / period;
        p -= std::floor(p);
        if(effect == Rainbow)
        {
            const Color wheel[] = {{255,0,0},{255,255,0},{0,255,0},{0,255,255},{0,0,255},{255,0,255}};
            const double x = p*6.0; const int n = int(x);
            return Mix(wheel[n], wheel[(n+1)%6], x-n);
        }
        if(effect == Breathe)
            return Mix({0,0,0}, colors[0], (1.0-std::cos(p*6.283185307179586))*0.5);
        if(effect == Cycle)
        {
            const double x = p*3.0; const int n = int(x);
            return Mix(colors[n], colors[(n+1)%3], x-n);
        }
        return Mix(colors[0], colors[1], (1.0-std::cos(p*6.283185307179586))*0.5);
    }
}

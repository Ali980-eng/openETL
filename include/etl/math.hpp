#include <cmath>

#pragma once
#ifndef ETL___MATH_HPP
#define ETL___MATH_HPP

namespace etl {
    const double PI(3.1415926535);

    template<typename T>
    constexpr T square(const T& x) noexcept { return x * x; }

    template<typename T>
    constexpr T cube(const T& x) noexcept { return x * x * x; }

    template<typename T>
    inline T power(const T& x, const T& y) noexcept { 
        T result = 1;
        for(size_t i = 0; i < y; i++) {
            result *= x;
        }
        return result;
    }
    
    // convert the degrees to radians
    constexpr double toRadians(const double& degrees) noexcept { return degrees * PI / 180.0; }
    
    // convert the randians to degrees
    constexpr double toDegrees(const double& radians) noexcept { return (radians * 180.0) / PI; }
    
    constexpr double CosineLaw(const double& A, const double& B, const double& angleDegrees) noexcept
    {
        double angleRad = toRadians(angleDegrees);
        return sqrt(square(A) + square(B) - 2 * A * B * cos(angleRad));
    }

    constexpr double SineLawFindSide(const double& B, const double& angleA, const double& angleB) noexcept { return (B * sin(toRadians(angleA))) / sin(toRadians(angleB)); }
    
    constexpr double thataSineLaw(const double& Fr, const double& F, const double& Thata) noexcept { return toDegrees(asin((F * sin(toRadians(Thata))) / Fr)); }

    constexpr size_t sumRange(const size_t& start, const size_t& end) noexcept { return (end + start) * (end / 2); }
}

#endif // ETL___MATH_HPP
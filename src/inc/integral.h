#ifndef INTEGRAL_H
#define INTEGRAL_H

#ifdef INTEGRAL_BUILD_DLL
#define INTEGRAL_API __declspec(dllexport)
#else
#define INTEGRAL_API __declspec(dllimport)
#endif

INTEGRAL_API void SetIntegralMethod(int method);
INTEGRAL_API float SinIntegral(float A, float B, float e);

#endif

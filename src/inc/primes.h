#ifndef PRIMES_H
#define PRIMES_H

#ifdef PRIMES_BUILD_DLL
#define PRIMES_API __declspec(dllexport)
#else
#define PRIMES_API __declspec(dllimport)
#endif

PRIMES_API void SetPrimeMethod(int method);
PRIMES_API int PrimeCount(int A, int B);

#endif

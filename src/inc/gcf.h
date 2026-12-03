#ifndef GCF_H
#define GCF_H

#ifdef GCF_BUILD_DLL
#define GCF_API __declspec(dllexport)
#else
#define GCF_API __declspec(dllimport)
#endif

GCF_API void SetGcfMethod(int method);
GCF_API int GCF(int A, int B);

#endif

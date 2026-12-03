#ifndef TRANSLATION_H
#define TRANSLATION_H

#ifdef TRANSLATION_BUILD_DLL
#define TRANSLATION_API __declspec(dllexport)
#else
#define TRANSLATION_API __declspec(dllimport)
#endif

TRANSLATION_API void SetTranslationMethod(int method);
TRANSLATION_API char *translation(long x);

#endif

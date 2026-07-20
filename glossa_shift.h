#ifndef GLOSSA_SHIFT_H
#define GLOSSA_SHIFT_H

#ifdef _WIN32
#  ifdef GLOSSA_SHIFT_EXPORTS
#    define GLOSSA_SHIFT_API __declspec(dllexport)
#  else
#    define GLOSSA_SHIFT_API __declspec(dllimport)
#  endif
#else
#  define GLOSSA_SHIFT_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

GLOSSA_SHIFT_API char* glossashift(const char* message, int n);
GLOSSA_SHIFT_API char* glossashift_decode(const char* message, int n);
GLOSSA_SHIFT_API void glossashift_free(char* ptr);

#ifdef __cplusplus
}
#endif

#endif // GLOSSA_SHIFT_H

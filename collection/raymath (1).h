#ifndef HELLO_H
#define HELLO_H

#ifdef _WIN32
    #define DLL_EXPORT __declspec(dllexport) 
#else 
    #define DLL_EXPORT
#endif //  _WIN32

DLL_EXPORT void hello();

#endif // HELLO_H
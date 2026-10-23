#ifndef KBD_APP_H
#define KBD_APP_H

// --- Symbol Visibility Macros ---
#if defined _WIN32 || defined __CYGWIN__
  #define DLL_PUBLIC __declspec(dllexport)
#else
    #define DLL_PUBLIC __attribute__ ((visibility ("default")))
#endif

DLL_PUBLIC void startKbd(char *keys, char *values);
DLL_PUBLIC void stopKbd();
DLL_PUBLIC int version() { return 20261021; };

#endif //KBD_APP_H

#if defined(PY32F003x4) || defined(PY32F003x6) || defined(PY32F003x6) || defined(PY32F003x7) || defined(PY32F003x8)
#include "startup_py32f003x.s"
#elif defined(PY32F002Ax5)
#include "startup_py32f002ax.s"
#else
#error "Please select a valid PY32F0xx device using preprocessor macros"
#endif
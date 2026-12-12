#pragma once
// Library: https://github.com/facedolid/atcoder-headers
// Compatibility entry point for mixed Kuma and older generated C++.
#ifndef AC_NO_PRINT_MACROS
#define AC_NO_PRINT_MACROS
#endif
#pragma push_macro("stack")
#undef stack
#include "ac.hpp"
#include "ac_io.hpp"
#include "kuma_runtime.hpp"
#pragma pop_macro("stack")

#define KUMA_CPP_INTEROP_ABI 1

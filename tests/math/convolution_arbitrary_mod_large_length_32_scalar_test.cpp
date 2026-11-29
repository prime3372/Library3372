// Repository: Library3372
// File: tests/math/convolution_arbitrary_mod_large_length_32_scalar_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/math/convolution_arbitrary_mod_large_length_32_scalar_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifdef __AVX2__
#pragma GCC target("no-avx2")
#undef __AVX2__
#endif

#include "tests/math/convolution_arbitrary_mod_test_common.hpp"

int main() {
  library3372_test::run_convolution_arbitrary_mod_large_length_32_tests();
  return 0;
}

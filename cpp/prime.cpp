#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <vector>
#include <stdexcept>

std::vector<int> get_primes(int n) {
    if (n <= 10000) {
        throw std::invalid_argument("n must be greater than 10000");
    }

    std::vector<char> is_prime(n + 1, 1);
    is_prime[0] = is_prime[1] = 0;

    for (long long p = 2; p * p <= n; ++p) {
        if (is_prime[p]) {
            for (long long m = p * p; m <= n; m += p) {
                is_prime[m] = 0;
            }
        }
    }

    std::vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

PYBIND11_MODULE(prime, m) {
    m.doc() = "Fast prime sieve in C++";
    m.def("get_primes", &get_primes, "Find all primes from 1 to n (n > 10000)");
}


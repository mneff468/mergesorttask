#ifndef OMP_TASKING_HPP
#define OMP_TASKING_HPP

#include <omp.h>
#include <utility>

template <typename F>
inline void doinparallel(int threads, F&& f) {
    omp_set_dynamic(0);
    omp_set_num_threads(threads);

    #pragma omp parallel
    {
        #pragma omp single
        {
            f();
        }
    }
}

template <typename F>
inline void taskstart(F&& f) {
    #pragma omp task default(none) firstprivate(f)
    {
        f();
    }
}

inline void taskwait() {
    #pragma omp taskwait
}

#endif
CXX = g++
CXXFLAGS = -O3 -std=c++17 -Wall -Wextra -pedantic -fopenmp

all: mergesort_seq mergesort_par

mergesort_seq: mergesort_seq.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

mergesort_par: mergesort_par.cpp omp_tasking.hpp
	$(CXX) $(CXXFLAGS) -o $@ mergesort_par.cpp

clean:
	rm -f mergesort_seq mergesort_par *.o results.csv slurm-*.out slurm-*.err

.PHONY: all clean
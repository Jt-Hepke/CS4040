#CS 4040/5040 Project 2 Shortest Path Algorithms

In project files:
main.cc - algorithm code
plots.py - reading csv file and making plots
and results png

To run commands: 
g++ -O2 -Wall main.cc
./a.out
pip3 install matplotlib (if needed)
python3 plots.py

How to change n and k and the seed:
In main.cc function runExperiemnts():
    size[] = is the n values
    ks[] = is the k values
    The seed is the 42 in the makePoints(n, 42). Change that for it to different points


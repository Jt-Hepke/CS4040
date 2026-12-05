#include <iostream>
#include <random>
#include <vector>
#include <cmath>
#include <algorithm>
#include <queue> //heap for dijkstra
#include <chrono> // timer
#include <fstream> //file for python
using namespace std;

struct Point { // one dot on map
    double x; //decimals spots 
    double y;
};

// make n amount of random points
vector<Point> makePoints (int n, unsigned seed) { //use same seed for same plots
    mt19937 rng(seed); //random number for the seed
    uniform_real_distribution<double> dr(0.0, 100.0); // choose decimal 0 to 100
    vector<Point> pts(n); //make a vector with room for all the points n
    for (int i = 0; i < n; i++) {
        pts[i].x = dr(rng); // point i gets a random x and y
        pts[i].y = dr(rng);
    }
    return pts; // list goes back
    
}

// the road to another dot
struct Edge {
    int to; //which dot this road goes to
    double w; //value of the length of the road

};

// How far the dot is from current dot
struct Candidate {
    double d; // the distance
    int index; // which dot going to

};

//distance between two point straight lined
double dist(Point a, Point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y; // difference in x and y
    return sqrt(dx * dx + dy * dy); //theorem

}

// which dot comes first for sorting
bool closer(Candidate a, Candidate b) {
    if (a.d != b.d) {
        return a.d < b.d; //smaller
    }
    return a.index < b.index; // if tie: smaller index wins
}

//connect the dots to build the graph
vector<vector<Edge>> buildGraph(vector<Point> pts, int k) {
    int n = pts.size(); //amount of dots
    vector<vector<Edge>> g(n); //each dot has list of roads connecting
    int kk =k; // kk is amount of neighbors we use
    if (kk > n -1) kk = n - 1; // no more amount of neightbors than amount of other dots, no self loops

    for (int u = 0; u < n; u++) { //go through each dot
        vector<Candidate> cand; //list of every other dot with distance
        for (int v = 0; v < n; v++) { //every v dot
            if (v != u) { //no self loops
                Candidate c;
                c.d = dist(pts[u], pts[v]); //save the distance from u to v
                c.index = v; //the dot 
                cand.push_back(c); // append to list

            }
        }

        partial_sort(cand.begin(), cand.begin() + kk, cand.end(), closer); // put the closest kk to the front
        
        //moving through the kk closest
        for (int t = 0; t < kk; t++) {
            int v = cand[t].index; 
            double w = cand[t].d; //the neighbor's number and road length to them
            bool found = false; // no road made
            for (int j = 0; j < (int)g[u].size(); j++){ //look at u road
                if (g[u][j].to == v) found = true; // yes its already there
            }
            if(!found){ //not a visited neighbor
                Edge e1; //make road from that u to v
                e1.to = v;
                e1.w = w;
                g[u].push_back(e1);
                Edge e2; //same road goes both ways
                e2.to = u;
                e2.w = w;
                g[v].push_back(e2);
            }
        }
    }
    return g; //finished map
}
//Fidns the dot farthest to fromt the start (s)
int findStart(vector<Point> pts) {
    int best = 0;
    for (int i = 1; i < (int)pts.size(); i++) {
        if (pts[i].x < pts[best].x) {
            best = i;

        } else if (pts[i].x == pts[best].x && pts[i].y < pts[best].y) {
            best = i;
        }
    }
    return best;
}


//finds the dot farthest to the end (t)
int findEnd(vector<Point> pts){
    int best = 0;
    for (int i = 1; i < (int)pts.size(); i++) {
        if (pts[i].x > pts[best].x) {
            best = i;
        } else if (pts[i].x == pts[best].x && pts[i].y > pts[best].y) {
            best = i;

        }
    }
    return best;
}

const double INF = 99999; //huge number can't beat
//storing distance to dot and which dot id
struct Item {
    double d; 
    int node;
};

//smallest distance go there first
bool operator<(Item a, Item b) {
    return a.d > b.d; // bigger d = less priority
}

// shortest distance from s to t
double dijkstra(vector<vector<Edge>>& g, int s, int t) {
    int n = g.size(); // dot ammount
    vector<double> d (n, INF); // best distance, start at INF
    priority_queue<Item> heap;

    d[s] = 0; // s is 0
    Item first; // heap start
    first.d = 0; 
    first.node = s;
    heap.push(first); //heap now as start dot with ids

    while (!heap.empty()) {
        Item cur = heap.top(); // closet item
        heap.pop(); // take it out of heap
        int u = cur.node; //dot we are vistiting

        if(cur.d > d[u]) continue; // found a shorter way
        if (u == t) return d[t]; // found goal state

        for (int j = 0; j < (int)g[u].size(); j++) { //all roads of u
            int v = g[u][j].to; // dot at other end
            double w = g[u][j].w; //lenth of road
            double newDist = d[u] + w;  // distance to v if use u
            if (newDist < d[v] ) {
                d[v] = newDist; // shorter -> so update
                Item next; //store in head
                next.d = newDist;
                next.node = v;
                heap.push(next);
            }

        }
    }
    return INF; // heap empty so goal state (t) not possible 

}

// A* heap
struct AItem {
    double f; // d+h, what the heap looks at to store
    double d; // total walked distance
    int node; // dot id

};

bool operator<(AItem a, AItem b) {
    return a.f > b.f;
}

//finds the shortest distance from s to t with A*
double Astar(vector<vector<Edge>>& g, vector<Point> pts, int s, int t) {
    int n = g.size();
    vector<double> d(n, INF);
    priority_queue<AItem> heap;

    d[s] = 0; //always 0
    AItem first; //start
    first.d = 0; //havn't moved anywhere
    first.f = dist(pts[s],pts[t]);
    first.node = s;
    heap.push(first);

    while (!heap.empty()) {
        AItem cur = heap.top(); // look at the smallest f
        heap.pop(); //take it out of the heap
        int u = cur.node; // the dot we are vistiting

        
        if (cur.d > d[u]) continue; // old item
        if (u == t) return d[t]; // reached end

        for (int j = 0; j < (int)g[u].size(); j++) { // look at each road at u
            int v = g[u][j].to;  // the dot on right
            double w = g[u][j].w; // how long the road
            double newDist = d[u] + w; //distance to v if we go through u
            if (newDist < d[v]) {
                d[v] = newDist; // shorter -> so update
                AItem next; //store in head
                next.d = newDist;
                next.f = newDist + dist(pts[v], pts[t]); // f = d + h
                next.node = v;
                heap.push(next); //into heap
            }

        }
    }
    return INF; // empty, goal state (t) can't be reached
}
// Runs every n and k, times both algorithms, and saves results.csv
void runExperiments() {
    int sizes[6] = {100, 500, 1000, 5000, 10000, 20000};   // the n values we try
    int ks[4] = {5, 10, 20, 50};                           // the k values we try
    int reps = 5;                                          // how many times we time each one (for a steadier average)

    ofstream out("results.csv");                           // open the file we will write to
    out << "n,k,dijkstra_ms,astar_ms,dijkstra_dist,astar_dist\n";  // the top row (column names)

    for (int a = 0; a < 6; a++) {                          // go through each n
        int n = sizes[a];                                  // the n for this round
        vector<Point> pts = makePoints(n, 42);             // make n dots (seed 42 = same dots each run)
        int s = findStart(pts);                            // pick the start dot
        int t = findEnd(pts);                              // pick the end dot

        for (int b = 0; b < 4; b++) {                      // go through each k
            int k = ks[b];                                 // the k for this round
            vector<vector<Edge>> g = buildGraph(pts, k);   // build the graph (NOT timed)

            double dAnswer = dijkstra(g, s, t);            // warm-up run for Dijkstra (not timed)
            double aAnswer = Astar(g, pts, s, t);          // warm-up run for A* (not timed)

            if (dAnswer >= INF || aAnswer >= INF) {        // is t unreachable?
                out << n << "," << k << ",-1,-1,INF,INF\n";           // save a row with -1 times
                cout << "n=" << n << " k=" << k << " unreachable (INF)\n";  // tell the screen
                continue;                                  // skip timing, go to the next k
            }

            double dTotal = 0;                             // adds up Dijkstra's times
            double aTotal = 0;                             // adds up A*'s times
            for (int r = 0; r < reps; r++) {               // repeat the timing 5 times
                chrono::steady_clock::time_point start = chrono::steady_clock::now();  // start the stopwatch
                dAnswer = dijkstra(g, s, t);               // run Dijkstra
                chrono::steady_clock::time_point end = chrono::steady_clock::now();    // stop the stopwatch
                dTotal += chrono::duration<double, milli>(end - start).count();        // add the time in milliseconds

                start = chrono::steady_clock::now();       // start the stopwatch again
                aAnswer = Astar(g, pts, s, t);             // run A*
                end = chrono::steady_clock::now();         // stop the stopwatch
                aTotal += chrono::duration<double, milli>(end - start).count();        // add the time in milliseconds
            }

            out << n << "," << k << "," << dTotal / reps << "," << aTotal / reps
                << "," << dAnswer << "," << aAnswer << "\n";       // save the averages and both answers
            cout << "n=" << n << " k=" << k << " dij=" << dTotal / reps
                 << "ms astar=" << aTotal / reps << "ms dist=" << dAnswer
                 << " / " << aAnswer << "\n";              // also show it on the screen
        }
    }
    out.close();                                           // close the file
}

// test function Dijkstra
double Test_Me_Dijkstra(vector<Point> points, int k = 10) {
    if (points.size() != 50) {
        cout << "Error: needs exactly 50 points" << endl;
        return -1; 
    }
    vector<vector<Edge>>g = buildGraph(points, k); //call to function
    int s = findStart(points); //function call for start
    int t = findEnd(points); //function call for end
    return dijkstra(g,s,t); // return what algoritm gets 
}

//test function A* the same way we did dijkstra
double Test_Me_Astar(vector<Point> points, int k = 10) {
    if (points.size() != 50) {
        cout << "Error: needs exactly 50 points" << endl;
        return -1; 
    }

    vector<vector<Edge>>g = buildGraph(points, k);
    int s = findStart(points);
    int t = findEnd(points);
    return Astar(g, points, s, t);
}

int main() {    
    vector<Point> pts = makePoints(50,7);
    double a = Test_Me_Dijkstra(pts);
    double b = Test_Me_Astar(pts);
    //printing
    cout << "Test_Me_Dijkstra: " << a << endl;
    cout << "Test_Me_Astar: " << b << endl;
    
    runExperiments();
    return 0;
}

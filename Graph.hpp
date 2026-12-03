#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <limits>
#include <iomanip>
#include <iterator>

using namespace std;

enum class Area {
    Wild,
    Safer,
    Wall
};

struct Vertex{
  int x;
  int y;
  Area a = Area::Safer;
};

struct PrimTable{
  double d;
  bool k = false;
  size_t p;
};

class Graph {
  private:

    vector<Vertex> vertices;
    int numWall = 0;
    int numWild = 0;
    int numSafe = 0;

    // Returns the euclidean distance before the square root (can compare distances the same way)
    double distance(const Vertex &v1, const Vertex &v2){
      double x1 = static_cast<double>(v1.x);
      double y1 = static_cast<double>(v1.y);
      double x2 = static_cast<double>(v2.x);
      double y2 = static_cast<double>(v2.y);

      return((x1 - x2) * (x1 - x2)) + ((y1 - y2) * (y1 - y2));
    }

    bool canConnect(const Vertex &v1, const Vertex &v2){
      if(v1.a == Area::Wild && v2.a == Area::Safer){
        return false;
      }
      else if(v1.a == Area::Safer && v2.a == Area::Wild){
        return false;
      }
      return true;
    }

    // helper function for part B
    size_t find_min_index(vector<bool> &visited, size_t c, double &sum){
      // For all false vertices, select vertex with the smallest distance
      double min_dist = numeric_limits<double>::infinity();
      size_t index = 0;
      for (size_t j = 0; j < vertices.size(); j++) {
        if(visited[j]) continue;
        double d = distance(vertices[c], vertices[j]);
        if (d < min_dist) {
          min_dist = d;
          index = j;
        }
      }
      sum += sqrt(min_dist);
      return index;
    }

  public:
    Graph(){
      size_t num_vertices;
      if(!(cin >> num_vertices)) return;
      vertices.reserve(num_vertices);

      Vertex v;
      while(cin >> v.x >> v.y){
        if(v.x < 0 && v.y < 0){
          v.a = Area::Wild;
          numWild++;
        }
        else if((v.x <= 0 && v.y == 0) || (v.x == 0 && v.y <= 0)){
          v.a = Area::Wall;
          numWall++;
        } 
        else{
          v.a = Area::Safer;
          numSafe++;
        }

        vertices.push_back(v);
      }
    }

    // Part A (Prim's algorithm)
    void mst(){
      if(numWall == 0 && numWild > 0 && numSafe > 0){
        cerr << "Cannot construct MST\n";
        exit(1);
      }

      vector<PrimTable> tracking;
      tracking.resize(vertices.size());
      for (size_t i = 1; i < tracking.size(); i++) {
        tracking[i].d = numeric_limits<double>::infinity();
        tracking[i].k = false;
      }

      if (vertices.empty()) return;
      tracking[0].d = 0;
      double sum = 0;

      // Loop v times
      for(size_t i = 0; i < tracking.size(); i++){
        // For all false vertices, select vertex with the smallest distance
        double min_dist = numeric_limits<double>::infinity();
        size_t index = 0;
        for (size_t j = 0; j < tracking.size(); j++) {
          if (tracking[j].k == false && tracking[j].d < min_dist) {
            min_dist = tracking[j].d;
            index = j;
          }
        }

        // Update k and add to sum
        tracking[index].k = true;
        sum += sqrt(tracking[index].d);;


        // Update p and d for all adjacent vertices that you can connect to (using canConnect() and distance()) 
        for (size_t j = 0; j < tracking.size(); j++) {
          if (tracking[j].k || !canConnect(vertices[index], vertices[j])) continue;
          double dist = distance(vertices[index], vertices[j]);
          if (dist < tracking[j].d) {
            tracking[j].d = dist;
            tracking[j].p = index;
          }
        }

      }

      // Output
      cout << sum << "\n";
      for(size_t i = 1; i < tracking.size(); i++){
        if(tracking[i].p < i) cout << tracking[i].p << " " << i << "\n";
        else cout << i << " " << tracking[i].p << "\n";
      }
    }

    // TSP problem: find Hamilton cycle with the least weight
    // Hamilton cycle: cycle where every node is visited exactly once
   
    // TODO: Part B
    // TSP solution that is fast, but not always the optimal solution
    // Research TSP Heuristics (O(V^2))
    // All are greedy (don't be afraid to use more than 1)
    // Examples: Greedy nearest neighbor followed by 2-opt (in P4 canvas folder) (must be O(V^2))
    // Path should be a vector of indices
    // If doing an insertion heuristic, start with path being 0,0
    void fasttsp(){
      // Using Greedy Nearest Neighbor with 2-Opt
      // Nearest neighbor builds a rough tour quickly, 
      // then 2-opt repeatedly fixes places where the tour crosses itself.
      if (vertices.empty()) return;

      // Nearest neighbor
      vector<size_t> tour;
      vector<bool> visited(vertices.size(), false);
      visited[0] = true;
      tour.push_back(0);

      size_t curr = 0;
      double sum = 0;
      for(size_t i = 1; i < vertices.size(); i++){
        size_t best_index = find_min_index(visited, curr, sum);
        visited[best_index] = true;
        tour.push_back(best_index);
        curr = best_index;
      }

      sum += sqrt(distance(vertices[tour[tour.size() - 1]], vertices[tour[0]]));

      // TODO: 2-Opt
      // Algorithm needs to consider all possible non-overlapping, adjacent pairs of vertices
      // Considers existing sum (AB + CD) and compare to alternate (AC + BD)
      // If an improvement is found, switch the edge
      for(size_t i = 0; i < tour.size() - 1; i++){
        for(size_t j = i + 2; j < tour.size(); j++){

          size_t j_index = j + 1;
          if(j + 1 == tour.size()) j_index = 0;

          if(i == j_index) continue;

          double curr_sum = sqrt(distance(vertices[tour[i]], vertices[tour[i + 1]]) )
            + sqrt(distance(vertices[tour[j]], vertices[tour[j_index]]));
          double alt_sum = sqrt(distance(vertices[tour[i]], vertices[tour[j]])) 
            + sqrt(distance(vertices[tour[i + 1]], vertices[tour[j_index]]));

          // If better, reverse and update sum
          if(alt_sum < curr_sum){
            sum = sum - curr_sum + alt_sum;

            auto start = tour.begin() + static_cast<ptrdiff_t>(i + 1);
            auto end   = tour.begin() + static_cast<ptrdiff_t>(j + 1);
            reverse(start, end);
          }
        }
      }

      // Output
      cout << sum << "\n";
      for(size_t i = 0; i < tour.size() - 1; i++){
        cout << tour[i] << " ";
      }
      cout << tour[tour.size() - 1] << "\n";
    }

    // TODO: Part C
    // TSP solution that is guaranteed to be optimal, even it it takes more time
    // Use both part A and B in this part
    // O(V!)
    void opttsp();
};

#endif
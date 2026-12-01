#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <limits>
#include <iomanip>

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

  public:
    Graph(){
      int num_vertices;
      if(!(cin >> num_vertices)) return;
      vertices.reserve(static_cast<size_t>(num_vertices));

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

    // TODO: Part B
    void fasttsp();

    // TODO: Part C
    void opttsp();
};

#endif
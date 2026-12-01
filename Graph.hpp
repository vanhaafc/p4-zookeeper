#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Vertex{
  int x;
  int y;
  bool wild;
};

class Graph {
  private:

    vector<Vertex> vertices;

    // Returns the distance before the square root (can compare distances the same way)
    double euclidean_distance(double x1, double x2, double y1, double y2){
      return((x1 + x2) * (x1 + x2)) + ((y1 + y2) * (y1 + y2));
    }
  public:
    // TODO: Implement constructor (read input file)
    Graph(){
      int x_coord, y_coord;
      Vertex v;
      while(cin >> v.x >> v.y){
        if(v.x < 0 && v.y < 0) v.wild = true;
        vertices.push_back(v);
      }
    }

    // TODO: part A (make helper functions if needed) (Prim's algorithm)
    void mst();

    void fasttsp();

    void opttsp();
};

#endif
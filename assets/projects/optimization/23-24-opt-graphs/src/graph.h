/*
 *  graph.h - template for students with the definition of the Graph class
 *
 *  Authors : Antonio Sedeno Noda, Sergio Alonso
 *  Years   : 2012-2021
 */

#ifndef _GRAPH_H
#define _GRAPH_H

#include <vector>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <queue>
#include <deque>
#include <algorithm>

using namespace std;

const unsigned UERROR = 65000; // Some algorithms need this error value encoded
const int maxint = 1000000; // Some algorithms need this maximum value encoded

// Definition of an element of the adjacency list

typedef struct
{
    unsigned j; // Node (predecessor, successor / adjacent)
    int      c; // Cost
} ListElement;

// Definition of an element of the spanning tree

typedef struct
{
    unsigned end1, end2;
    int weight;
} WeightedEdge;

// Definition of the type of the adjacency list of a node

typedef vector<ListElement> NodeList;

// Definition of the type of a list of edges

typedef vector<WeightedEdge> EdgeList;

// Definition of the Graph class

class Graph
{
    unsigned            n;         // Number of NODES
    unsigned            m;         // Number of ARCS or EDGES
    unsigned            directed;  // 0 if the graph is undirected and 1 if it is directed
    vector<NodeList>     SL;        // Successor adjacency list (node, successor, cost)                    | directed    |
    vector<NodeList>     PL;        // Predecessor adjacency list (node, predecessor, cost)                | directed    |
    vector<NodeList>     AL;        // Adjacency list (node, adjacent, cost)                               | undirected  |
    void destroy();                // Destroys SL, PL and AL, where applicable
    void build (char file_name[85], int &open_error); // Builds SL, PL and AL, where applicable, by reading the file
    void dfs_num(unsigned i, vector<NodeList> L, vector<bool> &visited, vector<unsigned> &prenum, unsigned &prenum_ind, vector<unsigned> &postnum, unsigned &postnum_ind); // Recursive depth-first traversal with prenum and postnum orders
    void bfs_num(unsigned i, vector<NodeList> L, vector<unsigned> &pred, vector<int> &d); // Breadth-first traversal computing predecessor and distance
    // Additions
    unsigned VectorMax(vector<int>& v);
    void ShowPath(unsigned s, unsigned i, vector<unsigned> pred);
public:
    Graph(char file_name[], int &open_error); // constructor of the graph object
    void update(char file_name[], int &open_error); // Updates the file in use
    unsigned IsDirected(); // Returns 0 if the graph is undirected and 1 if it is directed
    void GraphInfo(); // Returns basic information about the graph
    void ShowLists(int l); // Shows the adjacency list
    void ShowMatrix(); // Shows the adjacency matrix: nodes and costs
    void DepthFirstTraversal(); // Builds a depth-first traversal from a start node
    void BreadthFirstTraversal(); // Builds a breadth-first traversal from a start node
    void Kruskal(); // Builds a minimum-cost spanning tree
    void PDM();
    ~Graph(); // Destructor of the graph object
};

#endif

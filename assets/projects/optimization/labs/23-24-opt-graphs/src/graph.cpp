 /*
 *  graph.cpp - Template for the implementation of the Graph class
 *
 *
 *  Authors : Antonio Sedeno Noda, Sergio Alonso
 *  Years    : 2012-2021
 */

#include "graph.h"

void Graph::destroy()
{
    for (unsigned i = 0; i < n; i++)
    {
        AL[i].clear();
        if (directed == 1)
        {
            SL[i].clear();
            PL[i].clear();
        }
    }
    AL.clear();
    SL.clear();
    PL.clear();
}

void Graph::build(char file_name[85], int &open_error)
{
    ListElement     dummy;
    ifstream textfile;
    textfile.open(file_name);
    if (textfile.is_open())
    {
        unsigned i, j, k; // Number of nodes, arcs and whether it is directed
        textfile >> (unsigned &) n >> (unsigned &) m >> (unsigned &) directed;
        // Internally, nodes are numbered from 0 to n-1
        // Create the n successor lists
        AL.resize(n);
        if (directed == 1)
        {
            SL.resize(n);
            PL.resize(n);
        }
        // Read the m arcs
        for (k = 0; k < m; k++)
        {
            textfile >> (unsigned &) i  >> (unsigned &) j >> (int &) dummy.c;
            // Assign the values of dummy.j and dummy.c
            // Place dummy at the position of node i with push_back
            // To do: a second push_back if undirected. Or not.
            // To do: build PL, if directed
            // To do: the value to return in open_error
            //...
            dummy.j = j - 1;
            AL[i - 1].push_back(dummy);
            if (directed == 1)
            {
                SL[i - 1].push_back(dummy);
            }
            dummy.j = i - 1;
            if (i != j)
            {
                AL[j - 1].push_back(dummy);
            }
            if (directed == 1)
            {
                PL[j - 1].push_back(dummy);
            }
        }
    }
    textfile.close();
}

Graph::~Graph()
{
    destroy();
}

Graph::Graph(char file_name[85], int &open_error)
{
    build (file_name, open_error);
}

void Graph::update(char file_name[85], int &open_error)
{
    // Free the dynamic memory taken by the previous load, as the destructor does
    destroy();
    // Read the file and update G with new SL, AL and, if applicable, PL
    build(file_name, open_error);
}

unsigned Graph::IsDirected()
{
    return directed;
}

void Graph::GraphInfo()
{
    cout << "Graph information" << endl;
    cout << "Number of nodes: " << n << endl;
    cout << "Number of arcs: " << m << endl;
    cout << "1 means directed. 0 means undirected." << endl
         << "Value: " << directed << endl;
}

void ShowList(const vector<NodeList>& L, unsigned& n)
{
    cout << "Node:" << endl;
    for (unsigned row = 0; row < n; row++)
    {
        cout << "[ " << row << " ]";
        if (L[row].size() == 0)
        {
            cout << "  no adjacency";
        }
        for (unsigned column = 0; column < L[row].size(); column++)
        {
            cout << "  (" << L[row][column].j + 1 << " , " << L[row][column].c << ")";
        }
        cout << endl;
    }
}

void Graph::ShowLists(int l)
{
    switch (l)
    {
    case -1:
        ShowList(PL, n);
        break;
    case 0:
        ShowList(AL, n);
        break;
    case 1:
        ShowList(SL, n);
        break;
    default:
        break;
    }
}

void Graph::ShowMatrix() // Shows the adjacency matrix, with both the adjacent nodes and their costs
{
    for (unsigned row = 0; row < n; row++)
    {
        for (unsigned column = 0; column < AL[row].size(); column++)
        {
            cout << "(" << 1 << "," << AL[row][column].c << ")" << " ";
        }
        cout << endl;
    }
}

unsigned Graph::VectorMax(vector<int>& v)
{
    int max = 0;
    for (int i = 0; i < v.size(); ++i)
    {
        if (v[i] > max && v[i] < maxint)
        {
            max = v[i];
        }
    }
    return max;
}

void Graph::ShowPath(unsigned s, unsigned i, vector<unsigned> pred)
{
    if (i != s)
    {
        ShowPath(s, pred[i], pred);
        cout << " - " << i + 1;
    }
    else
    {
        cout << i + 1;
    }
}

void Graph::dfs_num(unsigned i, vector<NodeList> L, vector<bool> &visited, vector<unsigned> &prenum, unsigned &prenum_ind, vector<unsigned> &postnum, unsigned &postnum_ind) // Recursive depth-first traversal with prenum and postnum orders
{
    visited[i] = true;
    // Assign the prenum visit order of node i
    prenum[prenum_ind++] = i + 1;
    for (unsigned j = 0; j < L[i].size(); j++)
    {
        if (!visited[L[i][j].j])
        {
            dfs_num(L[i][j].j, L, visited, prenum, prenum_ind, postnum, postnum_ind);
        }
    }
    // Assign the postnum visit order of node i
    postnum[postnum_ind++] = i + 1;
}

void Graph::DepthFirstTraversal() // Builds a depth-first traversal from a start node
{
    // Create and initialise variables and vectors
    bool first; // print
    unsigned i = 0;
    unsigned prenum_ind = 0;
    unsigned postnum_ind = 0;
    vector<bool> visited(n, false);
    vector<unsigned> prenum(n, UERROR);
    vector<unsigned> postnum(n, UERROR);
    // Ask the user for the start node of the depth-first traversal
    cout << "Building a depth-first traversal" << endl;
    while (i < 1 || n < i)
    {
        cout << "Choose the start node [1 - " << n << "] : ";
        cin >> i;
        cout << endl;
    }
    dfs_num(i - 1, AL, visited, prenum, prenum_ind, postnum, postnum_ind);
    // Print the preorder
    cout << "Visit order of the nodes in preorder" << endl;
    first = true;
    for (unsigned j = 0; j < prenum.size(); j++)
    {
        if (prenum[j] != 0 && prenum[j] != UERROR)
        {
            if (first == true)
            {
                cout << "[" << prenum[j] << "]";
                first = false;
            }
            else
            {
                cout << " -> [" << prenum[j] << "]";
            }
        }
    }
    cout << endl;
    // Print the postorder
    cout << "Visit order of the nodes in postorder" << endl;
    first = true;
    for (unsigned j = 0; j < postnum.size(); j++)
    {
        if (postnum[j] != 0 && postnum[j] != UERROR)
        {
            if (first == true)
            {
                cout << "[" << postnum[j] << "]";
                first = false;
            }
            else
            {
            cout << " -> [" << postnum[j] << "]";
            }
        }
    }
    cout << endl;
}

void Graph::bfs_num(unsigned i, vector<NodeList>  L, vector<unsigned> &pred, vector<int> &d) // Breadth-first traversal computing predecessor and distance
{
    vector<bool> visited; // Create and initialise the visited vector
    visited.resize(n, false);
    visited[i] = true;

    pred.resize(n, UERROR); // Create and initialise pred and d
    d.resize(n, maxint);
    pred[i] = i;
    d[i] = 0;

    queue<unsigned> node_queue; // Create and initialise the queue
    node_queue.push(i); // Start the traversal from node i+1

    while (!node_queue.empty()) // Runs at least once when visiting node i+1 and continues until the queue is empty
    {
        unsigned k = node_queue.front(); // Take node k+1 from the queue
        node_queue.pop(); // Remove it from the queue
        // Traverse L from node k+1
        for (unsigned j = 0; j < L[k].size(); j++)
        {
            // Go through every node u adjacent to node k+1
            // If node u has not been visited
            if (!visited[L[k][j].j])
            {
                // Visit it
                visited[L[k][j].j] = true;
                // Push it onto the queue
                node_queue.push(L[k][j].j);
                // Assign its predecessor
                pred[L[k][j].j] = k;
                // Compute its distance label
                d[L[k][j].j] = d[k] + 1;
            }
        }
        // Finished, since the queue is empty
    }
}

void Graph::BreadthFirstTraversal() // Builds a breadth-first traversal from a start node
{
    // Create and initialise variables and vectors
    unsigned i = 0;
    vector<unsigned> pred;
    vector<int> d;
    // Ask the user for the start node of the breadth-first traversal
    cout << "Building a breadth-first traversal" << endl;
    while (i < 1 || n < i)
    {
        cout << "Choose the start node [1 - " << n << "] : ";
        cin >> i;
        cout << endl;
    }
    bfs_num(i - 1, AL, pred, d);
    // Print the distance label
    cout << "Nodes by distance to the start node, in number of edges" << endl;
    for (int j = 0; j <= VectorMax(d); j++)
    {
        cout << "Distance " << j << " edges";
        for (int k = 0; k < d.size(); k++)
        {
            if (j == d[k])
            {
                cout << " : " << k + 1;
            }
        }
        cout << endl;
    }
    cout << endl;
    // Print the predecessors
    cout << "Connecting branches in the traversal" << endl;
    for (unsigned j = 0; j < n; j++)
    {
        if ((j != i - 1) && (pred[j] != UERROR))
        {
            ShowPath(i - 1, j, pred);
            cout << endl;
        }
    }
}

void Graph::Kruskal() // Builds a minimum-cost spanning tree
{
    vector<WeightedEdge> edges;

    // Load every edge from the adjacency list
    edges.resize(m);
    unsigned k = 0;
    for (unsigned i = 0; i < n; i++)
    {
        for (unsigned j = 0 ; j < AL[i].size(); j++)
        {
            if (i < AL[i][j].j)
            {
                edges[k].end1 = i;
                edges[k].end2 = AL[i][j].j;
                edges[k++].weight = AL[i][j].c;
            }
        }
    }

    // Initialise variables
    unsigned head = 0;

    int kill = 0;

    unsigned count = 0;

    int mst_weight = 0;

    // Initialise the record of connected components: each node is in its own component
    vector<unsigned> root;
    root.resize(n);
    for (unsigned q = 0; q < n; q++)
    {
        root[q] = q;
    }

    // Main loop of Kruskal's algorithm
    do
    {
        // Sort the edge vector by minimum cost
        if (head < m - 1)
        {
            for (unsigned i = head + 1; i < m; i++)
            {
                if (edges[head].weight > edges[i].weight)
                {
                    swap(edges[i], edges[head]);
                }
            }
        }
        // If the endpoints are in different connected components, merge them
        if (root[edges[head].end1] != root[edges[head].end2])
        {
            kill = root[edges[head].end1];
            for (unsigned k = 0; k < n; k++)
            {
                if (root[k] == kill)
                {
                    root[k] = root[edges[head].end2];
                }
            }
            // Increase the counter
            count++;

            cout << "Edge number " << count << " added (" << edges[head].end1 + 1 << ", "
                    << edges[head].end2 + 1 << ") with weight " << edges[head].weight << endl;
            mst_weight = mst_weight + edges[head].weight;
        }
        // Move on to the next edge
        head++;

    } while ((count < (n - 1)) && (head < m));

    if (count == (n - 1))
    {
        cout << "The weight of the minimum-cost spanning tree is: " << mst_weight << endl;
    }
    else
    {
        cout << "There is no minimum-cost spanning tree" << endl;
    }
}

void Graph::PDM() // Shortest paths from a start node: Bellman-Ford-Moore with the D'Esopo-Pape queue
{
    unsigned s = 0;
    // Ask for the start node s
    cout << "Building a shortest path" << endl;
    while (s < 1 || n < s)
    {
        cout << "Choose the start node [1 - " << n << "] : ";
        cin >> s;
        cout << endl;
    }
    const unsigned source = s - 1;
    // Successors in a directed graph; adjacent nodes otherwise
    const vector<NodeList> &L = (directed == 1) ? SL : AL;

    // in_queue tells whether a node is currently in the queue
    vector<bool> in_queue(n, false);
    // Initially, pred is null and every distance label is infinity
    vector<unsigned> pred(n, UERROR);
    vector<int> d(n, maxint);
    // Number of arcs of the current path to each node. A path with n arcs
    // repeats a node, so it can only appear through a negative-cost cycle
    vector<unsigned> arc_count(n, 0);
    pred[source] = source;
    d[source] = 0;

    deque<unsigned> node_deque;
    node_deque.push_back(source);
    in_queue[source] = true;

    while (!node_deque.empty())
    {
        // Take the first node, k, from node_deque and remove it
        unsigned k = node_deque.front();
        node_deque.pop_front();
        in_queue[k] = false;
        // For every arc (k, j)
        for (unsigned l = 0; l < L[k].size(); l++)
        {
            unsigned j = L[k][l].j;
            int ckj = L[k][l].c;
            // The current path to node j can be improved by going through k
            if (d[j] > d[k] + ckj)
            {
                bool never_queued = (pred[j] == UERROR);
                d[j] = d[k] + ckj;
                pred[j] = k;
                arc_count[j] = arc_count[k] + 1;
                if (arc_count[j] >= n)
                {
                    cout << "There is a negative-cost cycle: shortest paths are not defined" << endl;
                    return;
                }
                if (!in_queue[j])
                {
                    // D'Esopo-Pape: a new node goes to the back of the
                    // queue, a node that was already in it goes to the front
                    if (never_queued)
                    {
                        node_deque.push_back(j);
                    }
                    else
                    {
                        node_deque.push_front(j);
                    }
                    in_queue[j] = true;
                }
            }
        }
    }

    cout << "Solutions:" << endl;
    for (unsigned j = 0; j < n; j++)
    {
        if (j == source)
        {
            continue;
        }
        cout << "Shortest path from " << s << " to " << j + 1 << ": ";
        if (pred[j] == UERROR)
        {
            cout << "no path" << endl;
        }
        else
        {
            ShowPath(source, j, pred);
            cout << " (cost " << d[j] << ")" << endl;
        }
    }
}

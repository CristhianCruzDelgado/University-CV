/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 1: uninformed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 24/09/2025
 * File tools.cc: client program implementation file.
 */    

#include "tools.h"

ProgramOptions parse_args(int argc, char* argv[]) {
  if (argc == 2) if (std::string(argv[1]) == "--help") throw ShowHelp();
  if (argc != 6) throw BadArgs();

  ProgramOptions program_options;

  // search
  if (std::string(argv[1]) == "BFS") program_options.search = true;
  else if (std::string(argv[1]) == "DFS") program_options.search = false;
  else throw BadArgs();

  // start_node & goal_node
  program_options.start_node = std::stoi(argv[2]) - 1;
  program_options.goal_node = std::stoi(argv[3]) - 1;
  if (program_options.start_node < 0 || program_options.goal_node < 0) throw BadArgs();
  else if (program_options.start_node > 99 || program_options.goal_node > 99) throw BadArgs();

  // input & output
  program_options.input = std::ifstream(argv[4]);
  program_options.output = std::ofstream(argv[5]);
  if (!program_options.input.is_open() || !program_options.output.is_open()) throw BadArgs();

  return program_options;
}

Matrix read_input(ProgramOptions& program_options) {
  Matrix matrix;
  program_options.input >> matrix;
  std::cout << matrix;
  return matrix;
}

void execute_search(ProgramOptions& program_options, const Matrix& cost_matrix) {
  // print search_information
  program_options.output << "__________________________________________________\n\n";
  program_options.output << "Uniformed search: ";
  program_options.search ? program_options.output << "BFS\n" : program_options.output << "DFS\n";
  program_options.output << "Number of nodes of the graph: " << cost_matrix.get_n_nodes() << "\n";
  program_options.output << "Number of edges of the graph: " << cost_matrix.get_n_edges() << "\n";
  program_options.output << "Start node: " << (program_options.start_node + 1) << "\n";
  program_options.output << "Goal node: " << (program_options.goal_node + 1) << "\n";
  program_options.output << "__________________________________________________\n\n";

  // execute_search
  std::vector<Node> path;
  if (program_options.search) path = BFS(program_options, cost_matrix);
  else path = DFS(program_options, cost_matrix);

  // print search_result
  program_options.output << "Path: ";
  if (path.empty() || path.back().get_state() != program_options.goal_node) program_options.output << "NOT FOUND\n";
  else {
    print_vector(program_options.output, path);
    program_options.output << "Cost: " << path.back().get_path_cost() << "\n";
  }

  program_options.output << "__________________________________________________\n";
}

std::vector<Node> BFS(ProgramOptions& program_options, const Matrix& cost_matrix) { 
  // Initializations
  std::vector<Node> frontier, generated, inspected, solution;
  Node root(program_options.start_node), current_node;
  frontier.push_back(root);  
  generated.push_back(root);
  
  print_iteration(program_options.output, 0, generated, inspected);
  unsigned u = 1;

  while(!frontier.empty()) {

    // Inspect first in frontier nodes
    current_node = frontier.front();
    frontier.erase(std::remove(frontier.begin(), frontier.end(), current_node), frontier.end());
    inspected.push_back(current_node);

    // Is goal?
    if (current_node.get_state() == program_options.goal_node) {
      print_iteration(program_options.output, u, generated, inspected);
      break;
    }

    // Inspect ^^^ neighbors
    for (int neighbor_state = 0; neighbor_state < cost_matrix.get_n_nodes(); neighbor_state++) {
      double edge_cost = cost_matrix.get_matrix()[current_node.get_state()][neighbor_state];
      if (edge_cost == -1.0) continue;

      Node child(neighbor_state, new Node(current_node), edge_cost, current_node.get_depth() + 1);

      // Is path?
      bool is_path = false;
      for (Node& step_path : inspected) {
        if (child.get_state() == step_path.get_state()) {
          is_path = true;
          break;
        }
      }
      if (!is_path) {
        frontier.push_back(child);
        generated.push_back(child);
      }
    }

    print_iteration(program_options.output, u, generated, inspected);
    u++;
  }

  // Move path into solution
  solution.insert(solution.begin(), current_node);
  while (current_node.get_parent_node() != nullptr) {
    current_node = *current_node.get_parent_node();
    solution.insert(solution.begin(), current_node);
  }

  return solution;
}

std::vector<Node> DFS(ProgramOptions& program_options, const Matrix& cost_matrix) { 
  // Initializations
  std::stack<Node> frontier;
  std::vector<Node> generated, inspected, solution;
  Node root(program_options.start_node), current_node;
  frontier.push(root);  
  generated.push_back(root);

  print_iteration(program_options.output, 0, generated, inspected);
  unsigned u = 1;

  while(!frontier.empty()) {

    // Inspect first in frontier nodes
    current_node = frontier.top();
    frontier.pop();
    inspected.push_back(current_node);

    // Is goal?
    if (current_node.get_state() == program_options.goal_node) {
      print_iteration(program_options.output, u, generated, inspected);
      break;
    }

    // Inspect ^^^ neighbors
    for (int neighbor_state = cost_matrix.get_n_nodes() - 1; neighbor_state >= 0; neighbor_state--) {
      double edge_cost = cost_matrix.get_matrix()[current_node.get_state()][neighbor_state];
      if (edge_cost == -1.0) continue;

      Node child(neighbor_state, new Node(current_node), edge_cost, current_node.get_depth() + 1);

      // Is path?
      bool is_path = false;
      for (Node& step_path : inspected) {
        if (child.get_state() == step_path.get_state()) {
          is_path = true;
          break;
        }
      }
      if (!is_path) {
        frontier.push(child);
        generated.push_back(child);
      }
    }

    print_iteration(program_options.output, u, generated, inspected);
    u++;
  }

  // Move path into solution
  solution.insert(solution.begin(), current_node);
  while (current_node.get_parent_node() != nullptr) {
    current_node = *current_node.get_parent_node();
    solution.insert(solution.begin(), current_node);
  }

  return solution;
}

void print_iteration(std::ofstream& os, unsigned iteration, std::vector<Node>& v1, std::vector<Node>& v2) {
  os << "Iteration: " << iteration << "\n";
  os << "Generated nodes: ";
  print_vector(os, v1);
  os << "Inspected nodes: ";
  print_vector(os, v2);
  os << "__________________________________________________\n\n";
}

void print_vector(std::ofstream& os, const std::vector<Node>& v) {
  if (v.empty()) os << "-\n";
  for (auto i = v.begin(); i != v.end(); i++) {
    os << (i->get_state() + 1) << (std::next(i) != v.end() ? ", " : "\n"); 
  }  
}
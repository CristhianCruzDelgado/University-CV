/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 08/10/2025
 * File tools.cc: client program implementation file.
 */

// First: run A*
// Second: walk through the solution
// Third: for each step, update the maze
// Fourth: if the step is valid, continue
// Fifth: if the step is not valid, repeat the third step n times

#include "tools.h"

ProgramOptions parse_args(int argc, char* argv[]) {
  if (argc == 2) if (std::string(argv[1]) == "--help") throw ShowHelp();
  if (argc != 7) throw BadArgs();

  ProgramOptions program_options;

  program_options.input_file = std::ifstream(argv[1]);
  program_options.output_file = std::ofstream(argv[2]);
  if (!program_options.input_file.is_open() || !program_options.output_file.is_open()) throw BadArgs();

  program_options.zero_probability = std::stod(argv[3]);
  if (program_options.zero_probability < 0.0 || program_options.zero_probability > 1.0) throw BadArgs();
  program_options.one_probability = std::stod(argv[4]);
  if (program_options.one_probability < 0.0 || program_options.one_probability > 1.0) throw BadArgs();
  program_options.one_proportion = std::stoi(argv[5]);
  if (program_options.one_proportion < 0 || program_options.one_proportion > 100) throw BadArgs();
  program_options.n_max_retries = std::stoi(argv[6]);
  if (program_options.n_max_retries < 0) throw BadArgs();

  return program_options;
}

Matrix read_maze(ProgramOptions& program_options) {
  Matrix maze;
  program_options.input_file >> maze;
  program_options.input_file.close();
  maze.initial_changes();
  return maze;
}

void static_search(ProgramOptions& program_options, Matrix& maze) { 
  ProgramResults program_results = a_star(maze, maze.get_entry(), maze.get_exit());
  print_results(program_options, maze, program_results); 
}

void dynamic_search(ProgramOptions& program_options, Matrix& maze) {

  std::vector<Node> solution = std::vector<Node>();

  ProgramResults program_results {-1, maze.get_n_row(), maze.get_n_col(), maze.get_entry(), maze.get_exit(), solution, 0, 0, std::vector<Node>(), 0, std::vector<Node>(), 0, maze.get_one_proportion()}, step_results;

  Node step = Node(maze.get_entry(), maze.manhattan_heuristic(maze.get_entry()));
  solution.push_back(step);

  int i = 0, n_retry = 0;
  bool is_exit = false;

  while (n_retry <= program_options.n_max_retries) {

    if (step.get_state() == maze.get_exit()) {
      is_exit = true;
      break;
    }

    step_results = a_star(maze, step.get_state(), maze.get_exit());
    step_results.iteration = i;
    step_results.n_retries = n_retry;
    print_results(program_options, maze, step_results);

    maze.update(program_options.zero_probability, program_options.one_probability, program_options.one_proportion);

    if (step_results.path.empty()) {
      n_retry++;
      continue;
    } else n_retry = 0;

    step = step_results.path[0];
    program_results.cost += step.get_path_cost();
    step.set_parent_node(&solution.back());
    solution.push_back(step);

    i++;

  }

  if (!is_exit) solution = std::vector<Node>();

  program_results.path = solution;
  print_results(program_options, maze, program_results);
  program_options.output_file.close();
}

ProgramResults a_star(Matrix& maze, const Position& entry, const Position& exit) {

  std::vector<Node> solution = std::vector<Node>();

  ProgramResults program_results {0, maze.get_n_row(), maze.get_n_col(), entry, exit, solution, 0, 0, std::vector<Node>(), 0, std::vector<Node>(), 0, maze.get_one_proportion()};

  Node root(entry, maze.heuclidian_heuristic(entry)), current_node;

  std::vector<Node> open, aux_open, close;
  open.push_back(root);
  aux_open.push_back(root);

  int i = 0, n_node_generated = 1, n_node_inspected = 0;
  bool is_exit = false;

  while (!open.empty()) {

    i++;

    current_node = open.front();
    for (Node& open_node : open) if (open_node < current_node) current_node = open_node;
    open.erase(std::remove(open.begin(), open.end(), current_node), open.end());
    close.push_back(current_node);

    n_node_inspected++;
    if (!(maze.get_entry() == current_node.get_state()) && !(maze.get_exit() == current_node.get_state())) maze(current_node.get_state().get_row(), current_node.get_state().get_col()) = '2';

    if (current_node.get_state() == exit) {
      is_exit = true;
      break;
    }

    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {

        int neighbor_row = current_node.get_state().get_row() + i, neighbor_col = current_node.get_state().get_col() + j;

        if ((neighbor_row < 0) || (neighbor_col < 0) || (neighbor_row >= maze.get_n_row()) || (neighbor_col >= maze.get_n_col())) continue;
        if (maze(neighbor_row, neighbor_col) == '1' || maze(neighbor_row, neighbor_col) == '2' || maze(neighbor_row, neighbor_col) == '3') continue;

        int current_cost = (std::abs(i) == std::abs(j)) ? 7 : 5;

        Node neighbor(Position(neighbor_row, neighbor_col), maze.heuclidian_heuristic(Position(neighbor_row, neighbor_col)), current_cost, new Node(current_node));
        n_node_generated++;

        bool is_close = false;
        for (Node& close_node : close) if (close_node == neighbor) is_close = true;
        if (is_close) continue;

        Node* is_open = nullptr;
        for (Node& open_node : open) if (open_node == neighbor) is_open = &open_node;
        if (!is_open) {
          open.push_back(neighbor); 
          aux_open.push_back(neighbor);
        } else if (neighbor.get_path_cost() < is_open->get_path_cost()) {
          *is_open = neighbor;
        }

      }

    }

  }

  maze.clean('2');

  program_results.cost = current_node.get_path_cost();

  while (current_node.get_parent_node() != nullptr) {

    solution.insert(solution.begin(), current_node);
    current_node = *current_node.get_parent_node();

  }

  if (!is_exit) solution = std::vector<Node>();

  program_results.path = solution;
  program_results.n_generated_nodes = n_node_generated;
  program_results.generated_nodes = aux_open;
  program_results.n_inspected_nodes = n_node_inspected;
  program_results.inspected_nodes = close;
  return program_results;

}

void print_results(ProgramOptions& program_options, Matrix& maze,ProgramResults& program_results) {
  // print maze
  program_options.output_file << "Iteration: ";
  if (program_results.iteration != -1) program_options.output_file << program_results.iteration;
  else program_options.output_file << "SOLUTION";
  for (int i = 0; i < program_results.path.size(); i++) {
    if (!(maze.get_entry() == program_results.path[i].get_state()) && !(maze.get_exit() == program_results.path[i].get_state())) maze(program_results.path[i].get_state().get_row(), program_results.path[i].get_state().get_col()) = '*';
  }
  program_options.output_file << "\n\n" << maze;
  maze.clean('*');
  // print table
  //   row 1
  program_options.output_file << "\nm   n   entry   exit     path\n";
  program_options.output_file << program_results.m << "  " << program_results.n << "  " << program_results.entry << "  " << program_results.exit << "  ";
  //   row 2
  if (!program_results.path.empty()) {
    for (int i = 0; i < program_results.path.size(); i++) {
      program_options.output_file << program_results.path[i].get_state() << " ";
    }
    program_options.output_file << "\ncost  Number of generated nodes  Number of inspected nodes  Number of retries  Proportion of 1\n";
    program_options.output_file << program_results.cost << "    ";
    if (program_results.iteration != -1) {
      program_options.output_file << program_results.n_generated_nodes << "                         " << program_results.n_inspected_nodes << "                         ";
      program_options.output_file << program_results.n_retries << "                     " << program_results.one_proportion;
      //   row 3
      program_options.output_file << "\nGenerated nodes: \n";
      for (int i = 0; i < program_results.generated_nodes.size(); i++) {
        program_options.output_file << program_results.generated_nodes[i].get_state() << " ";
      }
      //   row 4
      program_options.output_file << "\nInspected nodes: \n";    
      for (int i = 0; i < program_results.inspected_nodes.size(); i++) {
        program_options.output_file << program_results.inspected_nodes[i].get_state() << " ";
      }
    } else {
      program_options.output_file << "NOT matter ...";
    }
  } else {
    program_options.output_file << "path NOT found";
  }
  program_options.output_file << "\n\n";
}
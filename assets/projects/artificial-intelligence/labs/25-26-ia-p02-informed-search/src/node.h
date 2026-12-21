/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/10/2025
 * File node.h: declaration file.
 */

#ifndef NODE_H_
#define NODE_H_

#include "position.h"

class Node {
 public:
  // Default constructor
  Node();
  // Constructor
  Node(Position, int heuristic, int path_cost = 0, Node* parent_node = nullptr);
  // Assignation operator
  Node& operator=(const Node&);
  // Destructor
  ~Node();
  // Getters
  const Position& get_state() const;
  Node* get_parent_node() const;
  const int get_path_cost() const;
  const int get_heuristic() const;
  const int get_evaluation() const;
  // Setters
  void set_state(const Position& state);
  void set_parent_node(Node* parent);
  void set_path_cost(const int cost);
  void set_heuristic(const int heuristic);
  void set_evaluation(const int evaluation);
  // Comparation operators
  bool operator==(const Node&) const;
  bool operator<(const Node&) const;

 private:
  Position state_;
  Node* parent_node_;
  int path_cost_;
  int heuristic_;
  int evaluation_;
};

#endif
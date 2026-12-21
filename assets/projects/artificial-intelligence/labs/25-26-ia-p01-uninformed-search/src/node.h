/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 1: uninformed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 26/09/2025
 * File node.h: declaration file.
 */

#ifndef NODE_H_
#define NODE_H_

class Node {
 public:
  // Default constructor
  Node();
  // Constructor
  Node(int, Node* parent_node = nullptr, int path_cost = 0, int depth = 0);
  // Copy constructor
  Node(const Node&);
  // Move constructor
  Node(Node&&);
  // Copy assigment
  Node& operator=(Node&);
  // Move assigment
  Node& operator=(Node&&);
  // Destructor
  ~Node();
  // Getters
  const int get_state() const;
  Node* get_parent_node() const;
  const int get_path_cost() const;
  const int get_depth() const;
  // Setters
  void set_state(const int&);
  void set_parent_node(Node*);
  void set_path_cost(const int&);
  void set_depth(const int&);
  // Comparation operator
  bool operator==(const Node&) const;


 private:
  int state_;
  Node* parent_node_;
  int path_cost_;
  int depth_;
};

#endif
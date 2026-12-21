/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 1: uninformed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 26/09/2025
 * File node.cc: implementation file.
 */

#include "node.h"

// Default constructor
Node::Node() {}

// Constructor
Node::Node(int state, Node* parent_node, int path_cost, int depth) 
  : state_(state), parent_node_(parent_node), depth_(depth) {
  if (parent_node_) path_cost_ = path_cost + parent_node_->get_path_cost();
  else path_cost_ = path_cost;
}

// Copy constructor
Node::Node(const Node& other) : state_(other.get_state()),
      parent_node_(other.get_parent_node()),
      path_cost_(other.get_path_cost()),
      depth_(other.get_depth()) {}

// Move constructor
Node::Node(Node&& other) : state_(other.get_state()),
      parent_node_(other.get_parent_node()),
      path_cost_(other.get_path_cost()),
      depth_(other.get_depth()) {
    other.set_parent_node(nullptr);
    other.set_path_cost(0);
    other.set_depth(0);
}

// Copy assigment
Node& Node::operator=(Node& other) {
  if (this != &other) {
    state_ = other.get_state();
    parent_node_ = other.get_parent_node();
    path_cost_ = other.get_path_cost();
    depth_ = other.get_depth();
  }
  return *this;
}

// Move assigment
Node& Node::operator=(Node&& other) {
  if (this != &other) {
    state_ = other.get_state();  
    parent_node_ = other.get_parent_node();
    path_cost_ = other.get_path_cost();
    depth_ = other.get_depth();

    other.set_parent_node(nullptr);
    other.set_path_cost(0);
    other.set_depth(0);
  }
  return *this;
}

// Destructor
Node::~Node() {}

// Getters
const int Node::get_state() const { return state_; }
Node* Node::get_parent_node() const { return parent_node_; }
const int Node::get_path_cost() const { return path_cost_; }
const int Node::get_depth() const { return depth_; }

// Setters
void Node::set_state(const int& state) { state_ = state; }
void Node::set_parent_node(Node* parent_node) { parent_node_ = parent_node; }
void Node::set_path_cost(const int& cost) { path_cost_ = cost; }
void Node::set_depth(const int& depth) { depth_ = depth; }

// Comparation operator
bool Node::operator==(const Node& other) const {
  return this->state_ == other.get_state();
}
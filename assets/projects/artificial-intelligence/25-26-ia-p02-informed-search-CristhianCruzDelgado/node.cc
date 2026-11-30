/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/10/2025
 * File node.cc: implementation file.
 */

 #include "node.h"

// Default constructor
Node::Node() {}

// Constructor
Node::Node(Position state, int heuristic, int path_cost, Node* parent_node) 
           : state_(state), heuristic_(heuristic), parent_node_(parent_node) {
  if (parent_node_) path_cost_ = path_cost + parent_node_->get_path_cost();
  else path_cost_ = path_cost;
  evaluation_ = path_cost_ + heuristic_;
}

// Assignation operator
Node& Node::operator=(const Node& other) {
  if (this != &other) {
    state_ = other.get_state();
    parent_node_ = other.get_parent_node();
    path_cost_ = other.get_path_cost();
    heuristic_ = other.get_heuristic();
    evaluation_ = other.get_evaluation();
  }
  return *this;
}

// Destructor
Node::~Node() {}

// Getters
const Position& Node::get_state() const { return state_; }
Node* Node::get_parent_node() const { return parent_node_; }
const int Node::get_path_cost() const { return path_cost_; }
const int Node::get_heuristic() const { return heuristic_; }
const int Node::get_evaluation() const { return evaluation_; }

// Setters
void Node::set_state(const Position& state) { state_ = state; }
void Node::set_parent_node(Node* parent) { parent_node_ = parent; }
void Node::set_path_cost(const int cost) { path_cost_ = cost; }
void Node::set_heuristic(const int heuristic) { heuristic_ = heuristic; }
void Node::set_evaluation(const int evaluation) { evaluation_ = evaluation; }

// Comparation operators
bool Node::operator==(const Node& node) const {
  return this->state_ == node.get_state();
}

bool Node::operator<(const Node& node) const {
  return this->evaluation_ < node.get_evaluation();
}


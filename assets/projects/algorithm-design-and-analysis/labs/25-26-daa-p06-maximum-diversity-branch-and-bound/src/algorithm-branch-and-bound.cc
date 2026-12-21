#include "../include/algorithm-branch-and-bound.h"
#include "../include/instance-MDP.h"
#include "../include/solution-MDP.h"
#include "../include/distances.h"
#include "../include/timer.h"

AlgorithmBranchAndBound::AlgorithmBranchAndBound(
  const int m,
  const double& lower_bound,
  const double& upper_bound
) : 
  m_(m),
  lower_bound_(lower_bound), 
  upper_bound_(upper_bound) {}

Solution* AlgorithmBranchAndBound::solve(const Instance* instance) const {
  if (instance == nullptr) {
    throw std::invalid_argument("Instance cannot be null");
  }
  const InstanceMDP* instanceMDP = dynamic_cast<const InstanceMDP*>(instance);
  if (instanceMDP == nullptr) {
    throw std::invalid_argument("Instance must be of type InstanceMDP");
  }

  const int n = instanceMDP->getN();
  if (m_ >= n) {
    throw std::invalid_argument("m must be less than n");
  }

  // Each node in the search tree represents a partial solution.
  // - selected:        elements already fixed in this partial solution
  // - candidates:      elements still available to be added (always with
  //                    index greater than the last selected, to avoid
  //                    generating duplicate solutions)
  // - objective_value: sum of distances between all pairs in selected
  // - upper_bound:     optimistic estimate of the best complete solution
  //                    reachable from this node. Unlike the global upper
  //                    bound, this is compute locally for each node.
  struct Node {
    std::vector<int> selected;
    std::vector<int> candidates;
    double objective_value;
    double upper_bound;

    bool operator<(const Node& other) const {
      return upper_bound < other.upper_bound;
    }
  };

  Timer timer;
  timer.begin();

  int generated_nodes = 0;

  double lower_bound = lower_bound_;
  double upper_bound = upper_bound_;

  std::vector<int> solution;
  solution.reserve(m_);

  std::vector<int> candidates(n);
  for (int i = 0; i < n; ++i) {
    candidates[i] = i;
  }

  double objective_value = 0.0;

  double node_upper_bound = heuristicUpperBound(solution, candidates, objective_value, instanceMDP);

  Node start = { solution, candidates, objective_value, node_upper_bound };
  ++generated_nodes;

  std::priority_queue<Node> queue;
  queue.push(start);

  while (!queue.empty()) {
    Node current = queue.top();
    queue.pop();

    upper_bound = current.upper_bound;

    // if (verbose) descomment the following line to print the bounds at each step
    // std::cout << "Bounds: (" << lower_bound << " --- S* --- " << upper_bound << ")\n";

    // Lazy pruning: the upper bound was valid when this node was enqueued,
    // but the lower bound may have grown since then. If the node can no longer
    // beat the best known solution, discard it.
    if (current.upper_bound < lower_bound) {
      continue;
    }

    // Complete solution: try to update the best known solution.
    if ((int)current.selected.size() == m_) {
      if (current.objective_value >= lower_bound) {
        lower_bound = current.objective_value;
        solution = current.selected;

        // if (verbose) descomment the following line to print the bounds at each step
        // std::cout << "Bounds: (" << lower_bound << " --- S* --- " << upper_bound << ")\n";
      }
      continue;
    }

    // Expand: generate one child node per candidate.
    // We only consider candidates with index greater than the last selected
    // element to guarantee that each subset is generated exactly once
    // (combinations, not permutations).
    int last_selected = current.selected.empty() ? -1 : current.selected.back();
    for (const int i : current.candidates) {
      if (i <= last_selected) {
        continue;
      }

      std::vector<int> child_selected = current.selected;
      child_selected.push_back(i);

      std::vector<int> child_candidates;
      child_candidates.reserve(current.candidates.size());
      for (int c : current.candidates) {
        if (c > i) {
          child_candidates.push_back(c);
        }
      }

      double child_objective_value = current.objective_value;
      const std::vector<double>& coords_i = instanceMDP->getCoordsNode(i);
      for (int s : current.selected) {
        const std::vector<double>& coords_s = instanceMDP->getCoordsNode(s);
        child_objective_value += MDP::distance(coords_i, coords_s);
      }

      double child_upper_bound = heuristicUpperBound(child_selected, child_candidates,
        child_objective_value, instanceMDP);

      Node child = { child_selected, child_candidates, child_objective_value, child_upper_bound };
      ++generated_nodes;

      // Early pruning: if this child cannot beat the best known solution,
      // do not even enqueue it.
      if (child.upper_bound < lower_bound) {
        continue;
      }

      queue.push(child);
    }
  }

  std::cout << "Generated nodes: " << generated_nodes << "\n";

  timer.end();

  return new SolutionMDP(instanceMDP, solution, timer.elapsed());
}

// Computes the UB23 upper bound for a partial solution (Martí et al., 2010).
//
// Given the selected elements and the remaining candidates, we need to choose
// `m - |selected|` more elements to complete the solution. The true additional 
// contribution of those elements to the objective function (z1) has two parts:
//
//   z2: distances between each new element and the already selected ones.
//   z3: distances among the new elements themselves.
//
// Because we do not know which combination will be chosen, we bound each part
// optimistically and then merge them into a single score per candidate:
//
//   zSel(v)   = sum of distances from v to every element in selected.
//               This is the exact z2 contribution of v if it were added now.
//
//   zUnsel(v) = 0.5 * sum of the remaining largest distances from v to the
//               other candidates. The factor 0.5 avoids counting each pair
//               (u,v) two times when we later sum over all chosen candidates.
//               This overestimates z3 because it assumes the best
//               remaining neighbours are always available, regardless of
//               which other elements are ultimately selected.
//
//   z(v) = zSel(v) + zUnsel(v)
//
// We rank all candidates by z(v) in descending order and sum the top
// remaining values. This is UB23: a valid upper bound on z2 + z3 for any
// complete solution extending the current partial solution.
// The funcion returns z1 + UB23.
double AlgorithmBranchAndBound::heuristicUpperBound(
  const std::vector<int>& selected,
  const std::vector<int>& candidates,
  double objective_value,
  const InstanceMDP* instanceMDP
) const {
  const int remaining = m_ - (int)selected.size();

  std::vector<double> contributions;
  contributions.reserve(candidates.size());

  for (const int i : candidates) {
    const std::vector<double>& coords_i = instanceMDP->getCoordsNode(i);

    double zSel = 0.0;
    for (const int s : selected) {
      const std::vector<double>& coords_s = instanceMDP->getCoordsNode(s);
      zSel += MDP::distance(coords_i, coords_s);
    }

    std::vector<double> distances_between_candidates;
    distances_between_candidates.reserve(candidates.size() - 1);
    for (const int c : candidates) {
      if (i != c) {
        const std::vector<double>& coords_c = instanceMDP->getCoordsNode(c);
        distances_between_candidates.push_back(MDP::distance(coords_i, coords_c));
      }
    }

    std::sort(distances_between_candidates.rbegin(), distances_between_candidates.rend());

    double zUnsel = 0.0;
    const int take = std::min((int)distances_between_candidates.size(), remaining - 1);
    for (int t = 0; t < take; ++t) {
      zUnsel += distances_between_candidates[t] / 2.0;
    }

    contributions.push_back(zSel + zUnsel);
  }

  std::sort(contributions.begin(), contributions.end(), std::greater<double>());

  for (int j = 0; j < remaining && j < (int)contributions.size(); ++j) {
    objective_value += contributions[j];
  }

  return objective_value;
}

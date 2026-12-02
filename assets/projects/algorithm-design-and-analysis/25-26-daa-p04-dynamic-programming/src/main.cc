/**
 ** Universidad de La Laguna
 * Degree: Bachelor's Degree in Computer Engineering
 * Subject: Algorithm Design and Analysis
 * Practice 03|04: Employee scheduling
 * Authors: 
 *   Cristhian Adoney Cruz Delgado
 *   Michelangelo Da Cruz Bochicchio
 * Emails: 
 *   alu0101648293@ull.edu.es
 *   alu0101651217@ull.edu.es
 * Description: plans employee schedules
 */

#include "factory/loader.h"
#include "factory/loader-employee-day-shift.h"
#include "factory/loader-algorithm.h"
#include "instances/instance.h"
#include "algorithms/algorithm.h"
#include "tools/timer.h"
#include "solutions/solution.h"
#include "tools/table.h"
#include "algorithms/newalgoritm.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <filesystem>

const char* HELP_MESSAGE = "\nHelp: This program plans employee schedules.                                  \
                            \nTry: ./planificar-empleados                             ~ Executable          \
                            \n../test/instance_horizonXX_employeesXX_shifXX_00[0|1].json ~ Input Instance File \
                            \n../test/divide_[divide_|and_dynamic|and_greedy].json       ~ Input Algorithm File\n";

int main(int argc, char* argv[]) {
  try {
    if (argc == 2 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help")) {
      std::cout << HELP_MESSAGE; 
      return 0;
    }
    if (argc != 3) throw std::invalid_argument("Missing arguments");

    std::string pathFileOut = "../output/" + std::filesystem::path(argv[1]).stem().string() + "_schedule.txt";

    Loader<Instance>* loIn = new LoaderEmployeeDayShift();
    Instance* instance = loIn->load(std::string(argv[1]));

    Loader<Algorithm>* loAl = new LoaderAlgorithm();
    Algorithm* algorithm = loAl->load(std::string(argv[2]));

    instance->setAlgorithm(algorithm);

    Timer* timer = new Timer();
    timer->begin();

    Solution* solution = instance->execute();

    timer->end();

    Table* table = new Table(instance, solution, timer->elapsed());
    table->printSchedule(pathFileOut);
    table->printSummary();

    // modificacion
    // Algorithm* newalgorithm = new NewAlgorithm();
    // for (int i = 0; i < 100; ++i) {
    //   Solution* newsolution = newalgorithm->solve(solution);
    //   if (newsolution->objectiveFunction(instance) > solution->objectiveFunction(instance)) solution = newsolution;
    // }

    delete loIn;
    delete loAl;
    delete instance;
    delete algorithm;
    delete timer;
    delete solution;
    delete table;

  } catch (const std::exception& e) {
    std::cerr << "\nerror: " << e.what() << "\n";
    return -1;
  } catch (...) {
    std::cerr << "\nerror: ...\n";
    return -1;
  }
  return 0;
}
#include "newalgoritm.h" // declaration

#include "../instances/employees-days-shifts.h"
#include "../solutions/schedule.h"

Solution* NewAlgorithm::solve(Solution* S) const {
	Schedule* sch = dynamic_cast<Schedule*>(S);
  if (!sch) throw std::runtime_error("Bad pointer: solution null. Table::Table");
  auto schedule = sch->getSchedule();
	int numE = schedule.size();
	int days = schedule[0].size();

	std::random_device rd;
  std::mt19937 gen(rd());
	std::uniform_int_distribution<int> distDay(0, days);
  std::uniform_int_distribution<int> distEmloyees(0, numE);

	int randomDay = distDay(gen);
	int randomEmployee1 = distEmloyees(gen);
	int randomEmployee2 = distEmloyees(gen);

	std::swap(schedule[randomEmployee1][randomDay], schedule[randomEmployee2][randomDay]);
	return new Schedule(schedule);

}
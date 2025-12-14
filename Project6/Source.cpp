#include "Algorithms.h"
#include <iomanip>

void FCFS(const vector<Process>& joblist, vector<Process>& complete, int& total_time, double& total_waiting,int& total_switch) {
	total_time = 0;
	total_waiting = 0.0;
	total_switch = 0;

	if (joblist.empty()) return;

	queue<int> q; // store indices so we don't mutate original processes
	for (size_t i = 0; i < joblist.size(); ++i) q.push((i));

	int current_time = 0;

	while (!q.empty()) {
		int idx = q.front(); q.pop();
		const Process& orig = joblist[idx];

		// start when CPU is free or when process arrives
		int start_time = (current_time > orig.arrival_time) ? current_time : orig.arrival_time;
		int waiting = start_time - orig.arrival_time;
		total_waiting += waiting;

		current_time = start_time + orig.cpu_time; // run to completion

		// push a copy of the process into complete and store completion time in arrival_time
		Process finished = orig;
		finished.arrival_time = current_time; // treat as completion time for display_results
		complete.push_back(finished);
		total_switch++;
	}

	total_time = current_time+(total_switch*5);
}
void Roundrobin(const vector<Process>& joblist, vector<Process>& complete, int& total_time, double& total_waiting, int& total_switch, int time_quantum) {
	total_time = 0;
	total_waiting = 0.0;
	total_switch = 0;

	if (joblist.empty()) return;

	int n = static_cast<int>(joblist.size());
	vector<int> remaining(n);
	for (int i = 0; i < n; ++i) remaining[i] = joblist[i].cpu_time;

	queue<int> q; // queue of indices
	size_t index = 0; // next arrival to consider
	int current_time = 0;

	// enqueue processes that arrive at or before time 0
	while (index < joblist.size() && joblist[index].arrival_time <= current_time) {
		q.push(static_cast<int>(index++));
	}

	int prev_pid = -1;
	int switch_count = 0;
	int last_completion = 0;

	while (index < joblist.size() || !q.empty()) {
		if (q.empty()) {
			// fast-forward to next arrival
			current_time = joblist[index].arrival_time;
			q.push(static_cast<int>(index++));
		}

		int i = q.front(); q.pop();

		// count a context switch when CPU actually switches from a previous running pid
		if (prev_pid != -1 && prev_pid != i) ++switch_count;
		prev_pid = i;

	
		int exec = (remaining[i] > time_quantum) ? time_quantum : remaining[i];
		remaining[i] -= exec;
		current_time += exec;

		// enqueue any processes that arrived during execution
		while (index < joblist.size() && joblist[index].arrival_time <= current_time) {
			q.push(static_cast<int>(index++));
		}

		if (remaining[i] > 0) {
			// not finished -> requeue
			q.push(i);
		}
		else {
			// finished -> compute waiting and record completion
			int completion_time = current_time;
			int waiting_time = completion_time - joblist[i].arrival_time - joblist[i].cpu_time;
			total_waiting += waiting_time;
			if (completion_time > last_completion) last_completion = completion_time;

			Process finished = joblist[i];
			finished.arrival_time = completion_time; // store completion time for display
			complete.push_back(finished);
		}
	}

	// total time = last completion time
	total_switch = switch_count;
	total_time = last_completion + (total_switch * 5);
}
void display_results(const vector<Process>& complete, const vector<Process>& original_jobs, int total_time, double total_waiting,int context_switches) {
	if (complete.empty()) {
		cout << "No completed processes.\n";
		return;
	}

	double average = total_waiting /(complete.size());

	double total_burst = 0.0;
	for (const auto& p : original_jobs) total_burst += p.cpu_time;

	double efficiency = (total_time > 0) ? (total_burst / (total_time)) * 100.0 : 0.0;

	cout << "Total time required is " << total_time << " units." << endl;
	cout << "Average waiting time is " << average << " units." << endl;
	cout << "CPU Efficiency is " << efficiency << "%" << endl;

	// iterate over completed processes — `finished` is declared here
	for (const auto& finished : complete) {
		int completion_time = finished.arrival_time; // your code stores completion in arrival_time

		// find original process by name
		const Process* orig = nullptr;
		for (const auto& o : original_jobs) {
			if (o.name == finished.name) { orig = &o; break; }
		}

		if (!orig) {
			cout << "Process " << finished.name << " - Completion: " << completion_time << " (original data not found)\n";
			continue;
		}

		int service_time = orig->cpu_time;
		int turnaround = completion_time - orig->arrival_time;
		int waiting = turnaround - service_time;

		cout << "Process " << finished.name << ":\n";
		cout << "  Completion Time: " << service_time << '\n';
		cout << "  Turnaround Time: " << turnaround << '\n';
	}
}
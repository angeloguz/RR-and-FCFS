#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <string>
using namespace std;
struct Process{
	int name;
	int arrival_time;
	int cpu_time;
	Process() {
		name = 0;
		arrival_time = 0;
		cpu_time = 0;
	}
};
void FCFS(const vector<Process>& joblist, vector<Process>& complete, int& total_time, double& total_waiting, int& total_switch);
void Roundrobin(const vector<Process>& joblist, vector<Process>& complete, int& total_time, double& total_waiting, int& total_switch, int time_quantum);
void display_results(const vector<Process>& complete, const vector<Process>& original_jobs, int total_time, double total_waitin,int context_switches);
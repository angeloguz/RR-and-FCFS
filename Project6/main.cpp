#include "Algorithms.h"
#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;
int main() {
	vector<Process> joblist;//create a vector to store processes

	ifstream infile("processes.txt");//open file to read processes
	if (!infile) {
		cout << "Error opening file!" << endl;//error if file cannot be opened
		return 1;
	}

	int n;
	if(!(infile>>n)){
		cerr << "Invalid file format: unable to read number of processes." << endl;
		return 1;
	joblist.reserve(n);
		
	}
	for (int i = 0; i < n; ++i) {
		int name, arrival, cpu;
		if (!(infile >> name >> arrival >> cpu)) {
			cerr << "Invalid or incomplete line for process " << i << endl;
			return 1;
		}
			Process p;
			p.name = name;
			p.arrival_time = arrival;
			p.cpu_time = cpu;
			joblist.push_back(p);
		}
	//vectors to hold results
	vector<Process> complete_FCFS;
	vector<Process> complete_RR;

	//stats for FCFS
	int total_time_FCFS = 0;
	double total_waiting_FCFS = 0.0;
	int context_switches_FCFS = 0;

	//stats for RR
	int total_time_RR = 0;
	double total_waiting_RR = 0.0;
	int time_quantum = 10;
	int context_switches_RR = 0;

	//run algorithms
	FCFS(joblist, complete_FCFS, total_time_FCFS, total_waiting_FCFS,context_switches_FCFS);
	Roundrobin(joblist, complete_RR, total_time_RR, total_waiting_RR,context_switches_RR, time_quantum);

	//display results
	cout << "FIRST COME FIRST SERVE (FCFS) RESULTS:" << endl;
	display_results( complete_FCFS, joblist, total_time_FCFS, total_waiting_FCFS,context_switches_FCFS);
	cout << "ROUND ROBIN (RR) RESULTS:" << endl;
	display_results(complete_RR, joblist, total_time_RR, total_waiting_RR,context_switches_RR);
	return 0;
}
	
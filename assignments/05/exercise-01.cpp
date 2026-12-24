#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;


struct Process
{
    int pid;           
    int arrival_time;  
    int burst_time;    
    int completion_time;
    int turnaround_time;
    int waiting_time;   
};


bool compareArrival(Process p1, Process p2)
{
    return p1.arrival_time < p2.arrival_time;
}

void calculateTimes(vector<Process>& processes)
{
    int current_time = 0;

    for (int i = 0; i < processes.size(); i++)
    {
        if (current_time < processes[i].arrival_time)
        {
            current_time = processes[i].arrival_time;
        }
        processes[i].completion_time = current_time + processes[i].burst_time;
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
        current_time = processes[i].completion_time;
    }
}

void printResults(vector<Process>& processes)
{
    cout << setw(15) << "Process   " << setw(15) << "Arrival Time" << setw(15) << "Burst Time";
    cout << setw(15) << "C.T   " << setw(15) << "TAT   " << setw(15) << "W.T    \n";

    double avg_turnaround = 0, avg_waiting = 0;

    for (int i = 0; i < processes.size(); i++)
    {
        cout << setw(15) << processes[i].pid << setw(15) << processes[i].arrival_time;
        cout << setw(15) << processes[i].burst_time << setw(15) << processes[i].completion_time;
        cout << setw(15) << processes[i].turnaround_time << setw(15) << processes[i].waiting_time << endl;

        avg_turnaround += processes[i].turnaround_time;
        avg_waiting += processes[i].waiting_time;
    }

    avg_turnaround /= processes.size();
    avg_waiting /= processes.size();

    cout << "\Avg TAT: " << avg_turnaround << endl;
    cout << "Avg W.T: " << avg_waiting << endl;
}



int main()
{
    int n;
    cout << "Enter the no. of processes: ";
    cin >> n;

    vector<Process> processes(n);

    for (int i = 0; i < n; i++)
    {
        processes[i].pid = i + 1;
        cout << "\nFor Process P" << i + 1 << ":\n";
        cout << "Enter Arrival Time: ";
        cin >> processes[i].arrival_time;
        cout << "Enter Burst Time: ";
        cin >> processes[i].burst_time;
    }

    sort(processes.begin(), processes.end(), compareArrival);
    calculateTimes(processes);

    printResults(processes);

    system("pause");
    return 0;
}

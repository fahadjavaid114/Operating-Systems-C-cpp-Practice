#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <string> 
using namespace std;

struct Process
{
    int pid;                 
    int burst_time;          
    int remaining_time;      
    int arrival_time;        
    int completion_time;     
    int turnaround_time;     
    int waiting_time;        
};

void roundRobinScheduling(vector<Process>& processes, int time_quantum)
{
    int n = processes.size();
    int current_time = 0;

    queue<int> ready_queue;
    vector<bool> completed(n, false);
    vector<pair<int, int>> gantt_chart;
    vector<bool> in_queue(n, false);

    for (int i = 0; i < n; i++)
    {
        if (processes[i].arrival_time == 0)
        {
            ready_queue.push(i);
            in_queue[i] = true;
        }
    }

    while (true)
    {
        bool all_completed = true;
        for (int i = 0; i < n; i++)
        {
            if (!completed[i])
            {
                all_completed = false;
                break;
            }
        }
        if (all_completed || ready_queue.empty() && current_time >= processes[n - 1].arrival_time)
        {
            break;
        }
        if (ready_queue.empty())
        {
            current_time++;

            for (int i = 0; i < n; i++)
            {
                if (!completed[i] && !in_queue[i] && processes[i].arrival_time <= current_time)
                {
                    ready_queue.push(i);
                    in_queue[i] = true;
                }
            }
            continue;
        }

        int idx = ready_queue.front();
        ready_queue.pop();
        in_queue[idx] = false;

        int execution_time = min(time_quantum, processes[idx].remaining_time);
        gantt_chart.push_back({ processes[idx].pid, current_time });
        current_time += execution_time;
        processes[idx].remaining_time -= execution_time;

        for (int i = 0; i < n; i++)
        {
            if (!completed[i] && !in_queue[i] && processes[i].arrival_time <= current_time && i != idx)
            {
                ready_queue.push(i);
                in_queue[i] = true;
            }
        }
        if (processes[idx].remaining_time == 0)
        {
            completed[idx] = true;
            processes[idx].completion_time = current_time;
            processes[idx].turnaround_time = processes[idx].completion_time - processes[idx].arrival_time;
            processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
        }
        else
        {
            ready_queue.push(idx);
            in_queue[idx] = true;
        }
    }

    cout << "\nGantt Chart:\n";
    cout << "|";
    for (int i = 0; i < gantt_chart.size(); i++)
    {
        cout << " P" << gantt_chart[i].first << " |";
    }
    cout << endl;

    cout << gantt_chart[0].second;
    for (int i = 0; i < gantt_chart.size(); i++)
    {
        int end_time;
        if (i == gantt_chart.size() - 1)
        {
            for (int j = 0; j < n; j++)
            {
                if (processes[j].pid == gantt_chart[i].first)
                {
                    end_time = processes[j].completion_time;
                    break;
                }
            }
        }
        else
        {
            end_time = gantt_chart[i + 1].second;
        }

        int width = 3;  
        if (gantt_chart[i].first >= 10)
        {
            width = 4;  
        }

        cout << "    " << end_time;
    }
    cout << endl;
}


void printResults(vector<Process>& processes)
{
    cout << "\nRound Robin:\n";
    cout << setw(15) << "Process ID" << setw(15) << "Burst Time" << setw(15) << "Completion";
    cout << setw(15) << "Turnaround" << setw(15) << "Waiting" << endl;

    double avg_turnaround = 0, avg_waiting = 0;

    for (int i = 0; i < processes.size(); i++)
    {
        cout << setw(15) << processes[i].pid << setw(15) << processes[i].burst_time;
        cout << setw(15) << processes[i].completion_time << setw(15) << processes[i].turnaround_time;
        cout << setw(15) << processes[i].waiting_time << endl;

        avg_turnaround += processes[i].turnaround_time;
        avg_waiting += processes[i].waiting_time;
    }

    avg_turnaround /= processes.size();
    avg_waiting /= processes.size();

    cout << "\nAvg TAT: " << avg_turnaround << endl;
    cout << "Avg W.T: " << avg_waiting << endl;
}



int main()
{
    int n, time_quantum;
    cout << "Enter the no. of processes: ";
    cin >> n;

    vector<Process> processes(n);

    for (int i = 0; i < n; i++)
    {
        processes[i].pid = i + 1;
        cout << "\nFor Process P" << i + 1 << ":" << endl;
        cout << "Enter Arrival Time: ";
        cin >> processes[i].arrival_time;
        cout << "Enter Burst Time: ";
        cin >> processes[i].burst_time;
        processes[i].remaining_time = processes[i].burst_time;
    }

    cout << "\nEnter Time Quantum: ";
    cin >> time_quantum;
    roundRobinScheduling(processes, time_quantum);

    printResults(processes);

    system("pause");
    return 0;
}

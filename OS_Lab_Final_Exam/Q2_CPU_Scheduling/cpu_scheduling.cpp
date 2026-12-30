
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Process
{
    string name;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int waiting;
};

void FCFS()
{
    vector<Process> p = {
        {"P1", 0, 5, 5, 0, 0},
        {"P2", 1, 2, 2, 0, 0},
        {"P3", 6, 2, 2, 0, 0}
    };

    sort(p.begin(), p.end(), [](Process a, Process b) {
        return a.arrival < b.arrival;
    });

    int time = 0;
    float total = 0;

    cout << "\n========== FCFS SCHEDULING ==========\n";

    cout << "\nGantt Chart:\n";

    for (int i = 0; i < p.size(); i++)
    {
        if (time < p[i].arrival)
            time = p[i].arrival;

        cout << "|" << p[i].name << " ";
        time += p[i].burst;

        p[i].completion = time;
        p[i].waiting = time - p[i].arrival - p[i].burst;

        total += p[i].waiting;
    }

    cout << "|\n0     5     7     9\n";

    cout << "\nWaiting Times:\n";

    for (int i = 0; i < p.size(); i++)
    {
        cout << p[i].name << ": "
             << p[i].waiting << " ms\n";
    }

    cout << "Average Waiting Time: "
         << total / p.size() << " ms\n";
}

void SRTF()
{
    vector<Process> p = {
        {"P1", 0, 5, 5, 0, 0},
        {"P2", 1, 2, 2, 0, 0},
        {"P3", 6, 2, 2, 0, 0}
    };

    int time = 0;
    int completed = 0;
    float total = 0;

    vector<string> chart;
    vector<int> times;

    times.push_back(0);

    cout << "\n========== SRTF SCHEDULING ==========\n";

    while (completed < p.size())
    {
        int shortest = -1;

        for (int i = 0; i < p.size(); i++)
        {
            if (p[i].arrival <= time && p[i].remaining > 0)
            {
                if (shortest == -1 ||
                    p[i].remaining < p[shortest].remaining)
                {
                    shortest = i;
                }
            }
        }

        if (shortest == -1)
        {
            time++;
            continue;
        }

        if (chart.empty() || chart.back() != p[shortest].name)
        {
            chart.push_back(p[shortest].name);
            times.push_back(time);
        }

        p[shortest].remaining--;
        time++;

        if (p[shortest].remaining == 0)
        {
            p[shortest].completion = time;
            p[shortest].waiting =
                time - p[shortest].arrival - p[shortest].burst;

            total += p[shortest].waiting;
            completed++;
        }

        times.back() = time;
    }

    cout << "\nGantt Chart:\n";

    for (int i = 0; i < chart.size(); i++)
    {
        cout << "|" << chart[i] << " ";
    }

    cout << "|\n";

    for (int i = 0; i < times.size(); i++)
    {
        cout << times[i] << "    ";
    }

    cout << "\n\nWaiting Times:\n";

    for (int i = 0; i < p.size(); i++)
    {
        cout << p[i].name << ": "
             << p[i].waiting << " ms\n";
    }

    cout << "Average Waiting Time: "
         << total / p.size() << " ms\n";
}

int main()
{
    FCFS();
    SRTF();

    return 0;
}

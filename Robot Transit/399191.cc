//399191.cc
//Lars Hajagos Clausen
//V1.0
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct RobotTransit
{
    size_t arrival;
    size_t destination;
    RobotTransit(size_t arrival_terminal, size_t destination_terminal):
        arrival(arrival_terminal), destination(destination_terminal) {}
};

struct RobotScanner
{
    bool empty;
    size_t destination;
};

struct ScannerStats
{
    size_t nb_cycles;
    size_t tot_displacement;
    vector<double> queue_wait_times;
};

bool valid_cycle_entry(string input);

size_t valid_nb_lines(int input);

vector<RobotTransit> create_transit_demands(size_t nb_queues);

vector<queue<size_t>> construct_arrival_queues(
    const vector<RobotTransit> &transit_demands, size_t nb_queues);

void display_inital_state(const vector<queue<size_t>> &arrival_queues);

ScannerStats neqli_scanner(const vector<queue<size_t>> &arrival_queues,
                           const bool show_cycles);

ScannerStats faneqli_scanner(const vector<queue<size_t>> &arrival_queues,
                             const bool show_cycles);

bool queues_empty(const vector<queue<size_t>> &queues);

void empty_scanner(RobotScanner &Scanner, const int current_scanner_index,
                   bool &robot_exit);

void neqli_fill_scanner(vector<queue<size_t>> &queues, RobotScanner &Scanner,
                        ScannerStats &Stats, const int current_scanner_index,
                        bool &robot_entry);

void faneqli_fill_scanner(vector<queue<size_t>> &queues, RobotScanner &Scanner,
                          ScannerStats &Stats, const int current_scanner_index,
                          bool &robot_entry, vector<bool> &done);

void fill_scanner_logic(vector<queue<size_t>> &queues, RobotScanner &Scanner,
                        ScannerStats &Stats, const int current_scanner_index,
                        bool &robot_entry);

int move_scanner(vector<queue<size_t>> &queues, RobotScanner &Scanner,
                 ScannerStats &Stats, int current_scanner_index,
                 const int prev_iscan, const vector<bool> &done);

int find_lowest_non_empty_queue(const vector<queue<size_t>> &arrival_queues,
                                const vector<bool> &done);

void display_stats(ScannerStats neqli_stats, ScannerStats faneqli_stats);

bool round_over_check(const vector<bool> &done);

bool check_range(size_t val, size_t min, size_t max);

void valid_transit_demand(int arrival, int destination, size_t nb_queues);

vector<bool> create_done_vector(const vector<queue<size_t>> &arrival_queues);

vector<double> get_intial_queue_sizes(const vector<queue<size_t>> &arrival_queues);

void show_cycle(int prev_iscan, int current_scanner_index, bool robot_exit,
                bool robot_entry);

void calculate_average_times(ScannerStats &Stats,
                             const vector<double> &initial_queue_sizes);

void print_error(string message);

int main()
{
    // Get and validate show_cycle input and amount of queues input
    string cycle_input("");
    cin >> cycle_input;
    bool show_cycles(valid_cycle_entry(cycle_input));

    int nb_queues_input(0);
    cin >> nb_queues_input;
    size_t nb_queues(valid_nb_lines(nb_queues_input));

    // validate and use rest of inputs to create vector containing
    // arrival,destination pairs for each robot
    vector<RobotTransit> transit_demands = create_transit_demands(nb_queues);

    cout << "Etat initial" << endl;

    vector<queue<size_t>> 
        arrival_queues = construct_arrival_queues(transit_demands, nb_queues);

    display_inital_state(arrival_queues);

    ScannerStats neqli_stats = neqli_scanner(arrival_queues, show_cycles);
    ScannerStats faneqli_stats = faneqli_scanner(arrival_queues, show_cycles);
    display_stats(neqli_stats, faneqli_stats);

    return 0;
}

bool valid_cycle_entry(string input)
{
    if (input == "SHOW_CYCLES")
    {
        return true;
    }
    else if (input == "SHOW_NO_CYCLE")
    {
        return false;
    }
    else
    {
        const string BAD_DISPLAY_TYPE("Error: must be SHOW_CYCLES or SHOW_NO_CYCLE");
        print_error(BAD_DISPLAY_TYPE);
    }
    return false;
}

size_t valid_nb_lines(int input)
{
    if (input <= 0)
    {
        const string BAD_QUEUE_NB(
            "Error: the number of queues must be strictly positive");
        print_error(BAD_QUEUE_NB);
    }
    return input;
}
// read the cin and validate transit demand pairs, if valid we add the pair as a
// RobotTransit struct to a vector.
vector<RobotTransit> create_transit_demands(size_t nb_queues)
{
    vector<RobotTransit> transit_demands;
    while (true)
    {
        int arrival, destination;
        cin >> arrival >> destination;
        if (arrival < 0 or destination < 0)
        {
            break;
        }
        valid_transit_demand(arrival, destination, nb_queues);
        transit_demands.push_back(RobotTransit(arrival, destination));
    }
    return transit_demands;
}

vector<queue<size_t>>
    construct_arrival_queues(const vector<RobotTransit> &transit_demands,
                             size_t nb_queues)
{
    vector<queue<size_t>> arrival_queues(nb_queues);
    for (size_t i = 0; i < transit_demands.size(); ++i)
    {
        size_t arrival_queue = transit_demands[i].arrival;
        arrival_queues[arrival_queue].push(transit_demands[i].destination);
    }
    return arrival_queues;
}

void display_inital_state(const vector<queue<size_t>> &arrival_queues)
{
    for (size_t i(0); i < arrival_queues.size(); ++i)
    {
        cout << i;
        queue<size_t> temp_q = arrival_queues[i];
        bool first = true;
        if (!temp_q.empty())
        {
            cout << "\t";
        }
        while (!temp_q.empty())
        {
            if (!first)
            {
                cout << " ";
            }
            cout << temp_q.front();
            temp_q.pop();
            first = false;
        }
        cout << endl;
    }
}

ScannerStats neqli_scanner(const vector<queue<size_t>> &arrival_queues,
                           const bool show_cycles)
{
    int current_scanner_index(0);
    RobotScanner Scanner = {true, 0};
    vector<queue<size_t>> queues = arrival_queues;
    ScannerStats Stats = {0, 0, vector<double>(queues.size(), 0)};
    vector<double> initial_queue_sizes = get_intial_queue_sizes(arrival_queues);
    if (show_cycles)
    {
        cout << "NEQLI" << endl;
    }
    while (!queues_empty(queues) or !Scanner.empty)
    {
        Stats.nb_cycles++;
        bool robot_exit = false, robot_entry = false;

        empty_scanner(Scanner, current_scanner_index, robot_exit);
        int prev_iscan = current_scanner_index;

        neqli_fill_scanner(queues, Scanner, Stats, current_scanner_index, robot_entry);

        vector<bool>false_done_vector = vector<bool>(queues.size(), false);
        current_scanner_index = move_scanner(queues, Scanner, Stats,
                                             current_scanner_index, prev_iscan,
                                             false_done_vector);

        Stats.tot_displacement += abs(current_scanner_index - prev_iscan);
        if (show_cycles)
        {
            show_cycle(prev_iscan, current_scanner_index, robot_exit, robot_entry);
        }
    }
    calculate_average_times(Stats, initial_queue_sizes);
    return Stats;
}

ScannerStats faneqli_scanner(const vector<queue<size_t>> &arrival_queues,
                             const bool show_cycles)
{
    int current_scanner_index(0);
    RobotScanner Scanner = {true, 0};
    vector<queue<size_t>> queues = arrival_queues;
    ScannerStats Stats = {0, 0, vector<double>(queues.size(), 0)};
    vector<double> initial_queue_sizes = get_intial_queue_sizes(arrival_queues);
    vector<bool> done;
    done = create_done_vector(queues);
    if (show_cycles)
    {
        cout << "FANEQLI" << endl;
    }
    while (!queues_empty(queues) or !Scanner.empty)
    {
        Stats.nb_cycles++;
        bool robot_exit = false, robot_entry = false;

        empty_scanner(Scanner, current_scanner_index, robot_exit);
        int prev_iscan = current_scanner_index;

        faneqli_fill_scanner(queues, Scanner, Stats, current_scanner_index, 
                             robot_entry, done);

        current_scanner_index = move_scanner(queues, Scanner, Stats,
                                             current_scanner_index, prev_iscan, done);

        Stats.tot_displacement += abs(current_scanner_index - prev_iscan);
        if (show_cycles)
        {
            show_cycle(prev_iscan, current_scanner_index, robot_exit, robot_entry);
        }
    }
    calculate_average_times(Stats, initial_queue_sizes);
    return Stats;
}
// checks if all robots have been moved, returns true if empty, false if there
// are still robots to move
bool queues_empty(const vector<queue<size_t>> &queues)
{
    for (const auto &q : queues)
    {
        if (!q.empty())
        {
            return false;
        }
    }
    return true;
}
// empties scanner if we arrived at its destination queue
void empty_scanner(RobotScanner &Scanner, const int current_scanner_index,
                   bool &robot_exit)
{
    if (!Scanner.empty && Scanner.destination == current_scanner_index)
    {
        Scanner.empty = true;
        Scanner.destination = 0;
        robot_exit = true;
    }
}

void neqli_fill_scanner(vector<queue<size_t>> &queues, RobotScanner &Scanner,
                        ScannerStats &Stats, const int current_scanner_index,
                        bool &robot_entry)
{
    if (!queues[current_scanner_index].empty() && Scanner.empty)
    {
        fill_scanner_logic(queues, Scanner, Stats, current_scanner_index, robot_entry);
    }
}

void faneqli_fill_scanner(vector<queue<size_t>> &queues, RobotScanner &Scanner,
                          ScannerStats &Stats, const int current_scanner_index,
                          bool &robot_entry, vector<bool> &done)
{
    if (!queues[current_scanner_index].empty() && Scanner.empty 
        && !done[current_scanner_index])
    {
        fill_scanner_logic(queues, Scanner, Stats, current_scanner_index, robot_entry);
        done[current_scanner_index] = true;
    }
    //manage rounds
    else if (Scanner.empty && round_over_check(done))
    {
        done = create_done_vector(queues);
        if (!queues[current_scanner_index].empty() && !done[current_scanner_index])
        {
            fill_scanner_logic(queues,Scanner,Stats,current_scanner_index,robot_entry);
            done[current_scanner_index] = true;
        }
    }
}
// empty waiting queue then fill scanner with destination
void fill_scanner_logic(vector<queue<size_t>> &queues, RobotScanner &Scanner,
                        ScannerStats &Stats, const int current_scanner_index,
                        bool &robot_entry)
{
    Scanner.destination = queues[current_scanner_index].front();
    queues[current_scanner_index].pop();
    Scanner.empty = false;
    robot_entry = true;
    Stats.queue_wait_times[current_scanner_index] += Stats.nb_cycles;
}

int move_scanner(vector<queue<size_t>> &queues, RobotScanner &Scanner,
                 ScannerStats &Stats, int current_scanner_index,
                 const int prev_iscan, const vector<bool> &done)
{
    if (Scanner.empty)
    {
        current_scanner_index = find_lowest_non_empty_queue(queues, done);
        if (current_scanner_index == -1)
        {
            current_scanner_index = prev_iscan;
        }
    }
    else
    {
        current_scanner_index = Scanner.destination;
    }
    return current_scanner_index;
}
// return the smallest non empty queues index
int find_lowest_non_empty_queue(const vector<queue<size_t>> &arrival_queues,
                                const vector<bool> &done)
{
    for (int i(0); i < arrival_queues.size(); ++i)
    {
        //to handle faneqli case we also check if queue has been visited during round
        //if neqli the done vector pass will always pass this condition.
        if (!arrival_queues[i].empty() && !done[i])
        {
            return i;
        }
    }
    return -1;
}

void display_stats(ScannerStats neqli_stats, ScannerStats faneqli_stats)
{

    cout << "Nombre de cycles" << endl;
    cout << neqli_stats.nb_cycles << "\t" << faneqli_stats.nb_cycles << endl;

    cout << "Déplacement total" << endl;
    cout << neqli_stats.tot_displacement <<"\t"<< faneqli_stats.tot_displacement<<endl;

    cout << "Attente moyenne" << endl;
    cout << setprecision(2) << fixed;
    for (int i(0); i < neqli_stats.queue_wait_times.size(); ++i)
    {
        cout << i;
        if (neqli_stats.queue_wait_times[i] != 0)
        {
            cout << "\t" << neqli_stats.queue_wait_times[i] << "\t";
        }

        if (faneqli_stats.queue_wait_times[i] != 0)
        {
            cout << faneqli_stats.queue_wait_times[i];
        }
        cout << endl;
    }
}
// returns true if the vector done is all true which correpsonds to the round
// being over
bool round_over_check(const vector<bool> &done)
{
    for (const auto &done_i : done)
    {
        if (!done_i)
        {
            return false;
        }
    }
    return true;
}

bool check_range(size_t val, size_t min, size_t max)
{
    if (val >= min && val <= max)
    {
        return true;
    }
    return false;
}
// if valid nothing, however if invalid prtogram ends via print_error
void valid_transit_demand(int arrival, int destination, size_t nb_queues)
{
    if (check_range(arrival,0, nb_queues-1) && check_range(destination,0, nb_queues-1))
    {
        return;
    }
    else
    {
        const string BAD_QUEUE_INDEX("Error: invalid queue index");
        print_error(BAD_QUEUE_INDEX);
    }
}

vector<bool> create_done_vector(const vector<queue<size_t>> &arrival_queues)
{
    vector<bool> done_vector(arrival_queues.size());
    for (int i(0); i < arrival_queues.size(); ++i)
    {
        done_vector[i] = arrival_queues[i].empty();
    }
    return done_vector;
}

// find the inital amount of robots in each queue, needed to caluclat average
// waiting times
vector<double>
get_intial_queue_sizes(const vector<queue<size_t>> &arrival_queues)
{
    vector<double> initial_queue_sizes(arrival_queues.size(), 0);
    for (int i(0); i < arrival_queues.size(); ++i)
    {
        initial_queue_sizes[i] = arrival_queues[i].size();
    }
    return initial_queue_sizes;
}

void show_cycle(int prev_iscan, int current_scanner_index, bool robot_exit,
                bool robot_entry)
{
    cout << prev_iscan << "\t" << current_scanner_index << "\t" << robot_exit 
         << " " << robot_entry << endl;
}
// divides eaches queue total wait time by the initial amount of robots in the
// queue to give average wait time per robot
void calculate_average_times(ScannerStats &Stats,
                             const vector<double> &initial_queue_sizes)
{
    for (size_t i = 0; i < Stats.queue_wait_times.size(); ++i)
    {
        if (initial_queue_sizes[i] != 0)
        {
            Stats.queue_wait_times[i] /= initial_queue_sizes[i];
        }
        else
        {
            Stats.queue_wait_times[i] = 0;
        }
    }
}
// exit program with error message if invalid input received
void print_error(string message)
{
    cout << message;
    cout << endl;
    exit(0);
}

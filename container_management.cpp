#include <iostream>
#include <string>
#include <queue>
using namespace std;

// Host system resources
const int TOTAL_CPU = 8;
const int TOTAL_RAM = 8192;

int availableCPU = TOTAL_CPU;
int availableRAM = TOTAL_RAM;

// Container information
struct Container {
    string name;

    int cpu;
    int ram;

    int cpuLimit;
    int ramLimit;

    bool running;
    bool waiting;
};

// Predefined containers
const int COUNT = 4;

Container containers[COUNT] = {
    {"A", 3, 2048, 4, 3072, false, false},
    {"B", 4, 4096, 4, 4096, false, false},
    {"C", 2, 1024, 2, 2048, false, false},
    {"D", 1, 1024, 1, 2048, false, false}
};

// Queue for waiting containers
queue<int> waitingQueue;


// Allocate resources to a container
void allocateResources(int i) {
    Container &c = containers[i];

    // Check container limits
    if (c.cpu > c.cpuLimit || c.ram > c.ramLimit) {
        cout << "Container limit exceeded!\n";
        return;
    }

    // Check host resources
    if (c.cpu > availableCPU || c.ram > availableRAM) {
        cout << "Insufficient resources. Container "
             << c.name << " added to waiting queue.\n";

        c.waiting = true;
        waitingQueue.push(i);
        return;
    }

    // Allocate resources
    availableCPU -= c.cpu;
    availableRAM -= c.ram;

    c.running = true;
    c.waiting = false;

    cout << "Container " << c.name
         << " allocated resources successfully!\n";
}


// Process the waiting queue
void processWaitingQueue() {
    cout << "\nChecking waiting queue...\n";

    while (!waitingQueue.empty()) {
        int i = waitingQueue.front();
        Container &c = containers[i];

        if (c.cpu > c.cpuLimit || c.ram > c.ramLimit) {
            waitingQueue.pop();
            c.waiting = false;
            cout << "Container " << c.name
                 << " exceeded its resource limit and was removed from the waiting queue.\n";
            continue;
        }

        // Check whether resources are sufficient
        if (c.cpu > availableCPU || c.ram > availableRAM) {
            cout << "Container " << c.name
                 << " is still waiting.\n";
            break;
        }

        // Allocate resources to waiting container
        waitingQueue.pop();

        availableCPU -= c.cpu;
        availableRAM -= c.ram;

        c.running = true;
        c.waiting = false;

        cout << "Container " << c.name
             << " allocated resources successfully!\n";
    }
}


// Start a container
void startContainer(int i) {
    Container &c = containers[i];

    if (c.running) {
        cout << "Container is already running!\n";
        return;
    }

    if (c.waiting) {
        cout << "Container is already in the waiting queue!\n";
        return;
    }

    if (c.cpu > c.cpuLimit || c.ram > c.ramLimit) {
        cout << "Container limit exceeded!\n";
        return;
    }

    // Preserve FCFS ordering
    if (!waitingQueue.empty()) {
        c.waiting = true;
        waitingQueue.push(i);

        cout << "Container " << c.name
             << " added to waiting queue.\n";
        return;
    }

    allocateResources(i);
}


// Stop a container and release resources
void stopContainer(int i) {
    Container &c = containers[i];

    if (!c.running) {
        cout << "Container is not running!\n";
        return;
    }

    // Release allocated resources
    availableCPU += c.cpu;
    availableRAM += c.ram;

    c.running = false;

    cout << "Container " << c.name
         << " stopped. Resources released!\n";

    // Check waiting containers
    processWaitingQueue();
}


// Monitor system resources
void monitor() {
    cout << "\n========== SYSTEM MONITOR ==========\n";

    cout << "Total CPU: " << TOTAL_CPU << " cores\n";
    cout << "Available CPU: " << availableCPU << " cores\n";
    cout << "Allocated CPU: "
         << TOTAL_CPU - availableCPU << " cores\n\n";

    cout << "Total RAM: " << TOTAL_RAM / 1024 << " GB\n";
    cout << "Available RAM: " << availableRAM / 1024 << " GB\n";
    cout << "Allocated RAM: "
         << (TOTAL_RAM - availableRAM) / 1024 << " GB\n";

    cout << "\n========== CONTAINER STATUS ==========\n";

    for (int i = 0; i < COUNT; i++) {
        cout << "Container " << containers[i].name << ": ";

        if (containers[i].running)
            cout << "Running";
        else if (containers[i].waiting)
            cout << "Waiting";
        else
            cout << "Stopped";

        cout << "\n";
    }

    cout << "\n======================================\n";
}


// Display containers
void showContainers() {
    cout << "\nAvailable Containers:\n";

    for (int i = 0; i < COUNT; i++) {
        cout << i + 1 << ". Container " << containers[i].name
             << " (" << containers[i].cpu << " CPU cores, "
             << containers[i].ram / 1024 << " GB RAM)\n";
    }
}


// Initial allocation
void initialize() {
    cout << "\n===== INITIAL RESOURCE ALLOCATION =====\n";

    for (int i = 0; i < COUNT; i++) {
        startContainer(i);
    }

    cout << "\n===== INITIALIZATION COMPLETE =====\n";

    monitor();
}


// Main function
int main() {
    initialize();

    int choice = 0;
    int containerNumber;

    do {
        cout << "\n===== CONTAINER RESOURCE MANAGER =====\n";
        cout << "1. Start Container\n";
        cout << "2. Stop Container\n";
        cout << "3. Monitor Resources\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input!\n";
            continue;
        }

        switch (choice) {

            case 1:
                showContainers();

                cout << "Select container: ";

                if (!(cin >> containerNumber)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Invalid input!\n";
                    break;
                }

                if (containerNumber >= 1 && containerNumber <= COUNT)
                    startContainer(containerNumber - 1);
                else
                    cout << "Invalid container number!\n";

                break;


            case 2:
                showContainers();

                cout << "Select container to stop: ";

                if (!(cin >> containerNumber)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Invalid input!\n";
                    break;
                }

                if (containerNumber >= 1 && containerNumber <= COUNT)
                    stopContainer(containerNumber - 1);
                else
                    cout << "Invalid container number!\n";

                break;


            case 3:
                monitor();
                break;


            case 4:
                cout << "Simulation ended.\n";
                break;


            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}
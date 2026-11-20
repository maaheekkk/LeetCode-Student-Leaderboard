#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>
#include <iomanip>
#include <limits>
using namespace std;

struct Student {
    int id;
    string name;
    int score;          // Coding score out of 100
    string batch;
    int submissions;
};

vector<Student> students;

bool idExists(int id) {
    for (const auto &s : students)
        if (s.id == id) return true;
    return false;
}

int readInt(const string &prompt, int low, int high) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        try {
            size_t pos;
            int value = stoi(line, &pos);
            if (pos == line.size() && value >= low && value <= high)
                return value;
        } catch (...) {}
        cout << "Invalid input. Enter a number from " << low
             << " to " << high << ".\n";
    }
}

string readText(const string &prompt) {
    while (true) {
        cout << prompt;
        string value;
        getline(cin, value);
        if (!value.empty()) return value;
        cout << "This field cannot be empty.\n";
    }
}

void loadSampleData() {
    students = {
        {101, "Mahek", 92, "GenAI K25", 45},
        {102, "Dev", 85, "GenAI K25", 38},
        {103, "Aarushi", 78, "CSE K25", 30},
        {104, "Trisha", 96, "GenAI K25", 52},
        {105, "Pawan", 73, "CSE K25", 25},
        {106, "Gauri", 89, "GenAI K25", 41},
        {107, "Divy", 67, "CSE K25", 22},
        {108, "Smriti", 94, "GenAI K25", 49},
        {109, "Aishwarya", 81, "CSE K25", 34},
        {110, "Vini", 88, "GenAI K25", 39},
        {111, "Arjun", 76, "CSE K25", 28},
        {112, "Myra", 91, "GenAI K25", 44},
        {113, "Krish", 84, "CSE K25", 36},
        {114, "Ira", 69, "GenAI K25", 21},
        {115, "Rohan", 87, "CSE K25", 40}
    };
}

void addStudent() {
    int id = readInt("Enter student ID: ", 1, 1000000000);
    if (idExists(id)) {
        cout << "That ID already exists. Student not added.\n";
        return;
    }
    Student s;
    s.id = id;
    s.name = readText("Enter name: ");
    s.score = readInt("Enter coding score (0-100): ", 0, 100);
    s.batch = readText("Enter batch/category: ");
    s.submissions = readInt("Enter number of submissions: ", 0, 1000000);
    students.push_back(s);
    cout << "Student added successfully.\n";
}


void updateStudent() {
    int id;
    cout << "Enter Student ID to update: ";
    cin >> id;

    for (auto &s : students) {
        if (s.id == id) {
            int choice;

            cout << "\nWhat do you want to update?\n";
            cout << "1. Name\n";
            cout << "2. Coding Score\n";
            cout << "3. Batch/Category\n";
            cout << "4. Submission Count\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    cout << "Enter new name: ";
                    cin >> ws;
                    getline(cin, s.name);
                    break;

                case 2:
                    cout << "Enter new score (0-100): ";
                    cin >> s.score;
                    if (s.score < 0 || s.score > 100) {
                        cout << "Invalid score!\n";
                        return;
                    }
                    break;

                case 3:
                    cout << "Enter new batch/category: ";
                    cin >> ws;
                    getline(cin, s.batch);
                    break;

                case 4:
                    cout << "Enter new submission count: ";
                    cin >> s.submissions;
                    break;

                default:
                    cout << "Invalid choice!\n";
                    return;
            }

            cout << "Student updated successfully!\n";
            return;
        }
    }

    cout << "Student ID not found!\n";
}


void deleteStudent() {
    int id = readInt("Enter ID of student to delete: ", 1, 1000000000);
    auto it = remove_if(students.begin(), students.end(),
                        [id](const Student &s) { return s.id == id; });
    if (it == students.end()) {
        cout << "Student ID not found.\n";
    } else {
        students.erase(it, students.end());
        cout << "Student deleted successfully.\n";
    }
}

bool scoreOrder(const Student &a, const Student &b) {
    if (a.score != b.score) return a.score > b.score;
    return a.id < b.id;
}

void displayTable(const vector<Student> &list) {
    if (list.empty()) {
        cout << "No student records available.\n";
        return;
    }
    cout << "\n" << left << setw(7) << "Rank"
         << setw(9) << "ID" << setw(16) << "Name"
         << setw(9) << "Score" << setw(16) << "Batch"
         << "Submissions\n";
    cout << string(72, '-') << "\n";
    int rank = 1;
    for (const auto &s : list) {
        cout << left << setw(7) << rank++
             << setw(9) << s.id << setw(16) << s.name
             << setw(9) << s.score << setw(16) << s.batch
             << s.submissions << "\n";
    }
}

void showLeaderboard() {
    vector<Student> sorted = students;
    sort(sorted.begin(), sorted.end(), scoreOrder);
    cout << "\n===== STUDENT LEADERBOARD (Highest score first) =====\n";
    displayTable(sorted);
}

void searchByID() {
    if (students.empty()) {
        cout << "No records to search.\n";
        return;
    }
    int target = readInt("Enter student ID: ", 1, 1000000000);
    vector<Student> byID = students;
    sort(byID.begin(), byID.end(),
         [](const Student &a, const Student &b) { return a.id < b.id; });

    // Binary Search: the ID-sorted copy is in ascending order.
    int low = 0, high = (int)byID.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (byID[mid].id == target) {
            cout << "Student found:\n";
            displayTable(vector<Student>{byID[mid]});
            return;
        } else if (byID[mid].id < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    cout << "Student ID not found.\n";
}

void searchByScore() {
    if (students.empty()) {
        cout << "No records to search.\n";
        return;
    }
    int target = readInt("Enter coding score (0-100): ", 0, 100);
    vector<Student> byScore = students;
    sort(byScore.begin(), byScore.end(), scoreOrder); // descending score

    // Binary Search on a descending-sorted score list.
    int low = 0, high = (int)byScore.size() - 1, found = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (byScore[mid].score == target) {
            found = mid;
            break;
        } else if (byScore[mid].score > target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    if (found == -1) {
        cout << "No student has that score.\n";
        return;
    }

    // Show all students with the matching score.
    int first = found, last = found;
    while (first > 0 && byScore[first - 1].score == target) --first;
    while (last + 1 < (int)byScore.size() &&
           byScore[last + 1].score == target) ++last;
    vector<Student> matches(byScore.begin() + first, byScore.begin() + last + 1);
    cout << "Students with score " << target << ":\n";
    displayTable(matches);
}

struct HeapCompare {
    bool operator()(const Student &a, const Student &b) const {
        if (a.score != b.score) return a.score < b.score;
        return a.id > b.id;
    }
};

void showTopK() {
    if (students.empty()) {
        cout << "No records available.\n";
        return;
    }
    int k = readInt("How many top students (K)? ", 1, (int)students.size());

    // A max-heap keeps the highest-scoring student at the top.
    priority_queue<Student, vector<Student>, HeapCompare> maxHeap;
    for (const auto &s : students) maxHeap.push(s);

    vector<Student> top;
    cout << "\nHeap extraction order (highest priority first):\n";
    while (!maxHeap.empty() && (int)top.size() < k) {
        top.push_back(maxHeap.top());
        maxHeap.pop();
    }
    displayTable(top);
}

void showStatistics() {
    if (students.empty()) {
        cout << "No records available for statistics.\n";
        return;
    }
    int total = 0;
    int highest = students[0].score, lowest = students[0].score;
    for (const auto &s : students) {
        total += s.score;
        highest = max(highest, s.score);
        lowest = min(lowest, s.score);
    }
    cout << fixed << setprecision(2);
    cout << "\n===== LEADERBOARD STATISTICS =====\n";
    cout << "Total students : " << students.size() << "\n";
    cout << "Average score  : " << (double)total / students.size() << "\n";
    cout << "Highest score  : " << highest << "\n";
    cout << "Lowest score   : " << lowest << "\n";
}

void showMenu() {
    cout << "\n========== LEETCODE STUDENT LEADERBOARD ==========\n"
         << "1. Display ranked leaderboard (Sort)\n"
         << "2. Add student\n"
         << "3. Update student\n"
         << "4. Delete student\n"
         << "5. Search student by ID (Binary Search)\n"
         << "6. Search student by score (Binary Search)\n"
         << "7. Display Top-K students (Heap)\n"
         << "8. Show statistics\n"
         << "9. Reload 15 sample records\n"
         << "0. Exit\n";
}

int main() {
    loadSampleData();
    cout << "Welcome! 15 sample student records have been loaded.\n";
    while (true) {
        showMenu();
        int choice = readInt("Choose an option: ", 0, 9);
        switch (choice) {
            case 1: showLeaderboard(); break;
            case 2: addStudent(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: searchByID(); break;
            case 6: searchByScore(); break;
            case 7: showTopK(); break;
            case 8: showStatistics(); break;
            case 9:
                loadSampleData();
                cout << "Sample data reloaded (15 records).\n";
                break;
            case 0:
                cout << "Thank you for using the Student Leaderboard!\n";
                return 0;
        }
    }
}

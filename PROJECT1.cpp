#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class ClassroomResource {
private:
    int id;
    string title;
    string type;     // e.g., Notes, Video, Assignment, Link
    string subject;
    string location; // File path or URL

public:
    ClassroomResource(int id = 0, string title = "", string type = "",
                      string subject = "", string location = "") {
        this->id = id;
        this->title = title;
        this->type = type;
        this->subject = subject;
        this->location = location;
    }

    ~ClassroomResource() {}

    int getId() const { return this->id; }
    string getSubject() const { return this->subject; }

    void display() const {
        cout << "ID: " << this->id
             << " | Title: " << this->title
             << " | Type: " << this->type
             << " | Subject: " << this->subject
             << " | Location: " << this->location << "\n";
    }

    string toLine() const {
        return to_string(id) + "|" + title + "|" + type + "|" + subject + "|" + location;
    }
};

void displayMenu() {
    cout << "\n=== Digital Classroom Resource Manager ===\n";
    cout << "1. Add Resource\n";
    cout << "2. View All Resources\n";
    cout << "3. Search Resources by Subject\n";
    cout << "4. Delete Resource by ID\n";
    cout << "5. Save to File\n";
    cout << "6. Load from File\n";
    cout << "7. Exit\n";
    cout << "Choose an option: ";
}

void cleanupAll(ClassroomResource* items[], int& count) {
    for (int i = 0; i < count; ++i) {
        delete items[i];
        items[i] = nullptr;
    }
    count = 0;
}

void addResource(ClassroomResource* items[], int& count, int maxCap, int& nextId) {
    if (count >= maxCap) {
        cout << "Storage full! Cannot add more than " << maxCap << " resources.\n";
        return;
    }

    string title, type, subject, location;
    cin.ignore();
    cout << "Enter Title: ";
    getline(cin, title);
    cout << "Enter Type (Notes/Video/Assignment/Link): ";
    getline(cin, type);
    cout << "Enter Subject: ";
    getline(cin, subject);
    cout << "Enter File Path or URL: ";
    getline(cin, location);

    ClassroomResource* res = new ClassroomResource(nextId++, title, type, subject, location);
    items[count++] = res;
    cout << "Resource added successfully (ID: " << res->getId() << ").\n";
}

void viewResources(ClassroomResource* items[], int count) {
    if (count == 0) {
        cout << "No resources available.\n";
        return;
    }

    cout << "\n--- Resource List ---\n";
    for (int i = 0; i < count; ++i) {
        items[i]->display();
    }
}

void searchBySubject(ClassroomResource* items[], int count) {
    if (count == 0) {
        cout << "No resources to search.\n";
        return;
    }

    string query;
    cin.ignore();
    cout << "Enter subject to search: ";
    getline(cin, query);

    bool found = false;
    for (int i = 0; i < count; ++i) {
        if (items[i]->getSubject() == query) {
            items[i]->display();
            found = true;
        }
    }

    if (!found) {
        cout << "No resources found for subject \"" << query << "\".\n";
    }
}

void deleteResource(ClassroomResource* items[], int& count) {
    if (count == 0) {
        cout << "No resources to delete.\n";
        return;
    }

    int targetId;
    cout << "Enter Resource ID to delete: ";
    cin >> targetId;

    for (int i = 0; i < count; ++i) {
        if (items[i]->getId() == targetId) {
            delete items[i];
            for (int j = i; j < count - 1; ++j) {
                items[j] = items[j + 1];
            }
            items[count - 1] = nullptr;
            count--;
            cout << "Resource ID " << targetId << " deleted.\n";
            return;
        }
    }

    cout << "Resource ID not found.\n";
}

void saveToFile(ClassroomResource* items[], int count, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Unable to open file for saving.\n";
        return;
    }

    for (int i = 0; i < count; ++i) {
        out << items[i]->toLine() << "\n";
    }
    out.close();
    cout << "Saved " << count << " resource(s) to " << filename << ".\n";
}

void loadFromFile(ClassroomResource* items[], int& count, int maxCap,
                  int& nextId, const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "Unable to open file for loading.\n";
        return;
    }

    cleanupAll(items, count);

    string line;
    int maxId = 0;
    while (getline(in, line)) {
        if (line.empty() || count >= maxCap) continue;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos || p4 == string::npos) {
            continue;
        }

        int id = stoi(line.substr(0, p1));
        string title = line.substr(p1 + 1, p2 - p1 - 1);
        string type = line.substr(p2 + 1, p3 - p2 - 1);
        string subject = line.substr(p3 + 1, p4 - p3 - 1);
        string location = line.substr(p4 + 1);

        items[count++] = new ClassroomResource(id, title, type, subject, location);
        if (id > maxId) maxId = id;
    }

    nextId = maxId + 1;
    in.close();
    cout << "Loaded " << count << " resource(s) from " << filename << ".\n";
}

int main() {
    const int MAX_RESOURCES = 100;
    const string FILE_NAME = "resources.txt";

    ClassroomResource* resources[MAX_RESOURCES] = {nullptr};
    int count = 0;
    int nextId = 1;
    int choice;

    do {
        displayMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addResource(resources, count, MAX_RESOURCES, nextId);
                break;
            case 2:
                viewResources(resources, count);
                break;
            case 3:
                searchBySubject(resources, count);
                break;
            case 4:
                deleteResource(resources, count);
                break;
            case 5:
                saveToFile(resources, count, FILE_NAME);
                break;
            case 6:
                loadFromFile(resources, count, MAX_RESOURCES, nextId, FILE_NAME);
                break;
            case 7:
                cleanupAll(resources, count);
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid option. Try again.\n";
        }
    } while (choice != 7);

    return 0;
}


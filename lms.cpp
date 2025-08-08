#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <map>
#include <set>
#include <sstream>
#include <ctime>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool issued;
    string issuedTo; 
    string dueDate;   

    Book() : id(0), title(""), author(""), issued(false), issuedTo(""), dueDate("") {}
};


const string DATA_FILE = "library_data.csv";


static inline string escape_csv(const string &s) {
   
    string out;
    out.push_back('"');
    for (char c : s) {
        if (c == '"') out += """"; 
        else out.push_back(c);
    }
    out.push_back('"');
    return out;
}

static inline string unescape_csv(const string &s) {
    
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        string middle = s.substr(1, s.size()-2);
        string out;
        for (size_t i = 0; i < middle.size(); ++i) {
            if (middle[i] == '"' && i+1 < middle.size() && middle[i+1] == '"') {
                out.push_back('"');
                ++i; 
            } else {
                out.push_back(middle[i]);
            }
        }
        return out;
    }
    return s;
}

class Library {
private:
    vector<Book> books;
    int nextId;

public:
    Library() : nextId(1) {
        loadFromFile();
        
        for (auto &b : books) nextId = max(nextId, b.id + 1);
    }

    ~Library() {
        saveToFile();
    }

    void addBook(const string &title, const string &author) {
        Book b;
        b.id = nextId++;
        b.title = title;
        b.author = author;
        b.issued = false;
        books.push_back(b);
        cout << "Book added with ID " << b.id << "\n";
    }

    void displayAll() const {
        if (books.empty()) {
            cout << "No books in library.\n";
            return;
        }
        cout << left << setw(6) << "ID" << setw(30) << "Title" << setw(20) << "Author" << setw(8) << "Issued" << setw(20) << "IssuedTo" << setw(12) << "DueDate" << "\n";
        cout << string(100, '-') << "\n";
        for (const auto &b : books) {
            cout << left << setw(6) << b.id
                 << setw(30) << (b.title.size() <= 29 ? b.title : b.title.substr(0,27) + "..")
                 << setw(20) << (b.author.size() <= 19 ? b.author : b.author.substr(0,17) + "..")
                 << setw(8) << (b.issued ? "Yes" : "No")
                 << setw(20) << (b.issued ? b.issuedTo : "-")
                 << setw(12) << (b.issued ? b.dueDate : "-")
                 << "\n";
        }
    }

    Book* findById(int id) {
        for (auto &b : books) if (b.id == id) return &b;
        return nullptr;
    }

    vector<Book*> searchByTitle(const string &query) {
        vector<Book*> res;
        string q = query;
        transform(q.begin(), q.end(), q.begin(), ::tolower);
        for (auto &b : books) {
            string t = b.title;
            transform(t.begin(), t.end(), t.begin(), ::tolower);
            if (t.find(q) != string::npos) res.push_back(&b);
        }
        return res;
    }

    vector<Book*> searchByAuthor(const string &query) {
        vector<Book*> res;
        string q = query;
        transform(q.begin(), q.end(), q.begin(), ::tolower);
        for (auto &b : books) {
            string a = b.author;
            transform(a.begin(), a.end(), a.begin(), ::tolower);
            if (a.find(q) != string::npos) res.push_back(&b);
        }
        return res;
    }

    bool issueBook(int id, const string &borrower, const string &dueDate) {
        Book* b = findById(id);
        if (!b) return false;
        if (b->issued) return false;
        b->issued = true;
        b->issuedTo = borrower;
        b->dueDate = dueDate;
        return true;
    }

    bool returnBook(int id) {
        Book* b = findById(id);
        if (!b) return false;
        if (!b->issued) return false;
        b->issued = false;
        b->issuedTo.clear();
        b->dueDate.clear();
        return true;
    }

    bool removeBook(int id) {
        for (auto it = books.begin(); it != books.end(); ++it) {
            if (it->id == id) {
                if (it->issued) return false; 
                books.erase(it);
                return true;
            }
        }
        return false;
    }

    void saveToFile() const {
        ofstream ofs(DATA_FILE);
        if (!ofs) {
            cerr << "Warning: could not open data file for saving.\n";
            return;
        }
        
        ofs << "id,title,author,issued,issuedTo,dueDate\n";
        for (const auto &b : books) {
            ofs << b.id << ","
                << escape_csv(b.title) << ","
                << escape_csv(b.author) << ","
                << (b.issued ? "1" : "0") << ","
                << escape_csv(b.issued ? b.issuedTo : "") << ","
                << escape_csv(b.issued ? b.dueDate : "") << "\n";
        }
    }

    void loadFromFile() {
        ifstream ifs(DATA_FILE);
        if (!ifs) return; 
        string line;
        
        if (!getline(ifs, line)) return;
        while (getline(ifs, line)) {
            
            vector<string> fields;
            string cur;
            bool inQuotes = false;
            for (size_t i = 0; i < line.size(); ++i) {
                char c = line[i];
                if (c == '"') {
                    inQuotes = !inQuotes;
                    cur.push_back(c);
                } else if (c == ',' && !inQuotes) {
                    fields.push_back(cur);
                    cur.clear();
                } else {
                    cur.push_back(c);
                }
            }
            fields.push_back(cur);
            if (fields.size() < 6) continue;
            Book b;
            try {
                b.id = stoi(fields[0]);
            } catch(...) { continue; }
            b.title = unescape_csv(fields[1]);
            b.author = unescape_csv(fields[2]);
            b.issued = (fields[3] == "1");
            b.issuedTo = unescape_csv(fields[4]);
            b.dueDate = unescape_csv(fields[5]);
            books.push_back(b);
        }
    }
};



int readInt(const string &prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) return -1;
        try {
            int v = stoi(s);
            return v;
        } catch(...) {
            cout << "Please enter a valid number.\n";
        }
    }
}

string readLine(const string &prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

void pause() {
    cout << "Press Enter to continue...";
    string s; getline(cin, s);
}

void printBookShort(const Book &b) {
    cout << "ID: " << b.id << " | Title: " << b.title << " | Author: " << b.author << " | Issued: " << (b.issued ? "Yes" : "No") << "\n";
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Library lib;
    while (true) {
        cout << "\n=== Library Management System ===\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search by ID\n";
        cout << "4. Search by Title\n";
        cout << "5. Search by Author\n";
        cout << "6. Issue Book\n";
        cout << "7. Return Book\n";
        cout << "8. Remove Book\n";
        cout << "9. Save & Exit\"\n";
        cout << "0. Exit (without saving additional changes)\n";

        int choice = readInt("Choose an option: ");
        if (choice == 1) {
            string title = readLine("Enter title: ");
            string author = readLine("Enter author: ");
            if (title.empty() || author.empty()) {
                cout << "Title and author cannot be empty.\n";
            } else {
                lib.addBook(title, author);
            }
            pause();
        } else if (choice == 2) {
            lib.displayAll();
            pause();
        } else if (choice == 3) {
            int id = readInt("Enter book ID: ");
            Book* b = lib.findById(id);
            if (!b) cout << "Book not found.\n";
            else printBookShort(*b);
            pause();
        } else if (choice == 4) {
            string q = readLine("Enter title to search: ");
            auto res = lib.searchByTitle(q);
            if (res.empty()) cout << "No books matched.\n";
            else for (auto p : res) printBookShort(*p);
            pause();
        } else if (choice == 5) {
            string q = readLine("Enter author to search: ");
            auto res = lib.searchByAuthor(q);
            if (res.empty()) cout << "No books matched.\n";
            else for (auto p : res) printBookShort(*p);
            pause();
        } else if (choice == 6) {
            int id = readInt("Enter book ID to issue: ");
            Book* b = lib.findById(id);
            if (!b) { cout << "Book not found.\n"; pause(); continue; }
            if (b->issued) { cout << "Book is already issued to " << b->issuedTo << ".\n"; pause(); continue; }
            string borrower = readLine("Enter borrower name: ");
            string due = readLine("Enter due date (e.g. 2025-08-15): ");
            if (borrower.empty() || due.empty()) { cout << "Borrower and due date required.\n"; pause(); continue; }
            if (lib.issueBook(id, borrower, due)) cout << "Book issued.\n"; else cout << "Failed to issue.\n";
            pause();
        } else if (choice == 7) {
            int id = readInt("Enter book ID to return: ");
            if (lib.returnBook(id)) cout << "Book returned.\n"; else cout << "Return failed (book might not exist or is not issued).\n";
            pause();
        } else if (choice == 8) {
            int id = readInt("Enter book ID to remove: ");
            if (lib.removeBook(id)) cout << "Book removed.\n"; else cout << "Remove failed (book might not exist or is issued).\n";
            pause();
        } else if (choice == 9) {
            cout << "Saving data and exiting...\n";
            break;
        } else if (choice == 0) {
            cout << "Exiting without saving further changes (current session will still trigger save in destructor).\n";
            break;
        } else {
            cout << "Unknown option.\n";
            pause();
        }
    }
    return 0;
}

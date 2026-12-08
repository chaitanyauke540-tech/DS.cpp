#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Book {
    int id;
    string title, department;
};

int main() {
    Book b[100];
    int n = 0, ch, id;
    do {
        cout << "\n1.Add 2.Delete 3.Search 4.Sort by title 5.Display 0.Exit: ";
        cin >> ch;
        if (ch == 1 && n < 100) {
            cout << "Book ID: "; cin >> b[n].id;
            cin.ignore();
            cout << "Title: "; getline(cin, b[n].title);
            cout << "Department: "; getline(cin, b[n].department);
            n++;
        } else if (ch == 2) {
            cout << "Enter ID to delete: "; cin >> id;
            int i;
            for (i = 0; i < n && b[i].id != id; i++);
            if (i == n) cout << "Book not found\n";
            else { for (int j = i; j < n-1; j++) b[j] = b[j+1]; n--; cout << "Deleted\n"; }
        } else if (ch == 3) {
            cout << "Enter ID: "; cin >> id;
            bool found = false;
            for (int i = 0; i < n; i++)
                if (b[i].id == id) { cout << b[i].id << " " << b[i].title << " " << b[i].department << "\n"; found = true; }
            if (!found) cout << "Book not found\n";
        } else if (ch == 4) {
            sort(b, b+n, [](Book x, Book y){ return x.title < y.title; });
            cout << "Books sorted by title.\n";
        } else if (ch == 5) {
            for (int i = 0; i < n; i++)
                cout << b[i].id << " | " << b[i].title << " | " << b[i].department << "\n";
        }
    } while (ch != 0);
    return 0;
}

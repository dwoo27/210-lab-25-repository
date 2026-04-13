#include <iostream>     // for cout
#include <fstream>      // for ifstream
#include <iomanip>      // for setw
#include <vector>       // for vector
#include <list>         // for list
#include <set>          // for set
#include <string>       // for string
#include <chrono>       // for timing
#include <algorithm>    // for sort

using namespace std;
using namespace std::chrono;

// number of codes to read from the file
const int SZ = 20000;

// value used for insert tests
const string INSERT_VAL = "TESTCODE";

// function prototypes for read timing functions
int race_read_vector(vector<string>& v, string data[]);
int race_read_list(list<string>& l, string data[]);
int race_read_set(set<string>& s, string data[]);

// function prototypes for sort timing functions
int race_sort_vector(vector<string> v);
int race_sort_list(list<string> l);

// function prototypes for insert timing functions
int race_insert_vector(vector<string> v);
int race_insert_list(list<string> l);
int race_insert_set(set<string> s);

// function prototypes for delete timing functions
int race_delete_vector(vector<string> v);
int race_delete_list(list<string> l);
int race_delete_set(set<string> s);


int main() {
    // open the file containing the codes
    ifstream fin;
    fin.open("codes.txt");
    string buf;
    string data[SZ];
   
    if (fin.good()) {
        for (int i = 0; i < SZ; i++) {
            getline(fin, data[i]);
        }
        fin.close();
    }
    else {
        cout << "File not found";
    }

    // create the three containers
    vector<string> vec;
    list<string> lst;
    set<string> st;

    // time how long it takes to read/populate each container
    int read_v = race_read_vector(vec, data);
    int read_l = race_read_list(lst, data);
    int read_s = race_read_set(st, data);

    // repopulate vector, then time vector sort
    int sort_v = race_sort_vector(vec);

    // repopulate list, then time list sort
    int sort_l = race_sort_list(lst);

    // set stays sorted automatically, so assignment says use -1
    int sort_s = -1;

    // repopulate vector, then time vector insert
    race_read_vector(vec, data);
    int insert_v = race_insert_vector(vec);

    // repopulate list, then time list insert
    race_read_list(lst, data);
    int insert_l = race_insert_list(lst);

    // repopulate set, then time set insert
    race_read_set(st, data);
    int insert_s = race_insert_set(st);

    // repopulate vector, then time vector delete
    race_read_vector(vec, data);
    int delete_v = race_delete_vector(vec);

    // repopulate list, then time list delete
    race_read_list(lst, data);
    int delete_l = race_delete_list(lst);

    // repopulate set, then time set delete
    race_read_set(st, data);
    int delete_s = race_delete_set(st);

    // display all recorded times in table form
    // print the table header row
    cout << left << setw(12) << "Operation"
        << setw(12) << "Vector"
        << setw(12) << "List"
        << setw(12) << "Set" << endl;

    // print the read results row
    cout << left << setw(12) << "Read"
        << setw(12) << read_v
        << setw(12) << read_l
        << setw(12) << read_s << endl;

    // print the sort results row
    cout << left << setw(12) << "Sort"
        << setw(12) << sort_v
        << setw(12) << sort_l
        << setw(12) << sort_s << endl;

    // print the insert results row
    cout << left << setw(12) << "Insert"
        << setw(12) << insert_v
        << setw(12) << insert_l
        << setw(12) << insert_s << endl;

    // print the delete results row
    cout << left << setw(12) << "Delete"
        << setw(12) << delete_v
        << setw(12) << delete_l
        << setw(12) << delete_s << endl;

    return 0;
}

// times how long it takes to fill the vector
int race_read_vector(vector<string>& v, string data[]) {
    // start the timer
    auto start = high_resolution_clock::now();

    // clear vector before filling it
    v.clear();

    // fill vector with data from the array
    for (int i = 0; i < SZ; i++) {
        v.push_back(data[i]);
    }

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to fill the list
int race_read_list(list<string>& l, string data[]) {
    // start the timer
    auto start = high_resolution_clock::now();

    // clear list before filling it
    l.clear();

    // fill list with data from the array
    for (int i = 0; i < SZ; i++) {
        l.push_back(data[i]);
    }

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to fill the set
int race_read_set(set<string>& s, string data[]) {
    // start the timer
    auto start = high_resolution_clock::now();

    // clear set before filling it
    s.clear();

    // fill set with data from the array
    for (int i = 0; i < SZ; i++) {
        s.insert(data[i]);
    }

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to sort a vector
int race_sort_vector(vector<string> v) {
    // start the timer
    auto start = high_resolution_clock::now();

    // sort the vector using the standard sort function
    sort(v.begin(), v.end());

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to sort a list
int race_sort_list(list<string> l) {
    // start the timer
    auto start = high_resolution_clock::now();

    // sort the list using the list member function
    l.sort();

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to insert into the middle of a vector
int race_insert_vector(vector<string> v) {
    // start the timer
    auto start = high_resolution_clock::now();

    // create an iterator pointing to the middle of the vector
    auto it = v.begin() + v.size() / 2;

    // insert the test value at the middle position
    v.insert(it, INSERT_VAL);

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to insert into the middle of a list
int race_insert_list(list<string> l) {
    // start the timer
    auto start = high_resolution_clock::now();

    // create an iterator at the beginning of the list
    auto it = l.begin();

    // move the iterator to the middle of the list
    advance(it, l.size() / 2);

    // insert the test value at that position
    l.insert(it, INSERT_VAL);

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to insert into a set
int race_insert_set(set<string> s) {
    // start the timer
    auto start = high_resolution_clock::now();

    // insert the test value into the set
    s.insert(INSERT_VAL);

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to delete from the middle of a vector
int race_delete_vector(vector<string> v) {
    // start the timer
    auto start = high_resolution_clock::now();

    // create an iterator pointing to the middle of the vector
    auto it = v.begin() + v.size() / 2;

    // erase the middle element
    v.erase(it);

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to delete from the middle of a list
int race_delete_list(list<string> l) {
    // start the timer
    auto start = high_resolution_clock::now();

    // create an iterator at the beginning of the list
    auto it = l.begin();

    // move the iterator to the middle of the list
    advance(it, l.size() / 2);

    // erase the middle element
    l.erase(it);

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}

// times how long it takes to delete the middle-ish item from a set
int race_delete_set(set<string> s) {
    // start the timer
    auto start = high_resolution_clock::now();

    // create an iterator at the beginning of the set
    auto it = s.begin();

    // move the iterator to the middle of the set
    advance(it, s.size() / 2);

    // erase the element at that position
    s.erase(it);

    // stop the timer
    auto end = high_resolution_clock::now();

    // return elapsed time in nanoseconds
    return duration_cast<nanoseconds>(end - start).count();
}


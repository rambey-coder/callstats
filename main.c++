#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

struct TopThree {
    int highest = 0;
    int secondHighest = 0;
    int thirdHighest = 0;

    int filled = 0;

    void add(int score) {
        if((filled >= 1 && score == highest) || (filled >=2 && score == secondHighest) || (filled >= 3 && score == thirdHighest)) {
            return;
        }

        if(filled == 0 || score > highest) {
            thirdHighest = secondHighest;
            secondHighest = highest;
            highest = score;
            
            filledCounter();
        } else if(filled < 2 || score > secondHighest) {
            thirdHighest = secondHighest;
            secondHighest = score;
            
            filledCounter();
        } else if(filled < 3 || score > thirdHighest) {
            thirdHighest = score;
            
            filledCounter();
        }
    }

    void filledCounter() {
        if(filled < 3) {
            filled++;
        }
    }

    void printTop3() {
            if(filled >= 1) {
        cout << "Highest " << highest << endl; 
    } else {
         cout << "No data available" << endl;
    }

     if(filled >= 2) {
        cout << "Second highest " << secondHighest << endl; 
    } else {
         cout << "No data available" << endl;
    }

     if(filled >= 3) {
        cout << "Third highest " << thirdHighest << endl; 
    } else {
         cout << "No data available" << endl;
    }
    }
};

struct AverageScore {
    long long total = 0;
    int count = 0;

    void add(int score) {
        total += score;
        count++;
    }

    double getAverage() {
        if(!hasData()) {
            return 0.0;
        }

        return double(total)/count;
    }

    bool hasData() {
        return count > 0;
    }

    void printAvg() {
        if(!hasData()) {
        cout << "No data available" << endl;
    } else {
        cout << "Average: " << getAverage() << endl;
    }
    }
};

struct FrequentNonZeroError {
    unordered_map<int, int> freq;
    int maxFreq = 0;
    int maxValue = 0;

    void add(int error) {
        if(isError(error)) {
            freq[error]++;
        }
    }

    void mostFrequent() {
       for (auto& kv : freq) {
        if(kv.second > maxFreq) {
            maxFreq = kv.second;
            maxValue = kv.first;
        }
        }
    }

    bool isError(int error) {
        return error != 0;
    }

    void printFreq() {
        mostFrequent();
        if(maxFreq == 0) {
            cout << "No Frequent Error" << endl;
        } else {
            cout << "Most Frequent Error: " << maxValue << endl;
        }

    }

};

int main() {
    TopThree t3;
    AverageScore avgScore;
    FrequentNonZeroError freq;

    ifstream in("calls.txt");       

    if (!in.is_open()) {             
        cout << "Could not open calls.txt" << endl;
        return 1;
    }

    string header;
    getline(in, header);            

    string id;
    int score, error;

    while (in >> id >> score >> error) {   
        t3.add(score);
        avgScore.add(score);
        freq.add(error);
    }

    t3.printTop3();
    avgScore.printAvg();
    freq.printFreq();

    cout << endl;
}
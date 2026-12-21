#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <cmath>

using namespace std;

double computeMean(const vector<double>& data) {
    double sum = 0;
    for (double x : data) sum += x;
    return sum / data.size();
}

vector<double> computeMode(const vector<double>& data) {
    map<double, int> frequency;
    for (double x : data) frequency[x]++;
    int maxFrequency = 0;
    for (auto& pair : frequency)
        if (pair.second > maxFrequency) maxFrequency = pair.second;
    vector<double> modes;
    for (auto& pair : frequency)
        if (pair.second == maxFrequency) modes.push_back(pair.first);
    return modes;
}

double computeMedian(vector<double> data) {
    sort(data.begin(), data.end());
    int n = data.size();
    if (n % 2 == 0)
        return (data[n/2 - 1] + data[n/2]) / 2.0;
    else
        return data[n/2];
}

double computeDeviation(const vector<double>& data, double mean) {
    double sum = 0;
    for (double x : data) sum += pow(x - mean, 2);
    return sqrt(sum / data.size());
}

int main() {
    int n;
    cout << "Enter the number of values: ";
    cin >> n;
    vector<double> data(n);
    cout << "Enter the values separated by spaces: ";
    for (int i = 0; i < n; ++i) cin >> data[i];

    double mean = computeMean(data);
    vector<double> mode = computeMode(data);
    double median = computeMedian(data);
    double deviation = computeDeviation(data, mean);

    cout << "Mean: " << mean << endl;
    cout << "Mode: ";
    for (double m : mode) cout << m << " ";
    cout << endl;
    cout << "Median: " << median << endl;
    cout << "Standard deviation: " << deviation << endl;

    return 0;
}

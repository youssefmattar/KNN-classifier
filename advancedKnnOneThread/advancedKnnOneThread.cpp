// advancedKnnOneThread.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include <algorithm>
#include"helpers.h"


using namespace std;

//dataset format
//numericdatacolumns|label


class NFeature {
private:
    long double min, max;
    vector<long double> nData;
    string name;
    bool minMaxCalculated = 0;

public:
    NFeature(vector<string>& d, string n) {
        name = n;
        min = max = stold(d[0]);
        for (int i = 0; i < d.size(); i++) {
            long double val = stold(d[i]);
            nData.push_back(val);
            if (val > max)
                max = val;

            if (val < min)
                min = val;
        }
        minMaxCalculated = 1;
    }

    NFeature(vector<long double>& d, string n) {
        name = n;
        min = max = d[0];
        for (int i = 0; i < d.size(); i++) {
            long double val = d[i];
            nData.push_back(val);
            if (val > max)
                max = val;

            if (val < min)
                min = val;
        }
        minMaxCalculated = 1;
    }

    NFeature(string n) {
        name = n;
    }

    void setName(string n) {
        name = n;
    }

    NFeature() {
        name = "";
    }

    void calcMinMax() {
        for (int i = 0; i < nData.size(); i++) {
            long double val = nData[i];

            if (val > max)
                max = val;

            if (val < min)
                min = val;
        }
        minMaxCalculated = 1;
    }

    void push_back(string val) {
        nData.push_back(stold(val));
    }

    void push_back(long double val) {
        nData.push_back(val);
    }

    bool normalize() {
        if (minMaxCalculated) {
            for (int i = 0; i < nData.size(); i++) {
                nData[i] = (nData[i] - min) / (long double)(max - min);
            }
           
        }
        else {
            for (int i = 0; i < nData.size(); i++) {
                long double val = nData[i];
                
                if (val > max)
                    max = val;

                if (val < min)
                    min = val;
            }
            minMaxCalculated = 1;
            for (int i = 0; i < nData.size(); i++) {
                nData[i] = (nData[i] - min) / (long double)(max - min);
            }

        }
        return minMaxCalculated;
    }

    long double getMax() {
        return max;
    }

    long double getMin() {
        return min;
    }

    long double getRec(int index) {
        return nData[index];
    }

    long double calcNormal(long double val) {
        if (minMaxCalculated) {
            return (val - min) / (long double)(max - min);
        }
        else {
            for (int i = 0; i < nData.size(); i++) {
                long double val = nData[i];

                if (val > max)
                    max = val;

                if (val < min)
                    min = val;
            }
            minMaxCalculated = 1;
            return (val - min) / (long double)(max - min);
        }
    }
};


struct Distance {
    long double distance;
    int labelIndex;
};

struct Vote {
    string name;
    int count = 0;
};


void insertion_sort(std::vector<Distance>& data) {
    size_t n = data.size();
    if (n < 2) return;

    for (size_t i = 1; i < n; ++i) {
        Distance temp = data[i];
        size_t j = i;

        while (j > 0 && data[j - 1].distance > temp.distance) {
            data[j] = data[j - 1];  // shift element forward
            --j;
        }
        data[j] = temp;  // insert element
    }
}


void insertion_sort_desc(Vote data[], size_t n)
{
    if (n < 2) return;  // nothing to sort!!

    for (size_t i = 1; i < n; ++i)
    {
        Vote temp = data[i];
        size_t j = i;

        // shift smaller counts forward
        while (j > 0 && data[j - 1].count < temp.count) {
            data[j] = data[j - 1];
            --j;
        }
        data[j] = temp;
    }
}

//M 299 308.6 1645 33.4 22 NO
//L	298.6 308.2 1361 68.2 172 power



int main()
{

    

    

    ifstream dataset1("fullHealthy.csv");
    ifstream dataset2("fullBroken.csv");

    if (!dataset1.is_open()) {
        cerr << "Error: Unable to open dataset1" << endl;
        return 1;
    }
    if (!dataset2.is_open()) {
        cerr << "Error: Unable to open dataset2" << endl;
        return 1;
    }

    //load dataset from file
    string line;
    getline(dataset1, line);

    int columnsCount = countChar(',', line) + 1;
    vector<string> columnsName = separateData(',', line, columnsCount);
    NFeature* feature = new NFeature[columnsCount-1];
    vector<string> labels;

    for (int i = 0; i < columnsCount - 1/*exclude label column*/; i++) {
        feature[i].setName(columnsName[i]);
    }
       



    for (int i = 0; i < columnsName.size(); i++) {
        cout << columnsName[i] << " ";
    }
    cout << endl;

    cout << "loading data ...\n";
    while (getline(dataset1, line)) {//getting data from file

        //function to separate according to commas
        vector<string> recSep = separateData(',', line, columnsCount);
        for (int i = 0; i < columnsCount - 1; i++) {
            feature[i].push_back(recSep[i]);
        }
        labels.push_back(recSep[columnsCount - 1]);//label is last column
    }

    //getting data from the other csv same format as first dataset
    getline(dataset2, line);
    while (getline(dataset2, line)) {//getting data from file

        //function to separate according to commas
        vector<string> recSep = separateData(',', line, columnsCount);
        for (int i = 0; i < columnsCount - 1; i++) {
            feature[i].push_back(recSep[i]);
        }
        labels.push_back(recSep[columnsCount - 1]);//label is last column
    }


    cout << "data loaded..\n";
    cout << "normalizing data min max...\n";

   

    /*for (int i = 0; i < columnsCount - 1; i++) {
        feature[i].normalize();
    }*/

    cout << "data normalized ..\n";
    while (1) {
        //cout << "enter K: ";
        int k = 0;
        while (k%2 == 0 or k<1) {
            cout << "enter K: ";
            cin >> k;
        }



        cout << "\n enter ";
        for (int i = 0; i < columnsName.size() - 1; i++) {
            cout << columnsName[i] << ", ";
        }
        cout << endl;
        cout << "separated by spaces \n";

        long double* inputs = new long double[columnsCount - 1];

        for (int i = 0; i < columnsCount - 1; i++) {
            cin >> inputs[i];
        }



        //normalize input values
        /*
        for (int i = 0; i < columnsCount - 1; i++) {
            inputs[i] = feature[i].calcNormal(inputs[i]);
        }*/

        vector<Distance> distances;

        //calculate distances
        for (int i = 0; i < labels.size(); i++) {//rows loop
            Distance d;

            long double distancePower2 = 0;

            for (int j = 0; j < columnsCount - 1; j++) {//columns loop
                distancePower2 += pow(feature[j].getRec(i) - inputs[j], 2);
            }

            d.distance = sqrt(distancePower2);
            d.labelIndex = i;

            distances.push_back(d);

        }



        cout << "distances calculated\n";








        //insertion_sort(distances);//sort distances assending

        cout << "sorting distances ...\n";

        std::sort(distances.begin(), distances.end(),
            [](const Distance& a, const Distance& b) {
                return a.distance < b.distance;
            });

        cout << "distances sorted ...\n";

        //making program portable
        vector<string>uniqueLabels = findUnique(labels);



        Vote* votes = new Vote[uniqueLabels.size()];

        for (int i = 0; i < uniqueLabels.size(); i++) {
            votes[i].name = uniqueLabels[i];
        }





        //cout first k distances and calculate votes
        for (int i = 0; i < distances.size() and i < k; i++) {

            for (int j = 0; j < 6; j++) {//count votes
                if (votes[j].name == labels[distances[i].labelIndex]) {
                    votes[j].count++;
                }
            }

            cout << distances[i].distance << "=>" << labels[distances[i].labelIndex] << endl;
        }



        insertion_sort_desc(votes, uniqueLabels.size());//sort votes descending

        cout << "votes: \n";
        for (int i = 0; i < uniqueLabels.size(); i++) {
            cout << votes[i].name << "=> " << votes[i].count << endl;
        }

        //solving draw
        if (uniqueLabels.size() > 1 && votes[0].count == votes[1].count) {
            cout << "\n\ndraw taking nearest neigbor (K=1)\n";
            cout << "\n knn = " << labels[distances[0].labelIndex] << endl;
        }
        else {
            cout << "\n knn = " << votes[0].name << endl;
        }
    }
    //test values
    //90 7.58148 6.20596 -6.12133 11.5483
    //0 3.32071 -3.4196 1.6177 1.80674
    //0	2.15119	7.28409	3.88435	-3.79337

}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

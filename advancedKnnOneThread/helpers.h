#pragma once
#include<string>
#include<vector>
#include<cstring>
#include <unordered_set>
using namespace std;

int countChar(char key, string str) {
	int ctr = 0;

	for (int i = 0; i < str.length(); i++) {
		if (str[i] == key) {
			ctr++;
		}
	}

	return ctr;
}


vector<string> separateData(char separator, string str, int slices) {
	
	vector<string> data;
	int prevIndex = 0;
	int currentIndex = 0;
	for (int i = 0; i < slices; i++) {

		const char* ptr = strchr(str.c_str()+prevIndex, separator);
		if (ptr != nullptr) {
			currentIndex = ptr - str.c_str();
			string slice = str.substr(prevIndex, currentIndex - prevIndex);
			data.push_back(slice);
			prevIndex = currentIndex + 1;
		}
		else{
			string slice = str.substr(prevIndex);
			data.push_back(slice);
		}

	}
	return data;
}


std::vector<std::string> findUnique(std::vector<std::string>& lbl) {
	std::unordered_set<std::string> uniqueLabels;
	std::vector<string>unique;

	for (int i = 0; i < lbl.size(); i++) {
		uniqueLabels.insert(lbl[i]);
	}

	for (auto i = uniqueLabels.begin(); i != uniqueLabels.end(); ++i) {
		unique.push_back(*i);
	}

	

	
	return unique;
}



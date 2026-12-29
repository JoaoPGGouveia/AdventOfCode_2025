#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>

struct Result{
    int PartOne;
    long long PartTwo;
};

int findMaxArg(std::vector<int> v){
    int idx = 0;
    for(size_t i = 0; i<v.size(); i++){
        if(v[i]>v[idx]){idx=i;}
    } 
    return idx;
}

int findMaxArg(const std::string& n){
    std::vector<int> v;
    for(size_t i = 0; i<n.size(); i++){
        v.push_back(n[i]);
    }
    return findMaxArg(v);
}


int joltageCalc(const std::string& number){
    if(number.size()<2){return -1;}
    int mIdx = findMaxArg(number);
    if(mIdx == number.size()-1){
        mIdx = findMaxArg(number.substr(0,number.size()-1));
    }
    int mIdx_2 = findMaxArg(number.substr(mIdx+1));
    return std::stoi(std::string{number[mIdx],number[mIdx+1+mIdx_2]});
}

long long joltageCalc(const std::string& number, int numDigs){
    size_t len = number.size();
    if(len < numDigs){ return -1; }
    std::string result;
    size_t start = 0;

    for(size_t remaining = numDigs; remaining > 0; remaining--){
        size_t windowSize = len - start - remaining + 1;
        size_t idx = start + findMaxArg(number.substr(start, windowSize));
        result += number[idx];
        start = idx + 1;
    }
    return std::stoll(result);
}

Result battCapacity(const std::string& filename){
    std::ifstream file(filename);
    std::string line;
    int result1 = 0;
    long long result2 = 0;

    while(getline(file,line)){
        result1+=joltageCalc(line,2);
        result2+=joltageCalc(line,12);
    }
    return Result{result1,result2};
}

int main(){
    Result rTest = battCapacity("input_tst.txt");
    Result rTrial = battCapacity("input.txt");

    std::cout<< "Part One Test: " << rTest.PartOne << " - " << 357 << std::endl;
    std::cout<< "Part One Trial: " << rTrial.PartOne << std::endl;
    std::cout<< "Part Two Test: " << rTest.PartTwo << " - " << 3121910778619 << std::endl;
    std::cout<< "Part Two Trial: " << rTrial.PartTwo << std::endl;

    return 0;
}
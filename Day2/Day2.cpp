
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

struct Results{
    long long PartOne;
    long long PartTwo;
};

std::vector<std::string> split(const std::string& s, char delim){
    std::vector<std::string> parts;
    std::stringstream ss(s);
    std::string part;

    while (std::getline(ss, part, delim)) {
        parts.push_back(part);
    }
    return parts;
}

bool isValid(long long number){
    int  nDigits = std::to_string(number).size();
    if(nDigits %2 !=0){return false;}
    std::string n = std::to_string(number);
    int l = n.size();
    std::string fh = n.substr(0,l/2);
    std::string sh = n.substr(l/2);
    return fh==sh;
}

bool isValidTwo(long long number){
    std::string n = std::to_string(number);
    int l = n.size();
    std::string pattern = "";
    std::string test = "";
    int patternSize = 0;
    bool found = true;

    for(int i=1;i<=l/2;i++){
        pattern = n.substr(0,i);
        patternSize = pattern.size();
        found = true;
        int j = i;
        while(found && j<=l-patternSize){
            test = n.substr(j,patternSize);
            found = pattern==test;
            j+=patternSize;
        }        
        if(found && j==l){return true;}
    }
    return false;
}

Results checker(std::string filename){
    long long value1 = 0;
    long long value2 = 0;

    std::string line;
    std::ifstream file(filename);
    std::getline(file,line);

    std::vector<std::string> ranges = split(line, ',');

    for(std::size_t i = 0; i<ranges.size(); i++){
        std::vector<std::string> limits = split(ranges[i], '-');
        long long min = std::stoll(limits[0]);
        long long max = std::stoll(limits[1]);
        for(long long j = min; j<=max; j++){
            if(isValid(j)){value1+=j;}
            if(isValidTwo(j)){value2+=j;}
        }
    }
    return {value1,value2};
}



int main(){
    Results rTest = checker("input_tst.txt");
    Results rTrial = checker("input.txt");

    std::cout<<"Test One: " <<rTest.PartOne << " - " << 1227775554 <<std::endl;
    std::cout<<"Trial One: "<<rTrial.PartOne <<std::endl;
    std::cout<<"Test Two: " <<rTest.PartTwo << " - " << 4174379265 <<std::endl;
    std::cout<<"Trial Two: "<<rTrial.PartTwo <<std::endl;
    return 0;
}

/* There must be a more elegant way to do the first part looking at the difference between the range limits and then infering based on that. For example, if A and B have the same number of digits N and C=B-A has less than N/2 there is at most one valid number between A and B that is easilly composed from A.
As c++ was fast enough to brute force both examples I didn't go deep into that option.*/

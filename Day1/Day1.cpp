//using namespace std;

#include <iostream>
#include <fstream>
#include <string>


int decodePassword_one(std::string filename){
    int password = 0;
    int currValue = 50;
    int dir;
    int steps;
    std::string txt;

    std::ifstream file(filename);
    
    while(getline(file,txt)){
        dir = txt[0]=='R' ? 1:-1;
        steps = std::stoi(txt.substr(1));

        for(int i = 0; i<steps;i++){
            currValue+=dir;
        }
        if(currValue%100==0){
            password++;                
        }
    }
    return password; 
}

int decodePassword_two(std::string filename){
    int password = 0;
    int currValue = 50;
    int dir;
    int steps;
    std::string txt;

    std::ifstream file(filename);
    
    while(getline(file,txt)){
        dir = txt[0]=='R' ? 1:-1;
        steps = std::stoi(txt.substr(1));

        for(int i = 0; i<steps;i++){
            currValue+=dir;
            if(currValue%100==0){
                password++;                
            }
        }      
    }
    return password; 
}

int main() {
    std::cout <<"Part One: " << decodePassword_one("input.txt")<<std::endl;
    std::cout <<"Part Two: " << decodePassword_two("input.txt")<<std::endl;
    return 0;
}
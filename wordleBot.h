#ifndef WORDLEBOT_H
#define WORDLEBOT_H
#include<string>
#include<vector>
#include<iostream>
#include"dictionary.h"
#include"wordleEngine.h"
#include<unordered_map> 
#include<cmath>
#include<fstream> 
class wordleBot
{
public:
    void botPlay();
protected:

private: 
    wordleEngine engine;
    std::vector<std::string> mainList;
    std::vector<std::string> filteredList;
    mutable std::unordered_map<std::string, std::size_t> patterns;
    std::string secWord;
    std::vector<std::string> filterWordsList(const std::vector<std::string>& currList,const std::string& lastOutput,const std::string& lastInput)const;
    double calcEntropy(const std::string& word) const;
    std::string bestGuess();
     
};

#endif // WORDLEBOT_H

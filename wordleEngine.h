#ifndef WORDLEENGINE_H
#define WORDLEENGINE_H

#include<vector>
#include<string>
#include "dictionary.h"
#include<iostream>
#include<ctime>
#include<cstdlib>

class wordleEngine
{
public:
    std::vector<std::string> wordsList;
    int attempts;
    std::string secretWord;

    void clearState();
    void pickWord();
    void setSecretWord(int index);
    std::vector<std::string> strToVec(const std::string& word);
    std::string guess(const std::string& userInput,
        const std::string temp) const ;
    void play();

protected:

private:
};

#endif // WORDLEENGINE_H

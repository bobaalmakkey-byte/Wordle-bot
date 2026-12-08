#ifndef DICTIONARY_H
#define DICTIONARY_H

#include<vector>
#include<string>
#include<fstream>
#include<iostream>
class dictionary
{
public:
    std::vector<std::string> bigList;
    std::vector<std::string> readFrom(const std::string& fileName);
    bool isWord(const std::string& word);
    const std::vector<std::string> getWords()const;


protected:

private:
};

#endif // DICTIONARY_H

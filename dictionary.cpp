#include "dictionary.h" 
std::vector<std::string> dictionary::readFrom(const std::string& fileName) {
    std::vector<std::string> wordsList;
    std::fstream fs(fileName);
    if (!fs.is_open()) {
        std::cout << " Reading failed..." << std::endl;
        return {};
    }
    std::string word;
    while (fs >> word) {
        wordsList.push_back(word);
    }
    fs.close();
    bigList = wordsList;
    return bigList;
}

bool dictionary::isWord(const std::string& word) {
    for (const std::string& w : bigList) {
        if (w == word) {
            return true;
        }
    }
    return false;
}

const std::vector<std::string> dictionary::getWords()const {
    return bigList;
}


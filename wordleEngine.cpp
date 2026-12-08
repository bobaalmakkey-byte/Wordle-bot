#include "wordleEngine.h"
// normal clearer
void wordleEngine::clearState() {
    attempts = 6;
    secretWord = "";
    return;
}
// for picking secret words
void wordleEngine::pickWord() {

    dictionary dict;
    dict.readFrom("words.txt");
    wordsList = dict.getWords();

    if (wordsList.empty()) return;

    srand(static_cast<unsigned int>(time(nullptr)));
    int randomIndex = rand() % wordsList.size();
    secretWord = wordsList[randomIndex];
    return;
}
// taking users guess and returning a vector of colors 'g' for green , 'y' for yellow , '-' for wrong;
std::string wordleEngine::guess(const std::string& userInput,const std::string word)const   {
    if (userInput.size() != 5) {
        std::cout << " five letter words only " << std::endl;
        return {};
    }
    std::string temp = word;
    std::string output="-----";
    std::vector<bool> greens;
    greens.resize(5, false);
    // first check for the greens first;
    for (size_t i = 0; i < userInput.size(); i++) {
        if (userInput[i] == temp[i]) {
            greens[i] = true;
            output[i] = 'G';
            temp[i] = '*';
        }
    }

    // and then check for yellows;
    for (size_t i = 0; i < userInput.size(); i++) {
        if (output[i] == 'G') {
            continue;
        }
        for (size_t j = 0; j < userInput.size(); j++) {
            if (userInput[i] == temp[j] && greens[j] == false) {
                output[i] = 'Y';
                temp[j] = '*';
                break;
            }
        }
    }
    return output;

}
// To turn strings into vectors
std::vector<std::string> wordleEngine::strToVec(const std::string& word) {
    std::vector<std::string> vec;
    for (auto w : word) {
        vec.push_back(std::string(1, w));
    }
    return vec;
}
void wordleEngine::play() {

    std::cout << "       -------------Welcome at Boba's Wordle----------" << std::endl;
    clearState();
    pickWord();
    bool check = false;
    while (attempts != 0 && !check) {
        check = true;
        std::cout << "\n You have " << attempts << " attempts Enter a valid 5 letters guess \n\n" << std::endl;
        std::string userInput;
        std::string output;
        std::cin >> userInput;
        output = guess(userInput,secretWord);
        if (output.empty()) {
            check = false;
            continue;
        }
        std::cout << " Your Input: " << userInput << std::endl;
        std::cout << " Result: ";
        for (int i = 0; i < 5; i++) {
            if (output[i] != 'G') {
                check = false;
            }
            if (i == 4) {
                std::cout << output[i] << "\n" << std::endl;
            }
            else {
                std::cout << output[i] << " , ";
            }
        }
        attempts--;
        if (check) {
            std::cout << "Congratulations" << std::endl;
            return;
        }

    }
    std::cout << "Try again , Good luck... \n the secret Word was " << secretWord << std::endl;
    return;

}
void wordleEngine::setSecretWord(int index) {
    secretWord = wordsList[index];
}

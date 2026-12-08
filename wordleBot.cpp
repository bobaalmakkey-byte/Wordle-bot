#include "wordleBot.h" 

std::vector<std::string> wordleBot::filterWordsList(const std::vector<std::string>& currList,const std::string& lastOutput, const std::string& lastInput)const  {
	std::vector<std::string> newList;
	for (size_t i = 0; i < currList.size(); i++) {
		std::string currOutput = engine.guess(lastInput,currList[i]);
		if (currOutput == lastOutput) newList.push_back(currList[i]);
	}
	return newList;
}

double wordleBot::calcEntropy(const std::string& word)const {
	double entropy = 0.0;
	patterns.clear();
	for (size_t i = 0; i <filteredList.size(); i++) {
		std::string pat = engine.guess(filteredList[i], word);
		patterns[pat]++;
	}
	 
	for (const auto& pat : patterns) {
		double p = static_cast<double>(pat.second) / static_cast<double>(filteredList.size());
		entropy -= p * std::log(p);
	}
	return entropy;
}

std::string wordleBot::bestGuess() {
	double greatestEntropy = calcEntropy(filteredList[0]);
	std::size_t index = 0;

	for (std::size_t i = 1; i < filteredList.size(); i++) {
		double currEntropy = calcEntropy(filteredList[i]);
		if (currEntropy > greatestEntropy) {
			greatestEntropy = currEntropy;
			index = i;
		}
	}

	return filteredList[index];
}

void wordleBot::botPlay() { 
	dictionary dict;
	dict.readFrom("words.txt");
	mainList=dict.getWords();

	std::ofstream ss("botSimulation.csv");
	if (!ss.is_open()) {
		std::cerr << "coudln't open a csv file";
		return;
	}
	ss << "Secret Word,Attempts,Solved,Remaining candidates,Guesses\n";
	
	std::size_t count = 0, stop = mainList.size();
	patterns.reserve(245);
	
	while (count != stop) {
		secWord = mainList[count];
		filteredList = mainList;
		std::string input, output, crane= "crane",lastInput,lastOutput;
		int attempts = 0;
		bool solved = false;
		std::string guessLog;

		while(attempts!=6){ 

			if (attempts == 0) {
				input = crane;
				output = engine.guess(crane, secWord);
				attempts++;
				guessLog += input;
			}

			else {
				filteredList = filterWordsList(filteredList, lastOutput, lastInput);
				input = bestGuess();
				output = engine.guess(input, secWord);
				attempts++;
				guessLog+= " | " + input;

			}
			lastInput = input;
			lastOutput = output; 
			if (output == "GGGGG") {
				solved = true;
				ss <<std::boolalpha<< secWord << "," << attempts << "," << solved << "," << filteredList.size() << "," << guessLog<<"\n";
				break;

			}

			if (output != "GGGGG" && attempts == 6) {
				ss <<std::boolalpha<< secWord << "," << attempts << "," << solved << "," << filteredList.size() << "," << guessLog<<"\n";

			}

		}
		count++;
	}
}


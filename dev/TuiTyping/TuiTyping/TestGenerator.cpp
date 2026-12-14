#include "TestGenerator.h"
#include <fstream>
#include <random>

std::vector<std::string> TestGenerator::m_wordsList{};

std::vector<std::string> TestGenerator::generateWords(int count)
{
	std::vector<std::string> out{};
	out.reserve((size_t) count);

	size_t lastIndex = -1;
	size_t wordsSize = m_wordsList.size();
	for (size_t i = 0; i < count; i++) {
		size_t index = 0;
		do {
			index = rand() % wordsSize;
		} while (index == lastIndex);

		lastIndex = index;
		out.push_back(m_wordsList[index]);
	}

	return out;
}

TestGenerator::TestGenerator()
{
	if (m_wordsList.empty()) {
		m_wordsList.reserve(500);

		std::ifstream fs("word-freq-top5000.csv");
		if (!fs) {
			throw("could not open word frequency");
		}

		while (m_wordsList.size() < 500 && !fs.eof()) {
			char arr[50];
			fs.getline(arr, 50);

			std::string str(arr);
			if (str.size() < 3) {
				continue;
			}

			m_wordsList.push_back(str);
		}

		fs.close();
	}
}

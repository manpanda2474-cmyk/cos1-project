#pragma once
#include <vector>
#include <string>

class TestGenerator
{
private:
	static std::vector<std::string> m_wordsList;

public:
	std::vector<std::string> generateWords(int count);

	TestGenerator();
};


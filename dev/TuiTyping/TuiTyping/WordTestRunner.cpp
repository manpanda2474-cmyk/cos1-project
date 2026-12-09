#include "WordTestRunner.h"

void WordTestRunner::testTick()
{
	if (m_testOver) {
		return;
	}
	if (m_startTime == Clock::time_point{}) { // if m_startTime is 0
		if (m_typedWords.empty() || m_typedWords.front().empty()) {
			return;
		}
		m_startTime = Clock::now();
	}

	size_t typeSize = m_typedWords.size();
	size_t testSize = m_testWords.size();

	if (typeSize < testSize) {
		return;
	}

	if (typeSize > testSize) {
		m_testOver = true;
		m_endTime = Clock::now();
		return;
	}

	if (m_typedWords[testSize - 1].size() < m_testWords.back().size()) {
		return;
	}
	if (m_typedWords[testSize - 1][m_testWords.back().size() - 1] == m_testWords.back().back()) {
		m_testOver = true;
		m_endTime = Clock::now();
	}
}

void WordTestRunner::newTest(int goal)
{
	m_startTime = Clock::time_point{};

	std::vector<std::string> words = m_pTestGenerator->generateWords(goal);
	m_typedWords.clear();
	m_testWords = words;
	m_endTime = Clock::time_point{};
	m_testOver = false;
}

int WordTestRunner::getGoalRemaining() const
{
	if (m_startTime == Clock::time_point{}) {
		return m_testWords.size();
	}

	return (int)((m_testWords.size() - m_typedWords.size()) + 1);
}

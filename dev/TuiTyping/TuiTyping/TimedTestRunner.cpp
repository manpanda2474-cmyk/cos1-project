#include "TimedTestRunner.h"

void TimedTestRunner::testTick()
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

	//create words
	if (m_testWords.size() - m_typedWords.size() < 30) {
		std::vector<std::string> vec = m_pTestGenerator->generateWords(50);
		for (auto& word : vec) {
			m_testWords.push_back(word);
		}
	}

	if (Clock::now() >= (m_startTime + m_testDuration)) {
		m_testOver = true;
		m_endTime = Clock::now();
	}
}

void TimedTestRunner::newTest(int goal)
{
	m_startTime = Clock::time_point{};
	m_testDuration = std::chrono::seconds(goal);

	std::vector<std::string> vec = m_pTestGenerator->generateWords(50);
	m_typedWords.clear();
	m_testWords = vec;
	m_endTime = Clock::time_point{};
	m_testOver = false;
}

int TimedTestRunner::getGoalRemaining() const
{
	return m_startTime != Clock::time_point{} ?
		(int)std::chrono::duration_cast<std::chrono::seconds>(m_testDuration - (Clock::now() - m_startTime)).count() :
		(int)m_testDuration.count();
}

//testResults TimedTestRunner::getResults() const
//{
//	return testResults();
//}

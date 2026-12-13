#include "ZenTestRunner.h"

void ZenTestRunner::testTick()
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
}

void ZenTestRunner::newTest(int goal)
{
	m_startTime = Clock::time_point{};
	m_typedWords.clear();
	m_testWords.clear();
	m_endTime = Clock::time_point{};
	m_testOver = false;
}

int ZenTestRunner::getGoalRemaining() const
{
	return (int)m_typedWords.size();
}

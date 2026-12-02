#include "TimedTestRunner.h"

void TimedTestRunner::testTick()
{
	if (m_testOver) {
		return;
	}

	if (Clock::now() >= (m_startTime + m_testDuration)) {
		m_testOver = true;
	}
}

void TimedTestRunner::newTest(int goal)
{
	m_startTime = Clock::now();
	m_testDuration = std::chrono::seconds(goal);
}

int TimedTestRunner::getGoalRemaining() const
{
	return (int)std::chrono::duration_cast<std::chrono::seconds>(m_testDuration - (Clock::now() - m_startTime)).count();
}

testResults TimedTestRunner::getResults() const
{
	return testResults();
}

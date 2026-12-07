#pragma once
#include "TestRunner.h"

class TimedTestRunner : public TestRunner
{
private:
	std::chrono::seconds m_testDuration = std::chrono::seconds(60);

public:
	virtual void testTick();
	virtual void newTest(int goal);
	//virtual bool isTestOver() const;
	virtual int getGoalRemaining() const;
	//virtual testResults getResults() const;
};


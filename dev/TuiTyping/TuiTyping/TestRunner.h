#pragma once
#include <chrono>
#include <string>
#include <vector>
#include "TestGenerator.h"

struct testResults {};

class TestRunner
{
protected:
	using Clock = std::chrono::steady_clock;
	Clock::time_point m_startTime;
	Clock::time_point m_endTime;
	bool m_testOver;

	TestGenerator m_generator;

public:
	std::vector<std::string> m_typedWords;
	std::vector<std::string> m_testWords;

	TestRunner();
	virtual void testTick() = 0;
	virtual void newTest(int goal) = 0;
	virtual bool isTestOver() const;
	virtual int getGoalRemaining() const = 0;
	virtual testResults getResults() const = 0;
};


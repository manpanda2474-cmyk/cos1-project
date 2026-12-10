#pragma once
#include <chrono>
#include <string>
#include <vector>
#include "TestGenerator.h"

struct testResults {
	double wpm;
	double wpmRaw;
	double acc;
	int char_correct;
	int char_incorrect;
	int char_extra;
	int char_missed;
	double time;
};

class TestRunner
{
protected:
	using Clock = std::chrono::steady_clock;
	Clock::time_point m_startTime{};
	Clock::time_point m_endTime{};
	bool m_testOver;

	TestGenerator* m_pTestGenerator;

public:
	std::vector<std::string> m_typedWords;
	std::vector<std::string> m_testWords;

	TestRunner();
	virtual ~TestRunner();
	virtual void testTick() = 0;
	virtual void newTest(int goal) = 0;
	virtual bool isTestOver() const;
	bool isTestStarted() const;
	virtual int getGoalRemaining() const = 0;
	virtual testResults getResults() const;
	virtual int getCurrentWPM() const;
};


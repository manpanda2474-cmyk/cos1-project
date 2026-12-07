#pragma once
#include "TestRunner.h"
class WordTestRunner :
    public TestRunner
{
private:

public:
	virtual void testTick();
	virtual void newTest(int goal);
	virtual int getGoalRemaining() const;
};


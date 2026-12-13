#pragma once
#include "TestRunner.h"
class ZenTestRunner :
    public TestRunner
{
private:

public:
	virtual void testTick();
	virtual void newTest(int goal);
	virtual int getGoalRemaining() const;
};

